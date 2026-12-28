"""Local, serialized maintenance. SQLite handles transaction rollback and concurrent readers."""

import contextlib
import fcntl
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import sqlite3
import sys
import tempfile
import time
import uuid
import zlib

from . import graph

ROOT = Path(__file__).resolve().parents[2]
HOME = Path(
    os.environ.get(
        "PLYR_MEMORY_HOME", Path.home() / "Library/Application Support/PLYRMemory"
    )
)
DB = HOME / "memory.sqlite3"
LOG = Path.home() / "Library/Logs"
RESEARCH = ROOT / "docs/research/crusher-plyr-720"


def atomic(path, data):
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
        f.write(data)
        f.flush()
        os.fsync(f.fileno())
    os.replace(f.name, path)


def validate(db):
    if (
        db.execute("PRAGMA quick_check").fetchone()[0] != "ok"
        or db.execute("PRAGMA foreign_key_check").fetchone()
    ):
        raise sqlite3.DatabaseError("memory integrity check failed")
    if db.execute("PRAGMA user_version").fetchone()[0] > 3:
        raise RuntimeError("newer memory version, update the tools")


def backup(db):
    temp = HOME / "backup.tmp"
    temp.unlink(missing_ok=True)
    with contextlib.closing(sqlite3.connect(temp)) as copy:
        db.backup(copy)
        copy.execute("PRAGMA journal_mode=DELETE")
        validate(copy)
    os.replace(temp, HOME / ("backup-%d.sqlite3" % time.time_ns()))
    for old in sorted(HOME.glob("backup-*.sqlite3"))[:-3]:
        old.unlink()


def connect():
    backups = sorted(HOME.glob("backup-*.sqlite3"), reverse=True)
    if DB.exists():
        db = sqlite3.connect(DB, timeout=20)
        try:
            validate(db)
            if db.execute("PRAGMA user_version").fetchone()[0] or not backups:
                return db
        except sqlite3.DatabaseError as e:
            if getattr(e, "sqlite_errorcode", None) not in (11, 26) and not any(
                m in str(e)
                for m in (
                    "integrity check",
                    "file is not a database",
                    "disk image is malformed",
                )
            ):
                raise
        db.close()
        folder = HOME / ("damaged-" + uuid.uuid4().hex)
        folder.mkdir()
        for suffix in ("", "-wal", "-shm", "-journal"):
            path = Path(str(DB) + suffix)
            if path.exists():
                path.rename(folder / path.name)
        print("Archived damaged database at", folder, file=sys.stderr)
    for path in backups:
        try:
            with contextlib.closing(sqlite3.connect(path)) as copy:
                validate(copy)
                shutil.copyfile(path, HOME / "restore.tmp")
                os.replace(HOME / "restore.tmp", DB)
                return sqlite3.connect(DB)
        except sqlite3.DatabaseError:
            continue
    if backups:
        raise RuntimeError("no healthy backup, originals preserved")
    return sqlite3.connect(DB)


def migrate(db):
    version = db.execute("PRAGMA user_version").fetchone()[0]
    if version == 0:
        db.executescript(
            "BEGIN IMMEDIATE;\n" + Path(__file__).with_name("schema.sql").read_text()
        )
        graph.seed(db, ROOT)
        for name in ("STREAM.md", "FIRMWARE_MAP.md"):
            archive(db, ROOT / name)
        db.commit()
    if version < 2:
        backup(db)
        with db:
            db.executescript(
                "BEGIN IMMEDIATE;\n" + Path(__file__).with_name("v2.sql").read_text()
            )
        backup(db)
    if version < 3:
        if version == 2:
            backup(db)
        with db:
            db.executescript(
                "BEGIN IMMEDIATE;\n" + Path(__file__).with_name("v3.sql").read_text()
            )
            for r in db.execute(
                "SELECT * FROM records WHERE kind NOT IN ('artifact','guard','result','error','tool') OR field IS NOT NULL"
            ):
                graph.index_details(db, r)
        backup(db)


def record(db, item):
    rid = record_event(db, item)
    if item["kind"] in ("agent", "report"):
        for link in graph.report_relationships(item["text"]):
            if all(
                db.execute("SELECT 1 FROM nodes WHERE id=?", (link[key],)).fetchone()
                for key in ("subject", "dst")
            ):
                # Session provenance stays on the report. The same cited claim
                # deduplicates even when another session reports it again.
                record_event(db, link)
    return rid


def record_event(db, item):
    # Validate and stage before journaling. Replay covers a kill between rename and commit.
    event = dict(item, created=time.time())
    rid = graph.add(db, event)
    if item.get("resolves"):
        event["_target"] = db.execute(
            "SELECT fingerprint FROM records WHERE id=?", (item["resolves"],)
        ).fetchone()[0]
    if (
        db.execute("SELECT created FROM records WHERE id=?", (rid,)).fetchone()[0]
        == event["created"]
    ):
        path = HOME / "journal" / ("%020d-%s.json" % (time.time_ns(), uuid.uuid4().hex))
        atomic(path, json.dumps(event, ensure_ascii=False).encode())
        db.execute("INSERT INTO journal_applied VALUES(?)", (path.name,))
    return rid


