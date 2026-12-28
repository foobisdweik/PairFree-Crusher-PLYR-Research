package local.plyr.guard;
import android.content.*;
public class Boot extends BroadcastReceiver {
    public void onReceive(Context c,Intent i) {
        if(Main.allowed(c) && c.getSharedPreferences("guard",0).getBoolean("enabled",false))
            c.startForegroundService(new Intent(c,Guard.class));
    }
}
