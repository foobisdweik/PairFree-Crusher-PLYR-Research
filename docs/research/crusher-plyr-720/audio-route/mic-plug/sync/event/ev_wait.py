# Coordinator for open-ended runs: it prompts once when the Master watcher has its baselines, then waits until
# the stop file exists (the agent creates it when the user messages) or the timeout. Exit 0 stop, 2 timeout.
import os, subprocess, sys, time
out, tmo = sys.argv[1], float(sys.argv[2]); t0 = time.time(); DRY = os.environ.get('DRY') == '1'
msg = os.environ.get('READY_MSG', 'Watchers ready.'); stop = os.path.join(out, 'STOP'); ready = False
def note(m):
    print(time.strftime('%H:%M:%S'), m, flush=True)
    if not DRY: subprocess.run(['osascript', '-e', f'display notification "{m}" with title "PLYR test" sound name "Ping"'])
while time.time() - t0 < tmo:
    if os.path.exists(stop): print(time.strftime('%H:%M:%S'), 'stop file seen', flush=True); sys.exit(0)
    if not ready:
        try: ready = '"poll-start"' in open(os.path.join(out, 'master.jsonl')).read()
        except FileNotFoundError: pass
        if ready: note(msg)
    time.sleep(0.5)
note('Test timed out.'); sys.exit(2)
