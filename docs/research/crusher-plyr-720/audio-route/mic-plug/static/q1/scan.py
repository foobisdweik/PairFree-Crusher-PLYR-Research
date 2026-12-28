import struct, sys
IMG = sys.argv[1]
BASE = 0x0806B000
d = open(IMG, 'rb').read()
n = len(d)
out = []
cnt = {}
def add(addr, kind, rn, rt, off):
    cnt[kind] = cnt.get(kind, 0) + 1
    out.append((addr, kind, rn, rt, off))
for i in range(0, n - 3, 2):
    h1, h2 = struct.unpack_from('<HH', d, i)
    addr = BASE + i
    top = h1 & 0xFFF0
    imm12 = h2 & 0xFFF
    rt = h2 >> 12
    rn = h1 & 0xF
    if top == 0xF880 and imm12 == 0x025:
        add(addr, 'STRB.W', rn, rt, 0x25)
    elif 0x08244000 <= addr <= 0x08249000:
        if top == 0xF8A0 and imm12 == 0x024:
            add(addr, 'STRH.W', rn, rt, 0x24)
        elif top == 0xF8C0 and imm12 == 0x024:
            add(addr, 'STR.W', rn, rt, 0x24)
    if 0x08244000 <= addr <= 0x08249000:
        if (h1 & 0xF800) == 0x8000 and ((h1 >> 6) & 0x1F) * 2 == 0x24:
            add(addr, 'STRH.T1', (h1 >> 3) & 7, h1 & 7, 0x24)
        elif (h1 & 0xF800) == 0x6000 and ((h1 >> 6) & 0x1F) * 4 == 0x24:
            add(addr, 'STR.T1', (h1 >> 3) & 7, h1 & 7, 0x24)
out.sort()
with open(sys.argv[2], 'w') as f:
    f.write('addr\tkind\tRn\tRt\toffset\n')
    for a, k, rn, rt, off in out:
        f.write('0x%08X\t%s\tr%d\tr%d\t0x%X\n' % (a, k, rn, rt, off))
    f.write('# counts: ' + ', '.join('%s=%d' % kv for kv in sorted(cnt.items())) + '\n')
print(cnt, len(out))
