"""Offline checks for SG200X Master .35. No transport or device access."""
from hashlib import sha256
import json
from pathlib import Path
from struct import unpack_from

IMAGE = (Path(__file__).resolve().parents[2] / "bluetooth-query/current-firmware"
         / "SG200X_Master_Headset_DFU_v1.0.0.35.decoded.bin")
BASE = 0x0806B000


def check(actual, expected, address):
    if actual != expected:
        raise ValueError(f"{address:#010x} expected {expected!r}, got {actual!r}")


def verify(data):
    check(sha256(data).hexdigest(),
          "7e30d46c9f52637cac42bf87e6b16f2614815601699caa5004c209807aba1cf6", BASE)

    def read(address, fmt="I"):
        return unpack_from("<" + fmt, data, address - BASE)[0]

    def string(address, name):
        value = name.encode("ascii") + b"\0"
        check(data[address - BASE:address - BASE + len(value)], value, address)

    def literal(address):
        instr = read(address, "H")
        check(instr & 0xF800, 0x4800, address)
        return read((address & ~3) + 4 + 4 * (instr & 255))

    def destination(address, tail):
        # Thumb-2 BL and unconditional B.W use S:I1:I2:imm10:imm11:0.
        hi, lo = unpack_from("<HH", data, address - BASE)
        check(hi & 0xF800, 0xF000, address)
        check(lo & 0xD000, 0x9000 if tail else 0xD000, address)
        sign = hi >> 10 & 1
        i1 = 1 ^ sign ^ (lo >> 13 & 1)
        i2 = 1 ^ sign ^ (lo >> 11 & 1)
        delta = (i1 << 23) + (i2 << 22) + ((hi & 1023) << 12) + ((lo & 2047) << 1)
        return address + 4 + delta - (sign << 24)

    def branch(address, target, tail=False):
        check(destination(address, tail), target, address)

    for entry, name, handler in [(0x0831CF64, "AT+BTULL", 0x081DF060),
                                 (0x0831D46C, "AT+BTSINKIT", 0x08207D68)]:
        string(read(entry), name)
        check(read(entry + 4), handler | 1, entry + 4)

    # Follow the initialized-data copy to the two registration sites.
    # This proves the descriptor mapping only. No BLE port is assumed.
    copy = 0x081A512C
    flash, ram, end = unpack_from("<III", data, copy - BASE)
    check((flash, ram, end), (0x0831C440, 0x0420DC80, 0x04210420), copy)
    for load, entry in [(0x081DF74C, 0x0831CF64), (0x08208C40, 0x0831D46C)]:
        check(literal(load), ram + entry - flash, load)
        branch(load + 2, 0x081D2660)

    # ATCI port filter, event queue, reader and indirect descriptor invocation.
    check(literal(0x081D2DFA), 0x081D2C65, 0x081D2DFA)
    check(literal(0x081D2E02), 0x081D2A95, 0x081D2E02)
    check(literal(0x081D2E08), 0x081D317D, 0x081D2E08)
    branch(0x081D2E18, 0x081EC414)
    check(read(0x081D2C7A), 0x7392F640, 0x081D2C7A)  # MOVW r3,#0xf92
    check(read(0x081D2A94, "H"), 0x2006, 0x081D2A94)
    check(literal(0x081D2A68), 0x0423A4F8, 0x081D2A68)
    branch(0x081D31B8, 0x081D3148)
    check(literal(0x081D3002), 0x081D2ACD, 0x081D3002)
    branch(0x081D2B26, 0x081D2800)
    for pc in (0x081EC7FA, 0x081D3228, 0x081D29DC):
        check(read(pc, "H"), 0x4798, pc)  # BLX r3
    for pc in (0x081F98E8, 0x081F99CC):
        branch(pc, 0x081F4054)

    for load, name, call, target in [
        (0x08208532, "START_STREAMING", 0x08208560, 0x0827904C),
        (0x0820856C, "SUSPEND_STREAMING", 0x082085A4, 0x082790F4),
        (0x082085F4, "GET_MUSIC_STATE", 0x08208606, 0x08213774),
        (0x081DF5FC, "DL_AM_MUTE", 0x081DF612, 0x081E634C),
        (0x081DF496, "disconnect_air_cis", 0x081DF4B8, 0x081E0C88),
    ]:
        string(literal(load), name)
        branch(call, target)
    string(literal(0x081DF618), "DL_AM_UNMUTE")
    check(read(0x081DF62C, "H"), 0xD0F0, 0x081DF62C)  # BEQ 081DF610
    check(literal(0x081E6358), 0x0423B074, 0x081E6358)
    for call in (0x081E6390, 0x081E63B6):
        branch(call, 0x0821F16C)
    check(literal(0x081DFD86), 0x0423AFDC, 0x081DFD86)
    branch(0x081E0CC0, 0x081DFC88)
    branch(0x081E0CFA, 0x081DFC88, tail=True)
    branch(0x08213784, 0x082126D8)
    check(literal(0x08211F48), 0x0423D350, 0x08211F48)

    # Check the 33 built-in RACE entries and direct Thumb calls only.
    # Indirect calls, runtime registration and other transports remain open.
    targets = {0x081DF060, 0x08207D68, 0x081E3F4C, 0x081E0C88, 0x082790F4, 0x081E634C}
    table = read(0x081F4160)
    check(table, 0x082F9BB8, 0x081F4160)
    check(unpack_from("<HHI", data, table + 8 * 8 - BASE),
          (0x1680, 0x16FF, 0x081F3E15), table + 64)
    branch(0x081F3E52, 0x081F3D50, tail=True)
    branch(0x081F3D64, 0x081F3F5E)
    check(read(0x081F3D80), 0x681268AA, 0x081F3D80)

    # Lookup 0 matches +0x50 in one of six 0x90-byte source records.
    root = literal(0x08211FBE)
    check(root, 0x0423D350, 0x08211FBE)
    check(read(0x08211FC4, "H"), 0x2C06, 0x08211FC4)
    check(read(0x08211FFA, "H"), 0x2290, 0x08211FFA)
    check(read(0x08212000), 0x74EAF504, 0x08212000)  # ADD.W r4,r4,#0x1d4
    check(read(0x08211FEE), 0x1224F8D2, 0x08211FEE)  # LDR.W r1,[r2,#0x224]
    slots = [root + 0x1D4 + 0x90 * i + 0x6D for i in range(6)]
    check(slots, [0x0423D591, 0x0423D621, 0x0423D6B1,
                  0x0423D741, 0x0423D7D1, 0x0423D861], root)

    # Check start/suspend indications and confirmations through both layers.
    check(literal(0x0820F576), 0x3C001208, 0x0820F576)
    for index, load, dest in [(4, 0x0827946A, 0x0820F630), (5, 0x08279480, 0x0820F5FC),
                              (6, 0x0827950C, 0x0820F646), (7, 0x08279520, 0x0820F63A)]:
        check(literal(load), 0x3C001200 + index, load)
        tbb = 0x0820F592
        check(tbb + 2 * read(tbb + index, "B"), dest, tbb + index)
    branch(0x0820F618, 0x0820EC9C)
    branch(0x0820F634, 0x0820EC9C)
    branch(0x0820F640, 0x0820EDE8)
    for pc, value in [(0x0820ECF4, 1), (0x0820EE12, 0)]:
        check(read(pc, "H"), 0x2300 + value, pc)
        check(read(pc + 2), 0x306DF884, pc + 2)  # STRB.W r3,[r4,#0x6d]
    for pc in (0x081E583A, 0x081E5F28, 0x081E566A, 0x081E5496):
        check(literal(pc), 0x0423B074, pc)
    for pc in (0x081E5706, 0x081E57BE, 0x081E59B4):
        branch(pc, 0x081E5668)
    for entry in range(table, table + 33 * 8, 8):
        check((read(entry + 4) & ~1) in targets, False, entry)
    for pc in range(0x081EEE66, 0x081FB000, 2):
        if read(pc, "H") & 0xF800 != 0xF000:
            continue
        code = read(pc + 2, "H") & 0xD000
        if code in (0x9000, 0xD000):
            check(destination(pc, code == 0x9000) in targets, False, pc)

    # Internal ULL message numbers belong to a different table from RACE IDs.
    check(read(0x08238B32, "H"), 0x2001, 0x08238B32)  # MOVS r0,1
    branch(0x08238B34, 0x081DEF30)
    branch(0x081DEF32, 0x081E43F8)
    check(literal(0x081E441E), 0x0423B01C, 0x081E441E)
    branch(0x081EB796, 0x081E3F4C)
    table = 0x081E3FA4
    for msg, dest in [(5, 0x081E40D2), (6, 0x081E4108), (8, 0x081E4148)]:
        slot = table + (msg - 2) * 2
        check(table + read(slot, "H") * 2, dest, slot)
    branch(0x081E8E56, 0x081E634C, tail=True)
    check(literal(0x081E4158), 0x0423B01C, 0x081E4158)
    check(read(0x081E4160), 0xD1022B02, 0x081E4160)  # CMP r3,2 / BNE 081E416A
    branch(0x081E4164, 0x081EA548)
    branch(0x081EA5EA, 0x081E0C88)
    branch(0x081E416A, 0x081E8E62)
    check(read(0x081E8E62, "H"), 0x4770, 0x081E8E62)  # BX LR


