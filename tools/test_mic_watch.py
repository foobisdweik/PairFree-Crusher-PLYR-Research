"""tools/crusherble/mic_watch.py must find the boom mic faults that the saved headset captures are known to hold."""
import importlib.util
import json
from pathlib import Path
import re
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location("mic_watch", ROOT / "tools/crusherble/mic_watch.py")
mw = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mw)


def saved(name):
    return mw.analyse(mw.load(mw.LIVE / name))


def kinds(a):
    return [kind for _, kind, _ in a["problems"]]


class SavedCaptures(unittest.TestCase):
    def test_aux_that_never_returned_after_a_plug(self):  # STREAM 210
        a = saved("mic-plug-sync-2")
        self.assertEqual([True, False], [bool(e["in"]) for e in a["edges"]])
        self.assertEqual(["AUX stayed off"], kinds(a))
        self.assertIn("close to a mic plug", a["problems"][0][2])

    def test_short_cuts_at_each_plug_and_unplug(self):  # STREAM 339
        a = saved("mic-jack-2")
        self.assertEqual(4, len(a["edges"]))
        self.assertEqual({"AUX cut", "Jack dip"}, set(kinds(a)))
        for edge in a["edges"]:
            self.assertTrue(any(-3 <= t - edge["t"] <= 12 for t, _, _ in a["problems"]))

    def test_aux_lost_after_a_call(self):  # STREAM 299, 300
        a = saved("mic-aux-1")
        self.assertEqual(3, len(a["calls"]))
        self.assertEqual(["Jack dip", "AUX stayed off"], kinds(a))
        self.assertIn("the end of a call", a["problems"][1][2])
        self.assertIn("stopped detecting", a["problems"][1][2])

    def test_a_reply_for_another_setting_is_ignored(self):  # late 000B replies under the 000C key in mic-aux-1
        self.assertEqual({}, mw.decode("get:2C83:0C00", "000b000a"))
        self.assertEqual({"mic volume": 15}, mw.decode("get:2C83:0C00", "000c000f"))
        self.assertEqual({"sidetone level": -6}, mw.decode("get:2C83:0600", "000600faff"))
        self.assertNotIn("Setting moved", kinds(saved("mic-aux-1")))