def replay(db):
    applied = {r[0] for r in db.execute("SELECT name FROM journal_applied")}
    for p in sorted((HOME / "journal").glob("*.json")):
        if p.name not in applied:
            event = json.loads(p.read_bytes())
            if "_target" in event:
                event["resolves"] = db.execute(
                    "SELECT id FROM records WHERE fingerprint=?",
                    (event.pop("_target"),),
                ).fetchone()[0]
            graph.add(db, event)
            db.execute("INSERT INTO journal_applied VALUES(?)", (p.name,))


def blob(digest):
    if not re.fullmatch("[a-f0-9]{64}", digest):
        raise ValueError("expected SHA-256")
    path = HOME / "objects" / digest
    data = zlib.decompress(path.read_bytes())
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError("damaged object " + digest)
    return data


def index_json(db, ref, data):
    # Older query_ram and query_state files have an ordered array of events.
    # Preserve array indexes even when an event is not a transport event.
    try:
        value = json.loads(data)
    except (ValueError, UnicodeError, RecursionError):
        return
    directions = {"request": "tx", "notification": "rx", "write_ack": "ack"}
    if isinstance(value, dict) and isinstance(value.get("events"), list):
        for i, event in enumerate(value["events"]):
            if not isinstance(event, dict) or event.get("kind") not in directions:
                continue
            payload = event.get("hex")
            if payload is not None and (
                not isinstance(payload, str)
                or not re.fullmatch(r"(?:[a-fA-F0-9]{2})*", payload)
            ):
                continue
            error = event.get("error")
            if isinstance(event.get("time"), (int, float)):
                db.execute(
                    "INSERT OR IGNORE INTO frames VALUES(?,?,?,?,?,?)",
                    (
                        ref + "#events",
                        i,
                        event["time"],
                        directions[event["kind"]],
                        payload,
                        str(error) if error and error != "none" else None,
                    ),
                )
    kind = "error" if isinstance(value, dict) and value.get("error") else "document"
    for start in range(0, len(data), 4096):
        graph.insert(
            db,
            kind,
            data[start : start + 4096].decode(errors="replace"),
            ref + f"@{start}",
        )


def backfill_json(db):
    if db.execute("SELECT 1 FROM metadata WHERE key='indexed_json'").fetchone():
        return
    for name, digest in db.execute(
        "SELECT path,digest FROM sources WHERE path LIKE '%.json'"
    ):
        index_json(db, name + "#" + digest, blob(digest))
    db.execute("INSERT INTO metadata VALUES('indexed_json','yes')")


def archive(db, path):
    name = str(path.relative_to(ROOT)) if path.is_relative_to(ROOT) else str(path)
    st = path.stat()
    old = db.execute(
        "SELECT inode,offset,modified FROM cursors WHERE path=?", (name,)
    ).fetchone()
    stamp = (st.st_ino, st.st_size, st.st_mtime_ns)
    if (
        old
        and tuple(old) == stamp
        and db.execute("SELECT 1 FROM sources WHERE path=?", (name,)).fetchone()
    ):
        return
    data = path.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    obj = HOME / "objects" / digest
    if not obj.exists():
        atomic(obj, zlib.compress(data, 2))
    new = db.execute(
        "INSERT OR IGNORE INTO sources VALUES(?,?,?,?)",
        (name, digest, len(data), st.st_mtime_ns),
    ).rowcount
    if new:
        ref = name + "#" + digest
        graph.insert(db, "artifact", f"{len(data)} bytes", ref)
        if path.suffix.lower() == ".json":
            index_json(db, ref, data)
        if path.suffix == ".md" and path.parent != ROOT:
            for i, para in enumerate(data.decode(errors="replace").split("\n\n")):
                if para.strip():
                    graph.insert(db, "document", para, ref + f":paragraph{i+1}")
        if path.suffix in (".jsonl", ".err", ".log") or path.name in (
            "out",
            "err",
            "request",
            "status",
        ):
            for i, l in enumerate(data.splitlines(), 1):
                if l.strip():
                    kind = (
                        "error"
                        if path.name == "err"
                        or path.suffix == ".err"
                        or b"timeout" in l
                        or b'"kind":"error"' in l
                        else "result"
                    )
                    graph.insert(
                        db, kind, l[:4096].decode(errors="replace"), ref + f":{i}"
                    )
    db.execute("INSERT OR REPLACE INTO cursors VALUES(?,?,?,?)", (name, *stamp))


