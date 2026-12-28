package local.plyr.guard;

import java.util.Arrays;
import java.io.IOException;

final class Race {
    static final int PATH=0x0420F43C,VOTES=0x0420F4D8,LINE=0x042479DC,STREAM=0x0423F828,
        JACK=0x04247684,ULL=0x04247C1C,SETTER=0x0423BE44;
    static byte[] bytes(int... values){
        byte[] out=new byte[values.length];
        for(int i=0;i<values.length;i++)out[i]=(byte)values[i];
        return out;
    }
    static int word(byte[] b,int i){return (b[i]&255)|((b[i+1]&255)<<8);}
    static byte[] join(byte[] a,byte[] b){
        byte[] out=Arrays.copyOf(a,a.length+b.length);
        System.arraycopy(b,0,out,a.length,b.length);return out;
    }
    static byte[] frame(int command,byte[] body){
        int n=2+body.length;
        return join(bytes(5,90,n,n>>8,command,command>>8),body);
    }
    static byte[] relay(int cmd,byte[] data){
        return frame(0xd01,join(bytes(0,2),frame(cmd,data)));
    }
    static byte[] read(int address){
        return relay(0x1680,bytes(0,0,address,address>>8,address>>16,address>>24));
    }
    static final byte[] NV=relay(0xa0c,bytes(0x23,0xf3,0,1)),
        ON=relay(0x0900,bytes(10,0,1)), FREEZE=relay(0xa0d,bytes(0x23,0xf3,48,0)),
        MIX=relay(0x2c83,bytes(11,0));
    static void check(boolean ok,String msg)throws IOException{if(!ok)throw new IOException(msg);}
    // Match both the Master relay and the inner response. Never accept a relay ACK.
    static byte[] response(byte[] req,byte[] f)throws IOException{
        if(f.length<15 || word(f,0)!=0x5d05 || word(f,2)!=f.length-4 ||
           word(f,4)!=0xd01 || word(f,6)!=0x200 || word(f,8)!=0x5b05 ||
           word(f,10)!=f.length-12 || word(f,12)!=word(req,12))return null;
        byte[] b=Arrays.copyOfRange(f,14,f.length);
        switch(word(req,12)){
            case 0x1680:
                if(b.length!=11 || !Arrays.equals(b,3,7,req,16,20))return null;
                check(b[0]==0,"RAM read rejected");return Arrays.copyOfRange(b,7,11);
            case 0xa0c:
                check(b.length==7 && b[0]==0 && word(b,1)==0xf323 && word(b,3)==2 &&
                     (b[5]==48 || b[5]==49) && b[6]==0,"Unexpected F323");
                return Arrays.copyOfRange(b,5,7);
            case 0x0900: check(Arrays.equals(b,bytes(10,0,0)),"AUX rejected");break;
            case 0xa0d: check(Arrays.equals(b,bytes(0,35,243)),"Freeze rejected");break;
            case 0x2c83:
                if(b.length<4 || word(b,1)!=11)return null;
                check(b[0]==0,"Mix read failed");break;
            default: throw new IOException("Unsupported command");
        }
        return b;
    }
    enum Action { WAIT, ON, FREEZE, RUNNING }
    static final class Policy {
        int unhealthy;
        Action decide(boolean busy,boolean running,boolean frozen,int path){
            if(busy){unhealthy=0;return Action.WAIT;}
            if(!running){
                unhealthy++;
                return path==1 && unhealthy<2?Action.WAIT:Action.ON;
            }
            unhealthy=0;
            return frozen?Action.RUNNING:Action.FREEZE;
        }
    }
}