def replay_dongle(run):
    """Replay recorded changes only. Timestamps reflect sequential reads."""
    path = Path(__file__).resolve().parents[1] / "mic-plug/live" / run / "master.jsonl"
    link, votes, path_word = "ram:04247C1C", "ram:0420F4D8", "ram:0420F43C"
    fields = {link: 1, votes: 1, path_word: 3}
    transitions = {key: [] for key in fields}
    previous = {}
    with path.open() as stream:
        for line, row in enumerate(map(json.loads, stream), 1):
            key = row.get("key")
            if key not in fields or row["kind"] not in ("baseline", "change"):
                continue
            if row["kind"] == "baseline":
                check(row["status"], 0, line)
                word = row["value"]
            else:
                check(row["from"], previous[key], line)
                word = row["to"]
            previous[key] = word
            value = bytes.fromhex(word)[fields[key]]
            events = transitions[key]
            if not events or events[-1][0] != value:
                events.append((value, row["t"], row.get("cycle")))
    for key, events in transitions.items():
        expected = [1, 0, 1] if key == path_word else [0, 1, 0]
        check([e[0] for e in events], expected, int(key[4:], 16))
    for i in (1, 2):
        check(transitions[link][i][2], transitions[votes][i][2], i)
    delay = transitions[path_word][2][1] - transitions[link][2][1]
    print(f"{run} link and vote agree on both edges. AUX gate observed back after {delay:.3f}s.")


if __name__ == "__main__":
    verify(IMAGE.read_bytes())
    print("Master .35 static checks passed for Bluetooth music, ULL mute, CIS and role dispatch.")
    for run in ("dongle-mute-1", "dongle-mute-2"):
        replay_dongle(run)