def tail(db, path):
    # Only consume complete JSONL lines. Original byte offsets are stable evidence pointers.
    st = path.stat()
    name = str(path)
    old = db.execute(
        "SELECT inode,offset FROM cursors WHERE path=?", (name,)
    ).fetchone()
    start = old[1] if old and old[0] == st.st_ino and old[1] <= st.st_size else 0
    if start == st.st_size:
        return
    with path.open("rb") as f:
        f.seek(start)
        while f.tell() < st.st_size:
            pos = f.tell()
            line = f.readline()
            if not line.endswith(b"\n"):
                f.seek(pos)
                break
            if path.suffix == ".wire":
                try:
                    e = json.loads(line)
                    db.execute(
                        "INSERT OR IGNORE INTO frames VALUES(?,?,?,?,?,?)",
                        (
                            name,
                            pos,
                            e["time"],
                            e["direction"],
                            e.get("hex"),
                            e.get("error"),
                        ),
                    )
                    if not e.get("error"):
                        continue
                except (ValueError, TypeError, KeyError):
                    pass
                kind = "error"
            else:
                kind = (
                    "guard"
                    if path.name == "crusher-aux-guard.log"
                    else ("error" if path.name == "err" else "result")
                )
            graph.insert(db, kind, line.decode(errors="replace"), name + "@" + str(pos))
        db.execute(
            "INSERT OR REPLACE INTO cursors VALUES(?,?,?,?)",
            (name, st.st_ino, f.tell(), st.st_mtime_ns),
        )


def collect(db, full=False):
    for p in (HOME / "runs").glob("*/*"):
        if p.is_file() and not p.is_symlink():
            if p.suffix == ".wire":
                tail(db, p)
            elif p.name in ("out", "err", "request", "status", "dump.bin", "finished"):
                if (
                    p.name not in ("out", "err")
                    or (p.parent / "finished").exists()
                    or (p.parent / "status").exists()
                ):
                    archive(db, p)
                else:
                    tail(db, p)
    if full:
        roots = [RESEARCH, ROOT / "live"]
        if "PLYR_MEMORY_HOME" not in os.environ:
            roots += [LOG / "plyr-crusher-persistence", *LOG.glob("crusher-e021-*")]
            guard = LOG / "crusher-aux-guard.log"
            if guard.is_file():
                tail(db, guard)
        for root in roots:
            for base, dirs, files in os.walk(root):
                dirs[:] = [
                    d for d in dirs if not d.endswith(".rep") and d != "map-view"
                ]
                for name in files:
                    p = Path(base) / name
                    if (
                        p.is_file()
                        and not p.is_symlink()
                        and p.suffix.lower()
                        in (
                            ".json",
                            ".jsonl",
                            ".md",
                            ".txt",
                            ".bin",
                            ".pklg",
                            ".log",
                            ".err",
                            ".tsv",
                            ".asm",
                            ".lst",
                            ".c",
                            ".dat",
                            ".elf",
                            ".wav",
                        )
                    ):
                        try:
                            archive(db, p)
                        except FileNotFoundError:
                            continue  # a transient file was moved during discovery


@contextlib.contextmanager
def memory(full=False):
    old_mask = os.umask(0o077)
    try:
        with _memory(full) as db:
            yield db
    finally:
        os.umask(old_mask)


@contextlib.contextmanager
def _memory(full):
    HOME.mkdir(parents=True, exist_ok=True)
    for d in ("runs", "objects", "journal"):
        (HOME / d).mkdir(exist_ok=True)
    with (HOME / "lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        with contextlib.closing(connect()) as db:
            db.row_factory = sqlite3.Row
            db.execute("PRAGMA foreign_keys=ON")
            db.execute("PRAGMA journal_mode=DELETE")
            db.execute("PRAGMA synchronous=FULL")
            migrate(db)
            # A test or alternate memory home must never publish to this checkout.
            publish = "PLYR_MEMORY_HOME" not in os.environ
            query = "SELECT graph,stream FROM snapshot WHERE id=1"
            if publish:
                import firmware_map_graph
                previous = db.execute("SELECT graph FROM snapshot WHERE id=1").fetchone()[0]
            with db:
                replay(db)
                backfill_json(db)
                collect(db, full)
            with db:
                yield db
            if publish:
                current, stream = db.execute(query).fetchone()
                if current != previous or (full and not firmware_map_graph.is_current(ROOT, current)):
                    refresh_view(ROOT, current, stream)
            backups = sorted(HOME.glob("backup-*.sqlite3"))
            if (
                not backups
                or time.time() - backups[-1].stat().st_mtime > 86400
                or (
                    full
                    and not db.execute(
                        "SELECT 1 FROM metadata WHERE key='imported'"
                    ).fetchone()
                )
            ):
                backup(db)
                if full:
                    with db:
                        db.execute(
                            "INSERT OR IGNORE INTO metadata VALUES('imported','yes')"
                        )


def refresh_view(root, current, stream):
    """Best effort after commit, while the local writer lock still orders exports."""
    import subprocess
    import firmware_map as fm
    import firmware_map_graph

    try:
        firmware_map_graph.render(root, fm.parse_text(current), len(stream.splitlines()), fm)
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        print(f"Graph saved. HTML export failed: {error}. Retry with "
              "python3 -I tools/firmware_map_graph.py", file=sys.stderr)
