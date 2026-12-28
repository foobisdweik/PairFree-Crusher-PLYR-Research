# Coordinator for the aux source swap test. It reads the watcher files as they grow and moves through
# the steps when it sees each event, not by clock time. It notifies the user of each next step.
# Steps: Mac unplug (Mac default output leaves External Headphones, or headset jack detect 1 -> 0),
# iPhone plug (jack detect 0 -> 1), iPhone unplug (jack detect 1 -> 0), Mac plug (default output back).
# End: Mac plug seen, then 20 s more. Exit codes: 0 done, 2 timeout.
import json, os, subprocess, sys, time
out, tmo = sys.argv[1], float(sys.argv[2]); t0 = time.time()
DRY = os.environ.get('DRY') == '1'  # dry run: log the prompts, show no notifications
def note(msg):
    print(time.strftime('%H:%M:%S'), msg, flush=True)
    if not DRY: subprocess.run(['osascript', '-e', f'display notification "{msg}" with title "PLYR test" sound name "Ping"'])
def lines(name, pos):
    try:
        with open(os.path.join(out, name)) as f:
            f.seek(pos[name]); data = f.read()
    except FileNotFoundError:
        return []
    cut = data.rfind('\n') + 1; pos[name] += cut
    return [json.loads(l) for l in data[:cut].splitlines() if l.startswith('{')]
pos = {'master.jsonl': 0, 'mac.jsonl': 0}; jack = None; mac_hp = None
step = 0; t_step = time.time(); end_at = None; nudged = False
ready = False
while time.time() - t0 < tmo:
    for o in lines('master.jsonl', pos):
        if o.get('key') == 'ram:04247684' and o['kind'] in ('baseline', 'change'):
            v = o.get('value', o.get('to')); new = int(v[4:6], 16)
            if jack is not None and new != jack: print(time.strftime('%H:%M:%S'), f'jack detect {jack} -> {new}', flush=True)
            prev, jack = jack, new
            if prev == 1 and new == 0 and step == 0: step = 1; t_step = time.time(); note('MacBook unplug seen. Step 2: plug the cable into the iPhone (audio playing).')
            elif prev == 0 and new == 1 and step == 1: step = 2; t_step = time.time(); note('iPhone plug seen by the headset. Listen about 30 s, then unplug from the iPhone.')
            elif prev == 1 and new == 0 and step == 2: step = 3; note('Unplug seen. Step 4: plug the cable back into the MacBook.')
    for o in lines('mac.jsonl', pos):
        if o['kind'] == 'baseline': mac_hp = o['state'].get('default_out') == 'External Headphones'
        elif o['kind'] == 'change' and o['key'] == 'default_out':
            print(time.strftime('%H:%M:%S'), f"Mac default output {o['from']} -> {o['to']}", flush=True)
            hp = o['to'] == 'External Headphones'
            if mac_hp and not hp and step == 0: step = 1; t_step = time.time(); note('MacBook unplug seen. Step 2: plug the cable into the iPhone (audio playing).')
            if hp and not mac_hp and step >= 1 and end_at is None: end_at = time.time() + 20; note('MacBook plug seen. Recording 20 s more, then done.')
            mac_hp = hp
    if not ready and jack is not None and mac_hp is not None:
        ready = True; note('Watchers ready. Step 1: unplug the 3.5 mm cable from the MacBook.')
    if step == 1 and not nudged and time.time() - t_step > 90:
        nudged = True; note('No jack detect from the iPhone after 90 s. Continue: unplug from the iPhone, then plug into the MacBook.')
    if end_at and time.time() > end_at: note('Test finished.'); sys.exit(0)
    time.sleep(0.3)
note('Test timed out.'); sys.exit(2)
