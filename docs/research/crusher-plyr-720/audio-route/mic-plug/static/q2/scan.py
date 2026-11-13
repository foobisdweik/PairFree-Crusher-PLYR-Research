#!/usr/bin/env python3
"""Scan the firmware image for literals near 0x042479A6 and the byte accesses that use them."""
import struct, sys, os

HERE = os.path.dirname(os.path.abspath(__file__))
R = os.path.abspath(os.path.join(HERE, "../../../.."))
IMG = os.path.join(R, "bluetooth-query/current-firmware/SG200X_Master_Headset_DFU_v1.0.0.35.decoded.bin")
BASE = 0x0806B000
GUARD = 0x042479A6
TARGETS = {0x042479A0, 0x042479A1, 0x042479A2, 0x042479A3, 0x042479A4,
           0x042479A5, 0x042479A6, 0x04247994, 0x0424799C}

d = open(IMG, "rb").read()
n = len(d)
hw = lambda o: struct.unpack_from("<H", d, o)[0]

out = []
P = out.append

# a. literals
lits = []
for off in range(0, n - 3, 4):
    v = struct.unpack_from("<I", d, off)[0]
    if v in TARGETS:
        lits.append((off, v))
P("== a. literals ==")
for off, v in lits:
    P("literal 0x%08X value 0x%08X" % (off + BASE, v))

# b. loads
loads = []  # (load_off, rt, lit_off, value)
for lo, v in lits:
    start = max(0, lo - 4096)
    for o in range(start, lo + 1, 2):
        h = hw(o)
        pc4 = ((o + BASE + 4) & ~3) - BASE
        if (h & 0xF800) == 0x4800:
            rt = (h >> 8) & 7
            tgt = pc4 + (h & 0xFF) * 4
            if tgt == lo:
                loads.append((o, rt, lo, v, "LDR"))
        elif h in (0xF8DF, 0xF85F) and o + 4 <= n:
            h2 = hw(o + 2)
            rt = h2 >> 12
            imm = h2 & 0xFFF
            tgt = pc4 + imm if h == 0xF8DF else pc4 - imm
            if tgt == lo:
                loads.append((o, rt, lo, v, "LDR.W"))
loads.sort()
P("")
P("== b. loads ==")
for o, rt, lo, v, k in loads:
    P("load 0x%08X %s r%d <- literal 0x%08X value 0x%08X" % (o + BASE, k, rt, lo + BASE, v))

# c. byte accesses
def decode(o, rt):
    """Return (kind, offset, size) when the instruction at o is a byte access with base rt."""
    h = hw(o)
    for pat, name in ((0x7000, "STRB"), (0x7800, "LDRB")):
        if (h & 0xF800) == pat:
            rn = (h >> 3) & 7
            if rn == rt:
                return name, (h >> 6) & 0x1F, 2, h & 7
    for pat, name in ((0xF880, "STRB.W"), (0xF890, "LDRB.W")):
        if (h & 0xFFF0) == pat and (h & 0xF) == rt and o + 4 <= n:
            h2 = hw(o + 2)
            return name, h2 & 0xFFF, 4, h2 >> 12
    return None

def is32(h):
    return (h >> 11) in (0x1D, 0x1E, 0x1F)

P("")
P("== c. byte accesses within next 24 instructions of each load ==")
flagged = []
for o, rt, lo, v, k in loads:
    P("load 0x%08X r%d = 0x%08X" % (o + BASE, rt, v))
    p = o + (4 if k == "LDR.W" else 2)
    for _ in range(24):
        if p + 2 > n:
            break
        h = hw(p)
        r = decode(p, rt)
        if r:
            name, off, size, rd = r
            absa = v + off
            flag = " <== GUARD 0x042479A6" if absa == GUARD else ""
            P("  0x%08X %-6s r%d, [r%d,#%d] abs=0x%08X%s" % (p + BASE, name, rd, rt, off, absa, flag))
            if absa == GUARD:
                flagged.append((o + BASE, p + BASE, name))
            p += size
        else:
            p += 4 if is32(h) else 2
P("")
P("== flagged (absolute address 0x042479A6) ==")
for a, b, nme in flagged:
    P("load 0x%08X access 0x%08X %s" % (a, b, nme))
P("")
P("== load site list ==")
P(" ".join("0x%08X" % (o + BASE) for o, *_ in loads))

open(os.path.join(HERE, "accesses.txt"), "w").write("\n".join(out) + "\n")
print("\n".join(out))
