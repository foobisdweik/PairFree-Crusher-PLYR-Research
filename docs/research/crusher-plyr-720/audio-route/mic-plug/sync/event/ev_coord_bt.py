# Coordinator for the Bluetooth-plus-iPhone-aux test. It moves through the steps on events, not clock time,
# and prompts the user with macOS notifications (DRY=1: log the prompts only).
# Step 0: cable in the iPhone with audio playing (headset jack detect 1 and the Mac output is not
#         External Headphones). Step 1: Mac audio starts on the PLYR over Bluetooth (the PLYR device
#         runs for more than 3 s, so a 1.5 s alert sound does not count). Step 2: Mac audio stops.
# Step 3: cable back in the MacBook (Mac output back to External Headphones). End 20 s later.
import json, os, subprocess, sys, time
out, tmo = sys.argv[1], float(sys.argv[2]); t0 = time.time(); DRY = os.environ.get('DRY') == '1'
PLYR = 'dev[CRUSHER PLYR 720 XBOX].running'
def note(msg):
    print(time.strftime('%H:%M:%S'), msg, flush=True)
    if not DRY: subprocess.run(['osascript', '-e', f'display notification "{msg}" with title "PLYR test" sound name "Ping"'])
def log(msg): print(time.strftime('%H:%M:%S'), msg, flush=True)
def lines(name, pos):
    try:
        with open(os.path.join(out, name)) as f:
            f.seek(pos[name]); data = f.read()
    except FileNotFoundError:
        return []
    cut = data.rfind('\n') + 1; pos[name] += cut
    return [json.loads(l) for l in data[:cut].splitlines() if l.startswith('{')]
pos = {'master.jsonl': 0, 'mac.jsonl': 0}
jack = None; seen_out = False; out_hp = None; plyr_run = None; run_since = None
step = -1; end_at = None
while time.time() - t0 < tmo:
    for o in lines('master.jsonl', pos):
        if o.get('key') == 'ram:04247684' and o['kind'] in ('baseline', 'change'):
            new = int(o.get('value', o.get('to'))[4:6], 16)
            if jack is not None and new != jack: log(f'jack detect {jack} -> {new}')
            jack = new
            if new == 0: seen_out = True
    for o in lines('mac.jsonl', pos):
        if o['kind'] == 'baseline':
            out_hp = o['state'].get('default_out') == 'External Headphones'; plyr_run = o['state'].get(PLYR) == '1'
        elif o['kind'] == 'change':
            if o['key'] == 'default_out': log(f"Mac default output {o['from']} -> {o['to']}"); out_hp = o['to'] == 'External Headphones'
            if o['key'] == PLYR:
                log(f"PLYR Bluetooth output running {o['from']} -> {o['to']}"); plyr_run = o['to'] == '1'
                run_since = time.time() if plyr_run else None
    if jack is None or out_hp is None: time.sleep(0.3); continue
    if step == -1:
        step = 0; note('Watchers ready. Step 1: put the cable in the iPhone and play iPhone audio.')
    if step == 0 and seen_out and jack == 1 and not out_hp:  # a new plug, not the jack still in the Mac
        step = 1; note('iPhone aux seen. Step 2: play Mac audio (it goes to the PLYR over Bluetooth). Listen to both.')
    elif step == 1 and plyr_run and run_since and time.time() - run_since > 3:
        step = 2; log('Mac Bluetooth audio running for 3 s'); note('Mac Bluetooth audio seen. Listen about 30 s, then pause the Mac audio.')
    elif step == 2 and plyr_run is False and not out_hp:  # a pause, not the output moving back to the Mac
        step = 3; note('Mac audio stop seen. Step 4: plug the cable back into the MacBook.')
    elif step == 3 and out_hp and end_at is None:
        end_at = time.time() + 20; note('MacBook plug seen. Recording 20 s more, then done.')
    if end_at and time.time() > end_at: note('Test finished.'); sys.exit(0)
    time.sleep(0.3)
note('Test timed out.'); sys.exit(2)
