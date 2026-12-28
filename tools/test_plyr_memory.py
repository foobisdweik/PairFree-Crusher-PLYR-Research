"""Offline integration tests. No test invokes a Bluetooth API."""

import json
import os
from pathlib import Path
import sqlite3
import shutil
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
from plyr_memory import api, store
import firmware_map


class MemoryTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.home = Path(tmp.name)
        self.env = dict(os.environ, PLYR_MEMORY_HOME=tmp.name)
        for ctx in [
            patch.multiple(
                store,
                HOME=self.home,
                DB=self.home / "memory.sqlite3",
                RESEARCH=self.home / "research",
            ),
            patch.object(api, "HOME", self.home),
            patch.dict(os.environ, PLYR_MEMORY_HOME=tmp.name),
        ]:
            ctx.start()
            self.addCleanup(ctx.stop)
        with store.memory() as db:
            self.assertEqual(db.execute("pragma user_version").fetchone()[0], 3)

    def cli(self, *args, data=""):
        return subprocess.run(
            [sys.executable, "-I", str(TOOLS / "memory.py"), *args],
            env=self.env,
            input=data,
            capture_output=True,
            text=True,
            check=True,
        ).stdout

    def test_view_follows_committed_links_and_recovers_after_render_error(self):
        import firmware_map_graph as viewer
        import io

        # Exercise the production publish path in a throwaway checkout and memory home.
        root = self.home / "checkout"
        page = root / viewer.OUT_REL / "firmware-map.html"
        result = subprocess.CompletedProcess([], 0, stdout="<svg></svg>")
        report = dict(kind="report", source="fixture", text=(
            "Relationship: fn:0824D6D8 -> fn:0824D700 | Fixture link | Evidence: test.txt:8"
        ))
        with patch.object(store, "ROOT", root), patch.dict(os.environ), patch.object(
            viewer.subprocess, "run", return_value=result
        ) as dot, patch.object(store, "collect"):
            del os.environ["PLYR_MEMORY_HOME"]
            with store.memory(full=True):
                pass
            original = page.read_bytes()
            with patch.object(sys, "stderr", new_callable=io.StringIO) as errors:
                dot.side_effect = OSError("offline")
                with store.memory() as db:
                    store.record(db, report)
                self.assertIn("Graph saved", errors.getvalue())
            self.assertEqual(original, page.read_bytes())
            dot.side_effect = None
            with store.memory(full=True) as db:
                graph = db.execute("SELECT graph FROM snapshot").fetchone()[0]
            self.assertTrue(viewer.is_current(root, graph))
            self.assertIn("Fixture link [hypothesis]", page.read_text())
            self.assertNotIn("vote set / vote clear", page.read_text())
            with store.memory(full=True) as db:
                store.record(db, report)
            self.assertEqual(dot.call_count, 3)
            with store.memory() as db:
                store.record(db, dict(report, text=report["text"].replace("Fixture link", "Second link")))
            self.assertIn("Second link [hypothesis]", page.read_text())

    def test_import_projection_and_conflicts(self):
        with store.memory() as db:
            detail = api.call(db, "node", "race:2C82/000B")
            self.assertIn("range", [r["field"] for r in detail["fields"]])
        original = firmware_map.parse(TOOLS.parent / "FIRMWARE_MAP.md")
        with store.memory() as db:
            self.assertEqual(
                set(original.elements),
                {r[0] for r in db.execute("select id from nodes")},
            )
            self.assertEqual(len(original.links), api.call(db, "status")["links"])
            self.assertEqual(
                api.call(db, "node", "ram:Slave:1422CD7C")["address"][0]["target"],
                "Slave",
            )
            self.assertTrue(api.call(db, "search", "0x04247C34"))
            new = dict(
                kind="node",
                subject="unit:test",
                text="Fixture",
                subsystem="Tests",
                source="offline",
            )
            store.record(db, new)
            item = dict(
                kind="hypothesis",
                subject="unit:test",
                text="fixture only",
                field="mode",
                value="1",
                scope="fixture v1 chip A",
                source="sample",
            )
            self.assertEqual(store.record(db, item), store.record(db, item))
            store.record(db, dict(item, value="2"))
            store.record(db, dict(item, value="3", scope="fixture v1 chip B"))
            store.record(db, dict(item, dst="dev:11", text="possible edge"))
            self.assertEqual(
                api.call(db, "node", "unit:test")["conflicts"][0]["variants"], 2
            )
            store.record(db, dict(item, subject="fn:0824D6D8"))
            graph, stream = db.execute("select graph,stream from snapshot").fetchone()
            parsed = firmware_map.parse_text(graph)
            self.assertEqual(
                firmware_map.validate(parsed, len(stream.splitlines())), []
            )
            self.assertIn("fixture only", parsed.elements["fn:0824D6D8"].facts[0])
            self.assertNotIn("fixture only", str(parsed.elements["fn:0824D700"].facts))
            self.assertEqual(len(parsed.links), len(original.links) + 1)
        with self.assertRaises(sqlite3.IntegrityError), store.memory() as db:
            store.record(db, dict(item, dst="bad:endpoint"))
        with store.memory() as db:
            self.assertEqual(api.call(db, "status")["links"], len(original.links) + 1)

    def test_kill_concurrency_and_backup_recovery(self):
        item = dict(kind="open", source="test fixture", text="recover-me")
        script = f"""import os,sys
sys.path.insert(0,{str(TOOLS)!r})
from plyr_memory import store
with store.memory() as db:
    store.record(db,{item!r})
    os._exit(37)"""
        self.assertEqual(
            subprocess.run(
                [sys.executable, "-I", "-c", script], env=self.env
            ).returncode,
            37,
        )
        p = [
            subprocess.Popen(
                [
                    sys.executable,
                    "-I",
                    str(TOOLS / "memory.py"),
                    "record",
                    json.dumps(item),
                ],
                stdout=subprocess.PIPE,
                env=self.env,
            )
            for _ in range(3)
        ]
        ids = {json.loads(proc.communicate()[0])["id"] for proc in p}
        self.assertEqual(len(ids), 1)
        with store.memory() as db:
            store.record(
                db,
                dict(
                    kind="resolution",
                    resolves=ids.pop(),
                    source="fixture",
                    text="closed",
                ),
            )
        store.DB.write_bytes(b"broken database" * 80)
        with store.memory() as db:
            self.assertEqual(len(api.call(db, "search", "recover-me")), 1)
            self.assertFalse(
                db.execute(
                    "SELECT 1 FROM outstanding WHERE text='recover-me'"
                ).fetchone()
            )
        self.assertTrue(list(self.home.glob("damaged-*")))

    def test_raw_history_and_partial_frames(self):
        run = Path(self.cli("begin", "plyr_watch", "--get", "2CD9").strip())
        path = run / "capture.wire"
        line = b'{"direction":"tx","time":123,"hex":"055a"}\n'
        path.write_bytes(line + line[:5])
        with store.memory() as db:
            self.assertEqual(len(api.call(db, "frames")), 1)
        with path.open("ab") as f:
            f.write(line[5:])
        sample = store.RESEARCH / "test.jsonl"
        sample.parent.mkdir()
        sample.write_bytes(b'{"kind":"baseline","value":"a"}\n')
        with store.memory(True) as db:
            self.assertEqual(len(api.call(db, "frames")), 2)
            digest = api.call(db, "sources", "test.jsonl")[0]["digest"]
        sample.write_bytes(b'{"kind":"baseline","value":"b"}\n')
        with store.memory(True) as db:
            self.assertEqual(len(api.call(db, "sources", "test.jsonl")), 2)
            self.assertIn(b'"a"', store.blob(digest))
            self.assertEqual(api.runs(db, 1)[0]["completion"], "active or interrupted")

    @unittest.skipUnless(shutil.which("swiftc"), "Swift required")
    def test_swift_wire_logger(self):
        src = self.home / "main.swift"
        src.write_text("""import Foundation
Wire.record("tx",Data([5,90,16,0,1,13,0,2,5,90,8,0,128,22,0,0,132,118,36,4]))
Wire.record("ack",nil)
Wire.record("rx",Data([5,91,3,0,1,13,0]))
Wire.record("rx",nil,CocoaError(.fileReadUnknown))
""")
        exe = self.home / "fixture"
        subprocess.run(
            ["swiftc", src, TOOLS / "crusherble/Wire.swift", "-o", exe], check=True
        )
        subprocess.run([exe], env=self.env, check=True)
        data = json.loads(self.cli("frames"))
        self.assertEqual(len(data), 4)
        self.assertEqual(data[-1]["hex"], "055a1000010d0002055a08008016000084762404")
        self.assertTrue(data[0]["error"])

    def test_legacy_capture(self):
        example = (
            TOOLS.parent
            / "docs/research/crusher-plyr-720/bluetooth-query/line-input-ram-response.json"
        )
        with store.memory() as db:
            store.archive(db, example)
            store.archive(db, example)
            frames = api.call(db, "frames", example.name, 100)
            requests = [r for r in frames if r["direction"] == "tx"]
            self.assertEqual(len(requests), 1)
            self.assertEqual(requests[0]["hex"], "055a08008016000084762404")
            self.assertTrue(any(r["direction"] == "rx" for r in frames))

    def test_progress_without_stop(self):
        self.cli(
            "hook",
            data=json.dumps(
                dict(
                    hook_event_name="UserPromptSubmit",
                    prompt="Boost 0x04247C34 private-text",
                )
            ),
        )
        self.cli(
            "hook",
            data=json.dumps(
                dict(
                    hook_event_name="PostToolUse",
                    tool_name="Bash",
                    tool_input=dict(command="echo private-text"),
                )
            ),
        )
        reply = self.cli(
            "hook", "userPromptSubmitted", data=json.dumps(dict(prompt="boost"))
        )
        self.assertIn("0x04247C34", json.loads(reply)["additionalContext"])
        self.assertFalse(json.loads(self.cli("search", "private-text")))

    def test_stop_projects_only_explicit_sourced_relationships(self):
        line = (
            "Relationship: race:2C82/000B -> ram:Slave:1422CD7C | "
            "Fixture route | Evidence: captures/fixture.json:42"
        )
        valid = "- " + line
        ignored = [
            line.replace("Fixture route", "quoted edge"),
            line.replace("Fixture route", "fenced edge"),
            line.replace("Fixture route", "indented edge"),
            line.replace("Fixture route", "commented edge"),
            line.replace("Fixture route", "fake tag [live]"),
            line.replace("Fixture route", "fake STREAM 222222"),
            line.replace("Fixture route", "Last synced with STREAM.md: bad (line 1)"),
            line.replace("ram:Slave:1422CD7C", "ram:Slave:unknown"),
            line.split(" | Evidence:")[0],
        ]
        report = "\n".join(
            [
                valid,
                "> " + ignored[0],
                "```text",
                ignored[1],
                "```",
                "    " + ignored[2],
                "<!--",
                ignored[3],
                "-->",
                *ignored[4:],
                "Prose: " + line,
            ]
        )
        event = dict(hook_event_name="Stop", last_assistant_message=report)
        with store.memory() as db:
            before = api.call(db, "status")["links"]
        for session_id in ("one", "one", "two"):
            self.cli("hook", data=json.dumps(dict(event, session_id=session_id)))
        with store.memory() as db:
            self.assertEqual(api.call(db, "status")["links"], before + 1)
            links = db.execute(
                "SELECT * FROM links WHERE source='captures/fixture.json:42'"
            ).fetchall()
            self.assertEqual(len(links), 1)
            self.assertEqual(links[0]["kind"], "hypothesis")
            self.assertEqual(links[0]["subject"], "race:2C82/000B")
            self.assertEqual(links[0]["dst"], "ram:Slave:1422CD7C")
            graph, stream = db.execute("select graph,stream from snapshot").fetchone()
            parsed = firmware_map.parse_text(graph)
            self.assertEqual(
                firmware_map.validate(parsed, len(stream.splitlines())), []
            )
            self.assertEqual(
                [
                    firmware_map.tag_of(edge.text)
                    for edge in parsed.links
                    if "Fixture route" in edge.text
                ],
                ["hypothesis"],
            )
            self.assertIn("captures/fixture.json:42", stream)
            self.assertEqual(
                db.execute(
                    "SELECT count(*) FROM records WHERE kind='agent' AND text=?",
                    (report,),
                ).fetchone()[0],
                2,
            )

    def test_report_evidence_survives_journal_replay(self):
        declaration = (
            "Relationship: ram:Slave:1422CD7C -> race:2C82/000B | "
            "{} | Evidence: capture.txt:{}"
        )
        item = dict(
            kind="report",
            text="\n".join(
                declaration.format(claim, line)
                for claim, line in (
                    ("Fixture enabled", 1),
                    ("Fixture enabled", 5),
                    ("Fixture disabled", 1),
                )
            ),
            source="offline fixture summary",
        )
        script = f"""import os,sys
sys.path.insert(0,{str(TOOLS)!r})
from plyr_memory import store
with store.memory() as db:
    store.record(db,{item!r})
    os._exit(37)"""
        with store.memory() as db:
            before = api.call(db, "status")["links"]
            store.record(db, dict(item, kind="progress"))
            self.assertEqual(api.call(db, "status")["links"], before)
        self.assertEqual(
            subprocess.run(
                [sys.executable, "-I", "-c", script], env=self.env
            ).returncode,
            37,
        )
        with store.memory() as db:
            self.assertEqual(api.call(db, "status")["links"], before + 3)
            graph, stream = db.execute("select graph,stream from snapshot").fetchone()
            self.assertEqual(len(firmware_map.parse_text(graph).links), before + 3)
            self.assertEqual(
                firmware_map.validate(
                    firmware_map.parse_text(graph), len(stream.splitlines())
                ),
                [],
            )

    def test_cli_and_mcp_reports_share_projection(self):
        item = dict(
            kind="report",
            text=(
                "Relationship: race:2C82/000B -> ram:Slave:1422CD7C | "
                "Shared API fixture | Evidence: docs/capture.txt:9"
            ),
            source="fixture",
        )
        cli_reply = json.loads(self.cli("record", data=json.dumps(item)))
        request = dict(
            id=1,
            method="tools/call",
            params=dict(
                name="firmware_memory", arguments=dict(action="record", item=item)
            ),
        )
        result = json.loads(self.cli("mcp", data=json.dumps(request)))["result"]
        self.assertEqual(cli_reply, json.loads(result["content"][0]["text"]))
        with store.memory() as db:
            self.assertEqual(
                db.execute(
                    "SELECT kind FROM links WHERE text='Shared API fixture'"
                ).fetchall()[0][0],
                "hypothesis",
            )

    def test_session_and_mcp(self):
        message = "Crusher hypothesis: check the fixture123 value"
        self.cli(
            "hook",
            data=json.dumps(
                dict(hook_event_name="SubagentStop", last_assistant_message=message)
            ),
        )
        reply = self.cli(
            "hook",
            data=json.dumps(
                dict(hook_event_name="UserPromptSubmit", prompt="fixture123")
            ),
        )
        self.assertIn(
            "fixture123", json.loads(reply)["hookSpecificOutput"]["additionalContext"]
        )
        requests = [
            dict(id=1, method="initialize"),
            dict(method="notifications/initialized"),
            dict(id=2, method="tools/list"),
            dict(
                id=3,
                method="tools/call",
                params=dict(
                    name="firmware_memory",
                    arguments=dict(action="search", q="fixture123"),
                ),
            ),
        ]
        lines = self.cli("mcp", data="\n".join(map(json.dumps, requests))).splitlines()
        self.assertEqual(len(lines), 3)
        self.assertIn("fixture123", lines[-1])


if __name__ == "__main__":
    unittest.main()
