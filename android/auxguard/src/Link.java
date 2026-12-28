package local.plyr.guard;

import android.bluetooth.*;
import android.os.*;
import android.util.Log;
import java.io.*;
import java.util.*;
import java.util.concurrent.*;
import static local.plyr.guard.Race.*;
import static local.plyr.guard.Guard.*;

// One callback object per connection. Only the worker thread issues GATT operations.
final class Link extends BluetoothGattCallback implements AutoCloseable {
    final Guard guard;
    final BluetoothDevice device;
    final BlockingQueue<String> events=new LinkedBlockingQueue<>();
    final BlockingQueue<byte[]> chunks=new LinkedBlockingQueue<>();
    volatile boolean lost;
    volatile byte[] value;
    BluetoothGatt gatt;
    BluetoothGattCharacteristic tx,rx;
    byte[] buffer=new byte[0];
    final Policy policy=new Policy();
    final PowerManager.WakeLock wake;
    final long started=now();
    final Guard.Claim claim;
    Link(Guard g,BluetoothDevice d,Guard.Claim claim){
        this.claim=claim;
        guard=g;device=d;
        wake=g.getSystemService(PowerManager.class).newWakeLock(PowerManager.PARTIAL_WAKE_LOCK,"plyr:poll");
        wake.setReferenceCounted(false);
    }
    public void onConnectionStateChange(BluetoothGatt g,int s,int state){
        if(state==BluetoothProfile.STATE_CONNECTED && s==0)events.offer("connected");
        else {lost=true;events.offer("disconnect "+s);chunks.offer(new byte[0]);}
    }
    public void onServicesDiscovered(BluetoothGatt g,int s){events.offer("services "+s);}
    public void onCharacteristicRead(BluetoothGatt g,BluetoothGattCharacteristic c,byte[] v,int s){
        value=v;events.offer(c.getUuid()+" "+s);
    }
    public void onDescriptorWrite(BluetoothGatt g,BluetoothGattDescriptor d,int s){events.offer("subscribe "+s);}
    public void onCharacteristicWrite(BluetoothGatt g,BluetoothGattCharacteristic c,int s){events.offer("sent "+s);}
    public void onCharacteristicChanged(BluetoothGatt g,BluetoothGattCharacteristic c,byte[] v){
        if(c==rx)chunks.offer(v);
    }
    void expect(String key)throws Exception{
        String result=events.poll(key.startsWith("subscribe")?35:10,TimeUnit.SECONDS);
        check(key.equals(result) && !lost,key+" received "+result);
    }
    static UUID uuid(String id){return UUID.fromString("0000"+id+"-0000-1000-8000-00805f9b34fb");}
    String identity(BluetoothGattService info,String id)throws Exception{
        BluetoothGattCharacteristic c=info.getCharacteristic(uuid(id));
        check(c!=null && gatt.readCharacteristic(c),"Missing "+id);
        expect(c.getUuid()+" 0");return new String(value,java.nio.charset.StandardCharsets.UTF_8);
    }
    void connect()throws Exception{
        gatt=device.connectGatt(guard,false,this,BluetoothDevice.TRANSPORT_LE);
        expect("connected");
        check(gatt.discoverServices(),"Discovery failed");expect("services 0");
        BluetoothGattService info=gatt.getService(uuid("180a")),race=gatt.getService(SERVICE.getUuid());
        check(info!=null && race!=null,"Required services missing");
        String model=identity(info,"2a24"),version=identity(info,"2a26");
        Log.i(TAG,model+" "+version);
        check("S6PXW-T964".equals(model) && "v1.0.0.35".equals(version),"Unknown firmware");
        check(guard.prefs.edit().putString("peer",device.getAddress()).commit(),"Cannot pin headset");
        tx=race.getCharacteristic(UUID.fromString("43484152-2DAB-3241-6972-6F6861424C45"));
        rx=race.getCharacteristic(UUID.fromString("43484152-2DAB-3141-6972-6F6861424C45"));
        check(tx!=null && rx!=null && gatt.setCharacteristicNotification(rx,true),"Missing transport");
        BluetoothGattDescriptor ccc=rx.getDescriptor(uuid("2902"));
        check(ccc!=null && gatt.writeDescriptor(ccc,BluetoothGattDescriptor.ENABLE_NOTIFICATION_VALUE)==0,"Notifications failed");
        expect("subscribe 0");
    }
    byte[] ask(byte[] request)throws Exception{
        check(!lost && !guard.stopped,"Disconnected");
        check(gatt.writeCharacteristic(tx,request,BluetoothGattCharacteristic.WRITE_TYPE_DEFAULT)==0,"GATT busy");
        expect("sent 0");
        long end=now()+3500;
        while(now()<end && !lost){
            if(buffer.length>=4){
                check(buffer[0]==5 && word(buffer,2)<=2048,"Bad frame");
                int n=4+word(buffer,2);
                if(buffer.length>=n){
                    byte[] frame=Arrays.copyOf(buffer,n);
                    buffer=Arrays.copyOfRange(buffer,n,buffer.length);
                    byte[] answer=response(request,frame);
                    if(answer!=null)return answer;
                    continue;
                }
            }
            byte[] chunk=chunks.poll(end-now(),TimeUnit.MILLISECONDS);
            if(chunk==null)break;
            buffer=join(buffer,chunk);
        }
        throw new IOException("No response "+Integer.toHexString(word(request,12)));
    }
    void run()throws Exception{
        wake.acquire(30000);
        connect();
        String pending=guard.prefs.getString("pending",null);
        if(pending!=null)checking=Action.valueOf(pending);
        while(!lost && !guard.stopped){
            if(guard.owner.waiting(now()) && checking==null)return;
            wake.acquire(20000);
            boolean verifying=checking!=null;
            poll();
            // Yield even if a verification failed. The persisted interlock
            // still applies when this guard next owns the headset.
            if((guard.owner.waiting(now()) || guard.scanner==null) && (verifying || checking==null))return;
            wake.release();
            Thread.sleep(3000);
        }
    }
    Action checking;
    void poll()throws Exception{
        check(Arrays.equals(ask(read(SETTER)),bytes(0x4d,0x55,0x24,8)),"Wrong setter");
        byte[] mix=ask(MIX);
        int ratio=mix[mix.length-1]&255;
        int jack=ask(read(JACK))[2];
        byte[] path=ask(read(PATH)),line=ask(read(LINE)),stream=ask(read(STREAM)),
            votes=ask(read(VOTES)),ull=ask(read(ULL)),nv=ask(NV);
        check(path[1]==0 || path[1]==1,"Invalid AUX state");
        boolean running=path[1]==1 && votes[2]==1 && line[0]==4 && stream[0]==3;
        boolean busy=path[3]!=1 || votes[0]!=0 || votes[1]!=0 || ull[1]!=0;
        boolean frozen=nv[0]==48;
        if(busy)newBudget=true;
        Action action=policy.decide(busy,running,frozen,path[1]);
        String state="path "+path[1]+" · jack "+jack+" · F323 "+(char)nv[0]+" · mix "+ratio;
        Log.d(TAG,state+" votes="+Arrays.toString(votes)+" line="+line[0]+" stream="+stream[0]+" action="+action);
        guard.status((action==Action.RUNNING?"AUX running":action.toString())+" · "+state);
        guard.announce(claim.live && !guard.owner.waiting(now())?1:0);
        apply(action,nv,running,frozen);
    }
    boolean writable(){
        return claim.live && guard.scanner!=null && !lost && !guard.stopped &&
            guard.prefs.getBoolean("enabled",false) && !guard.prefs.getBoolean("monitor",true)
            && !guard.owner.waiting(now()) && now()-started>=8000;
    }
    int healthy;
    void apply(Action action,byte[] nv,boolean running,boolean frozen)throws Exception{
        android.content.SharedPreferences prefs=guard.prefs;
        // Never replay an interrupted setter. Only a fresh positive readback
        // or an independently restored healthy route can clear the interlock.
        if(checking!=null){
            boolean ok=running && (checking==Action.FREEZE ? frozen : !frozen);
            if(!ok && !(running && frozen)){
                guard.status("Unverified "+checking+" · writes paused");
                return;
            }
            Log.i(TAG,checking+(ok?" verified":" superseded by healthy route"));
            check(prefs.edit().remove("pending").commit(),"Cannot save verification");
            checking=null;
        }
        if(action==Action.RUNNING){
            if(++healthy==5)prefs.edit().remove("ON").remove("FREEZE").apply();
            return;
        }
        healthy=0;
        if(action==Action.WAIT)return;
        if(!claim.live)guard.status("Waiting for phone beacon · writes paused");
        if(!writable())return;
        long time=System.currentTimeMillis();
        int count=prefs.getInt(action.name(),0);
        if(count>=2){
            if(time-prefs.getLong("lastWrite",time)<600000 || !newBudget){
                guard.status("Write limit · monitoring only");return;
            }
            count=0;
        }
        byte[] request=action==Action.ON?ON:FREEZE;
        String record=time+" "+device.getAddress()+" Master SG200X v1.0.0.35 F323 2 "+
            (nv[0]==48?"3000":"3100")+" "+action+"\n";
        try(FileOutputStream out=guard.openFileOutput("backups.log",android.content.Context.MODE_APPEND)){
            out.write(record.getBytes(java.nio.charset.StandardCharsets.UTF_8));out.getFD().sync();
        }
        if(!writable())return;
        check(prefs.edit().putString("pending",action.name()).putInt(action.name(),count+1)
                .putLong("lastWrite",time).commit(),"Cannot persist intent");
        checking=action;
        newBudget=false;
        if(!writable()){
            check(prefs.edit().remove("pending").putInt(action.name(),count).commit(),"Cannot cancel intent");
            checking=null;
            return;
        }
        Log.i(TAG,"Sending "+action+" Master F323 previous="+(char)nv[0]);
        byte[] reply=ask(request);
        Log.i(TAG,action+" response "+Arrays.toString(reply));
    }
    boolean newBudget=true;
    public void close(){
        guard.announce(0);
        if(wake.isHeld())wake.release();
        if(gatt!=null){gatt.disconnect();gatt.close();}
        Log.i(TAG,"Released BLE");
    }
}
