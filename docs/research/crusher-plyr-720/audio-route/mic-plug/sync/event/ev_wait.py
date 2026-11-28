# Coordinator for open-ended runs: it prompts once when both watchers have a baseline for every key they poll,
# then waits until the stop file exists (the agent creates it when the user messages) or the timeout.
# Exit 0 stop, 2 timeout.
# plyr_watch prints "poll-start" before the first poll is answered, so that line alone does not mean the initial
# state is recorded. Each watcher's "start" line lists its keys ("addrs"); a key is ready at its "baseline" line.
import json, os, subprocess, sys, time
out, tmo = sys.argv[1], float(sys.argv[2]); t0 = time.time(); DRY = os.environ.get('DRY') == '1'
msg = os.environ.get('READY_MSG', 'Watchers ready.'); stop = os.path.join(out, 'STOP'); ready = False
STREAMS = ('master.jsonl', 'slave.jsonl')
def note(m):
    print(time.strftime('%H:%M:%S'), m, flush=True)
    if not DRY: subprocess.run(['osascript', '-e', f'display notification "{m}" with title "PLYR test" sound name "Ping"'])
def stream_state(name):
    """(keys, baseline status by key) for one watcher, or None before its start line."""
    keys, status = None, {}
    try: lines = open(os.path.join(out, name)).read().split('\n')
    except FileNotFoundError: return None
    for line in lines:
        try: j = json.loads(line)
        except ValueError: continue  # an empty or half-written last line
        if j.get('kind') == 'start': keys = list(j.get('addrs', []))
        elif j.get('kind') == 'baseline' and 'key' in j: status.setdefault(j['key'], j.get('status', 0))
    return None if keys is None else (keys, status)
def check_ready():
    """None while a key has no baseline yet, else the list of keys whose baseline status was not 0."""
    bad = []
    for name in STREAMS:
        s = stream_state(name)
        if s is None: return None
        keys, status = s
        if any(k not in status for k in keys): return None
        bad += [k for k in keys if status[k] != 0]
    return bad
last_wait = 0
while time.time() - t0 < tmo:
    if os.path.exists(stop): print(time.strftime('%H:%M:%S'), 'stop file seen', flush=True); sys.exit(0)
    if not ready:
        bad = check_ready()
        if bad is not None:
            ready = True
            note(msg if not bad else f'{msg} Baseline read failed for: {", ".join(bad)}')
        elif time.time() - last_wait > 30:
            last_wait = time.time(); print(time.strftime('%H:%M:%S'), 'waiting for baselines', flush=True)
    time.sleep(0.5)
note('Test timed out.'); sys.exit(2)
