package local.plyr.guard;

// Monotonic milliseconds. One request window per visit, never renewed by
// repeated requests alone. Valid polls renew the Mac's priority.
final class Ownership {
    private long active=-100000, request=-100000, until;
    synchronized void active(long t){active=Math.max(active,t);}
    synchronized void request(long t){
        if(t-request>30000)until=t+40000;
        request=Math.max(request,t);
    }
    synchronized boolean activeNow(long t){return t-active<24000;}
    synchronized boolean waiting(long t){return activeNow(t)||t<until;}
}
