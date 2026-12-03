"""Bootstrap cases using disposable Git worktrees and a fake Copilot CLI."""
from contextlib import redirect_stdout
import datetime
import importlib.util
import io
import json
import os
from argparse import Namespace
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

spec = importlib.util.spec_from_file_location("workspace", Path(__file__).with_name("workspace.py"))
ws = importlib.util.module_from_spec(spec)
spec.loader.exec_module(ws)


class WorkspaceTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name).resolve() / "integration"
        self.root.mkdir()
        self.parent = self.root.with_name("integration-worktrees")
        self.git("init", "-q")
        self.git("config", "user.name", "Fixture")
        self.git("config", "user.email", "fixture@example.invalid")
        (self.root / "file name.txt").write_text("one\n$(touch SHOULD-NOT-EXIST)\n")
        self.git("add", ".")
        self.git("commit", "-qm", "Baseline")
        self.baseline = self.git("rev-parse", "HEAD")
        self.parent.mkdir()
        for name in ws.AGENTS:
            self.git("worktree", "add", "-qb", f"agents/{name}", str(self.parent / name))
        self.state = ws.private_state(self.parent, create=True)
        self.bin = Path(self.temp.name) / "bin"
        self.bin.mkdir()
        fake = self.bin / "copilot"
        fake.write_text(
            "#!/usr/bin/env python3\n"
            "import json, pathlib, sys\n"
            f"flags = {repr('--model --max-ai-credits --prompt --mode --available-tools --deny-tool --usage-output-file --disable-builtin-mcps --no-custom-instructions --no-auto-update --sync-session --disallow-temp-dir --no-bash-env')}\n"
            "a = sys.argv[1:]\n"
            "if a == ['--version']: print('Fake Copilot 1.0'); sys.exit(0)\n"
            "if a == ['--help']: print(flags); sys.exit(0)\n"
            "if a == ['help', 'limits']: print('minimum 30'); sys.exit(0)\n"
            "assert '--allow-all' not in a and '--autopilot' not in a\n"
            "assert a[a.index('--model') + 1] == 'fake-cheap'\n"
            "assert a[a.index('--max-ai-credits') + 1] == '30'\n"
            "assert a[a.index('--prompt') + 1].endswith('$(touch SHOULD-NOT-EXIST)')\n"
            "assert pathlib.Path.cwd().name == 'copilot'\n"
            "p = pathlib.Path(a[a.index('--usage-output-file') + 1])\n"
            "if p.parent.name != 'PLYR-UNKNOWN': p.write_text(json.dumps({'totals': {'aiCredits': 12.5}}))\n"
        )
        fake.chmod(0o755)
        ws.save_json(self.state / "copilot-model.json", {
            "model": "fake-cheap", "verifiedAt": str(datetime.date.today()),
            "pricingURL": "https://example.invalid/pricing", "cliVersion": "Fake Copilot 1.0",
        })
        env = patch.dict(os.environ, {"PATH": f"{self.bin}:{os.environ['PATH']}"})
        env.start()
        self.addCleanup(env.stop)

    def git(self, *argv):
        return subprocess.check_output(["git", *argv], cwd=self.root, text=True).strip()

    def task(self, task_id, input_path="file name.txt"):
        path = self.root / "coordination/tasks" / f"{task_id}.json"
        path.parent.mkdir(parents=True, exist_ok=True)
        ws.save_json(path, {"id": task_id, "owner": "copilot", "schemaVersion": 1, "baseline": self.baseline,
                            "category": "mechanical", "creditCeiling": 30,
                            "inputs": [{"path": input_path, "first": 2, "last": 2}],
                            "permittedChanges": [], "expectedOutputs": []})
        return Namespace(task=task_id, cap=30, approve_exception=False, extended_input=False, check=False, approve=True,
                         remaining="150", period=str(datetime.date.today()), billing_confirmed=True)

    def run_worker(self, args):
        with redirect_stdout(io.StringIO()):
            return ws.copilot(args, self.root, self.parent)

    def test_reported_usage_and_single_use(self):
        args = self.task("PLYR-ONE")
        self.assertEqual(self.run_worker(args), 0)
        self.assertEqual(ws.json_file(self.state / "copilot-ledger.json")[0]["actualCredits"], "12.5")
        self.assertFalse((self.parent / "copilot/SHOULD-NOT-EXIST").exists())
        with self.assertRaisesRegex(ValueError, "already used"):
            self.run_worker(args)

    def test_context_budget_and_explicit_extension(self):
        args = self.task("PLYR-CONTEXT")
        assignment = self.root / "coordination/tasks/PLYR-CONTEXT.json"
        task = ws.json_file(assignment)
        task["objective"] = "a" * (17 * 1024)
        ws.save_json(assignment, task)
        args.check = True
        with self.assertRaisesRegex(ValueError, "prompt budget"):
            self.run_worker(args)
        args.extended_input = True
        with self.assertRaisesRegex(ValueError, "extendedInputReason"):
            self.run_worker(args)
        task["extendedInputReason"] = "Fixture for a reviewed exception."
        ws.save_json(assignment, task)
        self.assertIsNone(self.run_worker(args))
        self.assertFalse((self.state / "copilot-ledger.json").exists())

    def test_unknown_usage_reserved_and_locked(self):
        self.assertEqual(self.run_worker(self.task("PLYR-UNKNOWN")), 0)
        args = self.task("PLYR-TWO")
        args.remaining = "59"
        with self.assertRaisesRegex(ValueError, "insufficient"):
            self.run_worker(args)
        with ws.lock(self.state, "copilot-budget"), self.assertRaisesRegex(ValueError, "in use"):
            self.run_worker(args)
        ws.reconcile(Namespace(task="PLYR-UNKNOWN", actual="11"), self.root, self.parent)
        self.assertEqual(self.run_worker(args), 0)

    def test_no_approval_path_escape_symlink_and_dirty(self):
        args = self.task("PLYR-ONE")
        args.approve = False
        with self.assertRaisesRegex(ValueError, "Set --approve"):
            self.run_worker(args)
        args.cap = 50
        with self.assertRaisesRegex(ValueError, "exceeds"):
            self.run_worker(args)
        args = self.task("PLYR-ESCAPE", "../file name.txt")
        with self.assertRaisesRegex(ValueError, "Unsafe task path"):
            self.run_worker(args)
        tree = self.parent / "copilot"
        (tree / "link").symlink_to(self.root / "file name.txt")
        with self.assertRaisesRegex(ValueError, "Unsafe task path"):
            ws.task_path(tree, "link")
        with self.assertRaisesRegex(ValueError, "must exist and be clean"):
            self.run_worker(self.task("PLYR-DIRTY"))

    def test_worktree_setup_repeatability_and_dirty_tree(self):
        for relative in ws.REQUIRED_ASSETS:
            path = self.root / relative
            path.parent.mkdir(parents=True, exist_ok=True)
            path.touch()
        args = Namespace(create=True, baseline=self.baseline)
        with redirect_stdout(io.StringIO()):
            ws.setup(args, self.root, self.parent)
            ws.setup(args, self.root, self.parent)
            (self.parent / "claude/local.txt").touch()
            with self.assertRaisesRegex(ValueError, "dirty worktree"):
                ws.setup(args, self.root, self.parent)


if __name__ == "__main__":
    unittest.main()
