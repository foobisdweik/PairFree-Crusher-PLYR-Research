package local.plyr.guard;

import android.app.*;
import android.content.*;
import android.os.*;
import android.widget.*;
import android.view.*;
import static android.Manifest.permission.*;

public class Main extends Activity {
    static final String[] permissions = {BLUETOOTH_CONNECT, BLUETOOTH_SCAN, BLUETOOTH_ADVERTISE, POST_NOTIFICATIONS};
    static boolean allowed(Context c) {
        return c.checkSelfPermission(BLUETOOTH_CONNECT)==0 && c.checkSelfPermission(BLUETOOTH_SCAN)==0 && c.checkSelfPermission(BLUETOOTH_ADVERTISE)==0;
    }
    LinearLayout layout;
    TextView state;
    SharedPreferences prefs;
    Handler handler = new Handler(Looper.getMainLooper());
    Runnable refresh = new Runnable() {
        public void run() {
            state.setText(prefs.getBoolean("enabled",false) ? prefs.getString("status","Starting…") : "Stopped");
            handler.postDelayed(this,1000);
        }
    };
    TextView label(String text,int size,int color) {
        TextView t=new TextView(this);
        t.setText(text); t.setTextSize(size); t.setTextColor(color);
        t.setPadding(0,18,0,18); layout.addView(t);
        return t;
    }
    void button(String text, Runnable action) {
        Button b=new Button(this); b.setText(text); b.setAllCaps(false);
        b.setOnClickListener(v->action.run()); layout.addView(b);
    }
    public void onCreate(Bundle b) {
        super.onCreate(b);
        prefs=getSharedPreferences("guard",0);
        ScrollView scroll=new ScrollView(this);
        layout=new LinearLayout(this); layout.setOrientation(LinearLayout.VERTICAL);
        int pad=(int)(28*getResources().getDisplayMetrics().density);
        layout.setPadding(pad,pad*3,pad,pad*2);
        scroll.setBackgroundColor(0xff10161b); scroll.addView(layout); setContentView(scroll);
        label("CRUSHER   /   PLYR 720",13,0xff69e4c2);
        label("AUX Guard",34,0xffffffff);
        state=label("",20,0xff69e4c2);
        label("The Mac takes priority nearby. Away from it, this phone restores AUX and freezes jack detection. Audio stays on your chosen source.",16,0xffc4d0d6);
        button("Enable automatic guard",()->enable(false));
        button("Monitor only",()->enable(true));
        button("Stop phone guard",()->{
            prefs.edit().putBoolean("enabled",false).commit();
            stopService(new Intent(this,Guard.class));
        });
        label("Stopping leaves the current headset settings in place. After a headset restart, a guard may be needed to restore AUX.",14,0xffa1b3be);
    }
    boolean monitor;
    void enable(boolean readOnly) {
        monitor=readOnly;
        if(!allowed(this)) {requestPermissions(permissions,1);return;}
        prefs.edit().putBoolean("enabled",true).putBoolean("monitor",monitor).commit();
        startForegroundService(new Intent(this,Guard.class));
    }
    public void onRequestPermissionsResult(int code,String[] names,int[] result) {
        super.onRequestPermissionsResult(code,names,result);
        if(allowed(this)) enable(monitor);
    }
    public void onResume(){super.onResume();handler.post(refresh);}
    public void onPause(){handler.removeCallbacks(refresh);super.onPause();}
}
