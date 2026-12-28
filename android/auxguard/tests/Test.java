package local.plyr.guard;
import java.util.*;
import static local.plyr.guard.Race.*;

class Test {
    static byte[] hex(String s){return HexFormat.of().parseHex(s);}
    static void reject(byte[] request,String data)throws Exception{
        try{response(request,hex(data));throw new AssertionError("accepted invalid response");}
        catch(java.io.IOException expected){}
    }
    public static void main(String[] args)throws Exception{
        assert Arrays.equals(Race.ON,hex("055a0d00010d0002055a050000090a0001"));
        assert Arrays.equals(Race.FREEZE,hex("055a0e00010d0002055a06000d0a23f33000"));
        assert Arrays.equals(read(JACK),hex("055a1000010d0002055a08008016000084762404"));
        assert response(Race.ON,hex("055d0d00010d0002055b050000090a0000"))!=null;
        assert response(Race.ON,hex("055d0d00010d0001055b050000090a0000"))==null;
        reject(Race.ON,"055d0d00010d0002055b050000090a0001");
        assert response(Race.FREEZE,hex("055d0d00010d0002055b05000d0a0023f3"))!=null;
        reject(NV,"055d1100010d0002055b09000c0a0023f302003200");
        assert Arrays.equals(response(NV,hex("055d1100010d0002055b09000c0a0023f302003000")),bytes(48,0));
        Policy p=new Policy();
        assert p.decide(true,false,true,0)==Action.WAIT;
        assert p.decide(false,false,true,0)==Action.ON;
        assert p.decide(false,true,false,1)==Action.FREEZE;
        assert p.decide(false,true,true,1)==Action.RUNNING;
        assert p.decide(false,false,true,1)==Action.WAIT;
        assert p.decide(false,false,true,1)==Action.ON;
        Ownership o=new Ownership();
        assert !o.waiting(0);
        o.active(100);assert o.waiting(24099);assert !o.waiting(24100);
        o.request(30000);o.request(50000);assert o.waiting(69999);assert !o.waiting(70000);
        o.request(85000);assert o.waiting(85001);
        System.out.println("Protocol, route and handoff checks passed");
    }
}
