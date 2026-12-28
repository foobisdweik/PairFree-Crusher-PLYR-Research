package local.plyr.guard;

import android.bluetooth.*;
import android.bluetooth.le.*;
import android.os.ParcelUuid;
import android.util.Log;
import java.util.*;
import java.util.concurrent.CopyOnWriteArraySet;

// Read-only status for a lower priority iPhone. Never proxy headset commands.
final class Presence extends BluetoothGattServerCallback implements AutoCloseable {
    static final UUID SERVICE=UUID.fromString("C9937BF4-6BF7-42F0-AF61-09FCE409DE01"),
        STATE=UUID.fromString("C9937BF4-6BF7-42F0-AF61-09FCE409DE02"),
        CCC=UUID.fromString("00002902-0000-1000-8000-00805F9B34FB");
    final BluetoothGattCharacteristic state=new BluetoothGattCharacteristic(STATE,18,BluetoothGattCharacteristic.PERMISSION_READ);
    final Set<BluetoothDevice> listeners=new CopyOnWriteArraySet<>();
    final BluetoothLeAdvertiser advertiser;
    volatile BluetoothGattServer server;
    volatile int mode;
    long last;
    final AdvertiseCallback callback=new AdvertiseCallback(){
        public void onStartSuccess(AdvertiseSettings s){Log.i(Guard.TAG,"iOS handoff available");}
        public void onStartFailure(int error){Log.w(Guard.TAG,"iOS advertisement error "+error);}
    };
    Presence(Guard guard){
        advertiser=guard.adapter.getBluetoothLeAdvertiser();
        server=guard.getSystemService(BluetoothManager.class).openGattServer(guard,this);
        BluetoothGattService service=new BluetoothGattService(SERVICE,0);
        state.addDescriptor(new BluetoothGattDescriptor(CCC,17));
        service.addCharacteristic(state);
        if(server==null || !server.addService(service)){
            close(); throw new IllegalStateException("GATT service unavailable");
        }
    }
    public synchronized void onServiceAdded(int status,BluetoothGattService s){
        if(server==null || status!=0 || advertiser==null)return;
        advertiser.startAdvertising(new AdvertiseSettings.Builder().setConnectable(true)
            .setAdvertiseMode(AdvertiseSettings.ADVERTISE_MODE_BALANCED).build(),
            new AdvertiseData.Builder().addServiceUuid(new ParcelUuid(SERVICE)).build(),callback);
    }
    byte[] value(){return new byte[]{2,(byte)mode};}
    synchronized void publish(int next){
        if(server==null || (mode==next && Guard.now()-last<10000))return;
        mode=next;last=Guard.now();
        for(BluetoothDevice d:listeners)server.notifyCharacteristicChanged(d,state,false,value());
    }
    public synchronized void onConnectionStateChange(BluetoothDevice d,int status,int next){
        if(next==BluetoothProfile.STATE_DISCONNECTED)listeners.remove(d);
    }
    public synchronized void onCharacteristicReadRequest(BluetoothDevice d,int id,int offset,BluetoothGattCharacteristic c){
        if(server!=null)server.sendResponse(d,id,offset==0 && STATE.equals(c.getUuid())?0:6,0,value());
    }
    public synchronized void onDescriptorReadRequest(BluetoothDevice d,int id,int offset,BluetoothGattDescriptor c){
        if(server!=null)server.sendResponse(d,id,offset==0?0:7,0,new byte[]{(byte)(listeners.contains(d)?1:0),0});
    }
    public synchronized void onDescriptorWriteRequest(BluetoothDevice d,int id,BluetoothGattDescriptor c,
            boolean prepared,boolean response,int offset,byte[] b){
        boolean valid=CCC.equals(c.getUuid()) && !prepared && offset==0 && b.length==2 && b[1]==0 && (b[0]==0 || b[0]==1);
        if(valid){
            if(b[0]==1){listeners.add(d);Log.i(Guard.TAG,"iOS subscribed");}
            else listeners.remove(d);
        }
        if(response && server!=null)server.sendResponse(d,id,valid?0:6,0,null);
    }
    public synchronized void close(){
        if(server==null)return;
        try{
            if(advertiser!=null)advertiser.stopAdvertising(callback);
            for(BluetoothDevice d:listeners)server.cancelConnection(d);
        }finally{server.close();server=null;listeners.clear();}
    }
}
