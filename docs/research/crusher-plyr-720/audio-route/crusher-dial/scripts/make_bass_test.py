# bass-test.wav: six 60 Hz pulses (0.5 s on, 0.5 s off), 1 s silence, then 2 s of 440 Hz. 44.1 kHz, 16-bit stereo, -12 dBFS.
import math, struct, sys, wave
sr, amp = 44100, 0.25 * 32767
def tone(f, s):
    n = int(sr * s); r = int(sr * 0.01)  # 10 ms fade in and out, so the edges do not click
    return [amp * min(1, i / r, (n - i) / r) * math.sin(2 * math.pi * f * i / sr) for i in range(n)]
def gap(s): return [0.0] * int(sr * s)
x = []
for _ in range(6): x += tone(60, 0.5) + gap(0.5)
x += gap(0.5) + tone(440, 2.0) + gap(0.5)
w = wave.open(sys.argv[1], 'wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(sr)
w.writeframes(b''.join(struct.pack('<hh', int(v), int(v)) for v in x)); w.close()
print(f'{len(x) / sr:.1f} s')
