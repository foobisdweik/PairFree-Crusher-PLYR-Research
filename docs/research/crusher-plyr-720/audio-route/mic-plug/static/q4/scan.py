import struct, sys
IMG = sys.argv[1]
BASE = 0x08015000
d = open(IMG, 'rb').read()
n = len(d)
hw = lambda o: struct.unpack_from('<H', d, o)[0]
A = lambda o: BASE + o
out = []
def p(s=''): out.append(s)

p('== a. 0x110F sites ==')
for o in range(0, n - 3, 2):
    if struct.unpack_from('<I', d, o)[0] == 0x110F:
        p('literal 0x0000110F at 0x%08X%s' % (A(o), '' if o % 4 == 0 else ' (unaligned)'))
for o in range(0, n - 3, 2):
    h1, h2 = hw(o), hw(o + 2)
    if (h1 & 0xFBF0) == 0xF240 and (h2 & 0x8000) == 0:
        imm4 = h1 & 0xF; i = (h1 >> 10) & 1
        imm3 = (h2 >> 12) & 7; rd = (h2 >> 8) & 0xF; imm8 = h2 & 0xFF
        imm16 = imm4 << 12 | i << 11 | imm3 << 8 | imm8
        if imm16 == 0x110F:
            p('MOVW r%d,#0x110F at 0x%08X' % (rd, A(o)))

p('')
p('== b. CMP Rn,#0x23 then CMP #0x0A or TBB/TBH within 64 bytes ==')
pairs = []
for o in range(0, n - 1, 2):
    h = hw(o)
    if (h & 0xF8FF) == 0x2823:
        rn = (h >> 8) & 7
        for q in range(o + 2, min(o + 64, n - 3), 2):
            h2 = hw(q)
            kind = None
            if (h2 & 0xF8FF) == 0x280A:
                kind = 'CMP r%d,#0x0A' % ((h2 >> 8) & 7)
            elif h2 == 0xE8DF and hw(q + 2) & 0xFFE0 == 0xF000:
                kind = 'TBB/TBH'
            if kind:
                pairs.append((A(o), A(q), rn, kind))
                p('CMP r%d,#0x23 at 0x%08X ; %s at 0x%08X' % (rn, A(o), kind, A(q)))
                break
p('pair count: %d' % len(pairs))

def bl_targets():
    for o in range(0, n - 3, 2):
        h1, h2 = hw(o), hw(o + 2)
        if 0xF000 <= h1 <= 0xF7FF and (h2 >> 14) == 3 and (h2 >> 12) & 1:
            s = (h1 >> 10) & 1
            j1 = (h2 >> 13) & 1; j2 = (h2 >> 11) & 1
            i1 = (~(j1 ^ s)) & 1; i2 = (~(j2 ^ s)) & 1
            imm = (s << 24) | (i1 << 23) | (i2 << 22) | ((h1 & 0x3FF) << 12) | ((h2 & 0x7FF) << 1)
            if s: imm -= 1 << 25
            yield A(o), A(o) + 4 + imm
KNOWN = {0x08127984: 'Slave gain setter', 0x081421E8: 'Slave 0x93 handler site (cmp r2,#0x93)'}
extra = [int(x, 16) for x in sys.argv[2:]]
for e in extra: KNOWN[e] = 'extra arg'
p('')
p('== c. BL calls to known Slave functions ==')
for site, t in bl_targets():
    if t in KNOWN:
        p('BL at 0x%08X -> 0x%08X (%s)' % (site, t, KNOWN[t]))
open('scan.txt', 'w').write('\n'.join(out) + '\n')
print('\n'.join(out))
