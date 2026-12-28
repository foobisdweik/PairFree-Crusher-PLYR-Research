import contextlib
import io
import json
import math
from pathlib import Path
import struct
import tempfile
import unittest

from measure import ADDRESSES, LEVEL, TABLE, analyze, decode_cycle


def cycle_rows(number, start, status=0):
    return [
        dict(kind="sample", cycle=number, key="ram:" + key,
             value="64640000" if key == LEVEL else "17171717" if key in TABLE else "00000000",
             status=status, request_ns=start, monotonic_ns=start + 100_000_000)
        for key in ADDRESSES
    ]


class MeasurementTests(unittest.TestCase):
    def test_gain_prediction_requires_complete_successful_cycle(self):
        self.assertEqual(decode_cycle(cycle_rows(1, 1))["predicted_gain_code"], 0x17)
        self.assertIsNone(decode_cycle(cycle_rows(1, 1)[1:]))
        self.assertIsNone(decode_cycle(cycle_rows(1, 1, status=1)))

    def test_aligns_three_stages_and_recovers_haptic_drop(self):
        rate, tone = 1024, 64
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            (root / "metadata.json").write_text(json.dumps(
                dict(rate_hz=rate, tone_hz=tone, settle_s=1, boost=0)))
            blocks, stages, firmware, audio = [], [], [], []
            for stage, (sensor, reference) in enumerate([(0.2, 0.2), (0.1, 0.4), (0.2, 0.2)]):
                start = stage * 4_000_000_000
                stages.append(dict(index=stage + 1, label=str(stage), start_ns=start,
                                   end_ns=start + 4_000_000_000))
                for second in range(4):
                    stamp = start + second * 1_000_000_000
                    blocks.append(dict(monotonic_ns=stamp, frame=len(audio) * rate,
                                       frames=rate, status="", adc_offset_s=-0.1))
                    samples = [math.sin(2 * math.pi * tone * k / rate) for k in range(rate)]
                    audio.append(b"".join(struct.pack("<ff", sensor * x, reference * x) for x in samples))
                    firmware.extend(cycle_rows(stage * 4 + second, stamp))
            for name, rows in [("audio", blocks), ("stages", stages), ("firmware", firmware)]:
                (root / f"{name}.jsonl").write_text("".join(json.dumps(r) + "\n" for r in rows))
            (root / "input.f32le").write_bytes(b"".join(audio))
            with contextlib.redirect_stdout(io.StringIO()):
                self.assertFalse(analyze(root))
            summary = json.loads((root / "summary.json").read_text())
            self.assertEqual([len(row["firmware"]) for row in summary], [3, 3, 3])
            self.assertAlmostEqual(summary[1]["sensor_db_vs_first"], -6.0206, places=4)
            self.assertAlmostEqual(summary[1]["reference_db_vs_first"], 6.0206, places=4)
            self.assertAlmostEqual(summary[2]["sensor_db_vs_first"], 0, places=4)
            blocks[5]["status"] = "input overflow"
            (root / "audio.jsonl").write_text("".join(json.dumps(r) + "\n" for r in blocks))
            with contextlib.redirect_stdout(io.StringIO()):
                self.assertTrue(analyze(root))
            bad = json.loads((root / "summary.json").read_text())[1]
            self.assertIn("missing or discontinuous ADC samples", bad["problems"])
            self.assertIsNone(bad["sensor_db_vs_first"])


if __name__ == "__main__":
    unittest.main()
