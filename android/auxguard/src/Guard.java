package local.plyr.guard;

import android.app.*;
import android.bluetooth.*;
import android.bluetooth.le.*;
import android.content.*;
import android.os.*;
import android.util.Log;
import java.util.*;

public class Guard extends Service {
    static final String TAG="PlyrAux";
    static final ParcelUuid ACTIVE=ParcelUuid.fromString("A40D5BFB-2698-4BE9-A073-BD76E7A3122F"),
            REQUEST=ParcelUuid.fromString("559FC88E-C271-4E72-B6E0-F3C6F9FFBC02"),
            SERVICE=ParcelUuid.fromString("5052494D-2DAB-0341-6972-6F6861424C45");
    static final String NAME="BLE-CRUSHER PLYR 720";
    volatile BluetoothDevice headset;
    volatile long lastSeen;
    final Ownership owner=new Ownership();
    SharedPreferences prefs;
    NotificationManager notifications;
    BluetoothAdapter adapter;
    volatile BluetoothLeScanner scanner;
    volatile boolean stopped;
    Thread worker;
    volatile String last="";
    public IBinder onBind(Intent i){return null;}
    Notification notification(String text){
        return new Notification.Builder(this,"guard")
            .setSmallIcon(android.R.drawable.ic_lock_silent_mode_off)
            .setContentTitle("PLYR AUX Guard").setContentText(text)
            .setContentIntent(PendingIntent.getActivity(this,0,new Intent(this,Main.class),PendingIntent.FLAG_IMMUTABLE))
            .setOngoing(true).setOnlyAlertOnce(true).build();
    }
    void status(String msg){
        String text=(prefs.getBoolean("monitor",true)?"Monitor only · ":"")+msg;
        if(text.equals(last) || stopped)return;
        Log.i(TAG,text);last=text;
        prefs.edit().putString("status",text).apply();
        notifications.notify(7,notification(text));
    }
    public void onCreate(){
        prefs=getSharedPreferences("guard",0);
        adapter=getSystemService(BluetoothManager.class).getAdapter();
        notifications=getSystemService(NotificationManager.class);
        notifications.createNotificationChannel(new NotificationChannel("guard","Guard status",NotificationManager.IMPORTANCE_LOW));
        startForeground(7,notification("Starting…"));
    }
    public int onStartCommand(Intent i,int flags,int id){
        if(!prefs.getBoolean("enabled",false)){stopSelf();return START_NOT_STICKY;}
        if(worker==null){worker=new Thread(this::run,"AUX");worker.start();}
        last="";
        return START_STICKY;
    }
    static long now(){return SystemClock.elapsedRealtime();}
    final ScanCallback scan=new ScanCallback(){
        public void onScanFailed(int code){Log.w(TAG,"Scanner error "+code);scanner=null;}
        public void onScanResult(int type,ScanResult r){
            ScanRecord rec=r.getScanRecord();
            if(rec==null || stopped)return;
            List<ParcelUuid> ids=rec.getServiceUuids();
            long t=r.getTimestampNanos()/1000000;
            if(ids!=null && ids.contains(ACTIVE))owner.active(t);
            if(ids!=null && ids.contains(REQUEST))owner.request(t);
            if(NAME.equals(rec.getDeviceName()) || (ids!=null && ids.contains(SERVICE) && NAME.equals(r.getDevice().getName()))){
                String address=r.getDevice().getAddress();
                if(!address.equals(Peer.ADDRESS) || !address.equals(prefs.getString("peer",address)))return;
                if(headset==null)Log.i(TAG,"Headset advertisement matched");
                headset=r.getDevice();lastSeen=t;
            }
        }
    };
    void startScan(){
        scanner=adapter.getBluetoothLeScanner();
        if(scanner==null)return;
        ArrayList<ScanFilter> filters=new ArrayList<>();
        for(ParcelUuid uuid:new ParcelUuid[]{ACTIVE,REQUEST,SERVICE})
            filters.add(new ScanFilter.Builder().setServiceUuid(uuid).build());
        filters.add(new ScanFilter.Builder().setDeviceName(NAME).build());
        try {
            scanner.startScan(filters,new ScanSettings.Builder().setScanMode(ScanSettings.SCAN_MODE_BALANCED).build(),scan);
        } catch(RuntimeException e) {
            scanner=null;
            throw e;
        }
        Log.i(TAG,"Scanning");
    }
    final class Claim extends AdvertiseCallback implements AutoCloseable {
        final BluetoothLeAdvertiser radio=adapter.getBluetoothLeAdvertiser();
        volatile boolean live;
        Claim(){
            if(radio==null)throw new IllegalStateException("Advertiser unavailable");
            AdvertiseSettings settings=new AdvertiseSettings.Builder()
                .setConnectable(false).setAdvertiseMode(AdvertiseSettings.ADVERTISE_MODE_BALANCED).build();
            AdvertiseData data=new AdvertiseData.Builder()
                .addServiceUuid(ParcelUuid.fromString("D1626CE6-2381-46ED-AA47-2AEE85A177F3")).build();
            radio.startAdvertising(settings,data,this);
        }
        public void onStartSuccess(AdvertiseSettings settings){live=true;Log.i(TAG,"Phone claim active");}
        public void onStartFailure(int error){Log.e(TAG,"Claim failed "+error);}
        public void close(){live=false;radio.stopAdvertising(this);}
    }
    Presence presence;
    long retryPresence;
    synchronized void announce(int mode){
        try{
            if(stopped || !adapter.isEnabled()){
                Presence old=presence;presence=null;
                if(old!=null)old.close();
                return;
            }
            if(presence==null && now()>=retryPresence){
                retryPresence=now()+30000;
                presence=new Presence(this);
            }
            if(presence!=null)presence.publish(prefs.getBoolean("monitor",true)?0:mode);
        }catch(RuntimeException e){Log.w(TAG,"Handoff broadcast unavailable",e);}
    }
    void run(){
        long retry=0;
        while(!stopped){
            try{
                if(!adapter.isEnabled()){announce(0);scanner=null;headset=null;status("Bluetooth off");Thread.sleep(3000);continue;}
                if(scanner==null && now()>=retry){retry=now()+10000;startScan();}
                announce(scanner==null || owner.waiting(now())?0:2);
                if(scanner==null)status("Waiting for scanner");
                else if(owner.waiting(now()))status(owner.activeNow(now())?"Mac guarding · standby":"Waiting for Mac");
                else if(headset==null || now()-lastSeen>15000)status("Looking for headset");
                else {
                    status("Connecting to headset");
                    try(Claim claim=new Claim(); Link link=new Link(this,headset,claim)){link.run();}
                }
                Thread.sleep(1000);
            }catch(InterruptedException e){return;}
            catch(Exception e){
                Log.w(TAG,"Session ended",e);status("Waiting · "+e.getMessage());
                try{Thread.sleep(5000);}catch(InterruptedException end){return;}
            }
        }
    }
    public void onDestroy(){
        stopped=true;announce(0);
        if(worker!=null)worker.interrupt();
        if(scanner!=null && adapter.isEnabled())scanner.stopScan(scan);
        super.onDestroy();
    }
}