class Rules(unittest.TestCase):
    def capture(self, *rows, end=True):
        folder = Path(self.enterContext(tempfile.TemporaryDirectory()))
        base = [{"kind": "start", "epoch": 100.0, "t": 0.0, "addrs": [], "slow": ["get:2C83:0D00"]}]
        for key, value in (("ram:04247728", "00010000"), ("slave:14235ED4", "00000000"), ("get:2C83:0D00", "000d0000")):
            base.append({"kind": "baseline", "key": key, "value": value, "status": 0, "t": 1.0})
        lines = [*base, *rows] + ([{"kind": "end", "t": 60.0}] if end else [])
        (folder / "plyr.jsonl").write_text("\n".join(map(json.dumps, lines)) + "\n" + ("" if end else '{"kind": "cha'))
        return folder

    def test_one_chip_missing_the_plug_and_a_mute_change(self):
        a = mw.analyse(mw.load(self.capture(
            {"kind": "change", "key": "slave:14235ED4", "from": "00000000", "to": "00000100", "t": 20.0},
            {"kind": "change", "key": "get:2C83:0D00", "from": "000d0000", "to": "000d0001", "t": 24.0})))
        self.assertEqual(["Chips disagree", "Setting moved"], kinds(a))

    def test_a_cut_is_found_when_aux_is_forced_and_the_jack_reads_0(self):
        a = mw.analyse(mw.load(self.capture(
            {"kind": "baseline", "key": "ram:04247684", "value": "00010000", "status": 0, "t": 1.1},
            {"kind": "baseline", "key": "ram:0420F43C", "value": "05011a01", "status": 0, "t": 1.1},
            {"kind": "baseline", "key": "ram:0420F4D8", "value": "00000101", "status": 0, "t": 1.1},
            {"kind": "change", "key": "slave:14235ED4", "from": "00000000", "to": "00000100", "t": 20.0},
            {"kind": "change", "key": "ram:04247728", "from": "00010000", "to": "01010000", "t": 20.5},
            {"kind": "change", "key": "ram:0420F43C", "from": "05011a01", "to": "05001a01", "t": 22.0},
            {"kind": "change", "key": "ram:0420F43C", "from": "05001a01", "to": "05011a01", "t": 23.5})))
        self.assertEqual(["AUX cut"], kinds(a))
        self.assertIn("AUX was forced on", mw.report("x", a))

    def test_the_mute_key_is_not_a_cut_or_a_fault(self):  # mic-path-1, 155.6 s: AUX kept playing
        a = mw.analyse(mw.load(self.capture(
            {"kind": "baseline", "key": "ram:0420F43C", "value": "05011a01", "status": 0, "t": 1.1},
            {"kind": "baseline", "key": "ram:0420F4D8", "value": "00000101", "status": 0, "t": 1.1},
            {"kind": "baseline", "key": "slave:14235ED0", "value": "00000000", "status": 0, "t": 1.1},
            {"kind": "change", "key": "slave:14235ED4", "from": "00000000", "to": "00000100", "t": 20.0},
            {"kind": "change", "key": "ram:04247728", "from": "00010000", "to": "01010000", "t": 20.1},
            {"kind": "change", "key": "slave:14235ED0", "from": "00000000", "to": "00000001", "t": 21.4},
            {"kind": "change", "key": "ram:0420F4D8", "from": "00000101", "to": "00000001", "t": 21.6},
            {"kind": "change", "key": "get:2C83:0D00", "from": "000d0000", "to": "000d0001", "t": 22.6})))
        self.assertEqual([], kinds(a))

    def test_mac_inputs(self):  # Firas's input volume was 0 during mic-path-1
        folder = self.capture()
        rows = [{"kind": "baseline", "t": 0, "epoch": 100.0, "state": {f"dev[{mw.PLYR}].in_volume": "0.00"}},
                {"kind": "change", "t": 9, "key": "dev[External Microphone].in_ch", "from": "(none)", "to": "1"}]
        (folder / "mac.jsonl").write_text("\n".join(map(json.dumps, rows)))
        a = mw.analyse(mw.load(folder))
        self.assertEqual(["Mac input muted"], kinds(a))
        self.assertIn("Mac External Microphone input channels", [c[1] for c in a["changes"]])

    def test_lost_link_and_half_written_line(self):
        folder = self.capture({"kind": "error", "msg": "disconnected", "t": 30.0}, end=False)
        a = mw.analyse(mw.load(folder))
        self.assertEqual(["Capture stopped"], kinds(a))
        self.assertIn("did not end normally", mw.report("x", a))

    def test_notes_use_the_headset_clock(self):
        folder = self.capture()
        (folder / "marks.jsonl").write_text(json.dumps({"epoch": 112.5, "text": "sound gone"}) + "\n")
        self.assertIn("- 12.5 s: sound gone", mw.report("x", mw.analyse(mw.load(folder))))

    def test_it_only_reads_and_only_documented_places(self):
        args = mw.watch_args(60, "stop", "tee", deep=True)
        flags = {a for a in args if a.startswith("--")}
        self.assertEqual({"--addr", "--saddr", "--slow-addr", "--slow-get", "--diff-block", "--trigger", "--settle",
                          "--slow-per-cycle", "--heartbeat", "--duration", "--stop-file", "--tee"}, flags)
        self.assertTrue(all(g.startswith("2C83:") for g in mw.GETS))
        source = (ROOT / "tools/crusherble/tools/plyr_watch.swift").read_text()
        for flag in flags:
            self.assertRegex(source, rf'case "{re.escape(flag)}"')


if __name__ == "__main__":
    unittest.main()
