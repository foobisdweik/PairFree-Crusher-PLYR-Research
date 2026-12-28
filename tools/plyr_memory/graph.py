"""Lossless legacy import and a transactional projection for both map readers."""

import hashlib
import json
import re
import time

import firmware_map as fm

KINDS = (
    "node",
    "live",
    "static",
    "inferred",
    "hypothesis",
    "open",
    "decision",
    "lesson",
    "progress",
    "report",
    "result",
    "error",
    "resolution",
    "agent",
    "tool",
)
TAGS = ("live", "static", "inferred", "hypothesis", "open")
ID = re.compile(r"[A-Za-z][A-Za-z0-9-]*:[^\s`,;():]+(?::[^\s`,;():]+)*")
FIELDS = re.compile(r"^- (type|range|default|seen|meaning):\s*([^\[]+)", re.I)
REPORT_LINK = re.compile(
    r"(?:[-*+] )?Relationship: (\S+) -> (\S+) \| ([^|]+) \| Evidence: ([^|]+)"
)
FENCE = re.compile(r"^ {0,3}(`{3,}|~{3,})(.*)$")
HTML_BLOCK = re.compile(r"^ {0,3}(?:<!--|<(pre|code|script|style)(?:\s[^>]*)?>)", re.I)


def projection_field(value):
    return (
        len(value.splitlines()) == 1
        and value == value.strip()
        and "\x00" not in value
        and "\n" not in value
        and "\r" not in value
        and not fm.TAG_RE.search(value)
        and not fm.STREAM_RE.search(value)
        and not fm.SYNC_RE.search(value)
    )


def report_relationships(text):
    """Read explicit, top-level report declarations outside literal blocks."""
    fence = ""
    html_end = ""
    for raw in text.split("\n"):
        line = raw.removesuffix("\r")
        if html_end:
            if html_end in line.lower():
                html_end = ""
            continue
        mark = FENCE.fullmatch(line)
        if fence:
            if mark and mark[1].startswith(fence) and not mark[2].strip():
                fence = ""
            continue
        if mark and (mark[1][0] == "~" or "`" not in mark[2]):
            fence = mark[1]
            continue
        html = HTML_BLOCK.search(line)
        if html:
            end = f"</{html[1].lower()}>" if html[1] else "-->"
            if end not in line[html.end() :].lower():
                html_end = end
            continue
        match = REPORT_LINK.fullmatch(line)
        if match:
            subject, dst, claim, source = (field.strip() for field in match.groups())
            if all(projection_field(field) for field in (subject, dst, claim, source)):
                yield dict(
                    kind="hypothesis",
                    subject=subject,
                    dst=dst,
                    text=claim,
                    source=source,
                )


def index_details(db, r):
    if r["kind"] == "fact":
        # Index each explicitly labelled legacy field, keeping the complete,
        # qualified source assertion in records.
        parts = re.split(
            r"(?:^|[.;]\s+)(type|range|default|seen|meaning):\s*", r["text"], flags=re.I
        )
        for field, value in zip(parts[1::2], parts[2::2]):
            value = fm.TAG_RE.split(value, 1)[0].strip()
            if value:
                db.execute(
                    "INSERT OR IGNORE INTO attributes VALUES(?,?,?,?,?)",
                    (r["subject"], r["id"], field.lower(), value, "legacy"),
                )
    elif r["field"] and r["subject"]:
        db.execute(
            "INSERT OR IGNORE INTO attributes VALUES(?,?,?,?,?)",
            (r["subject"], r["id"], r["field"], r["value"], r["scope"]),
        )
    for token in set(ID.findall(r["text"])):
        db.execute(
            "INSERT OR IGNORE INTO mentions SELECT id,? FROM nodes WHERE id=?",
            (r["id"], token.rstrip(".")),
        )


def insert(
    db,
    kind,
    text,
    source,
    subject=None,
    dst=None,
    field=None,
    value=None,
    scope=None,
    session=None,
    resolves=None,
    tags=None,
    created=None,
):
    tags = tags or kind
    args = (
        kind,
        subject,
        dst,
        field,
        value,
        scope,
        text,
        tags,
        source,
        session,
        resolves,
    )
    key = hashlib.sha256(json.dumps(args).encode()).hexdigest()
    cur = db.execute(
        """INSERT INTO records(fingerprint,kind,subject,dst,field,value,scope,
        text,tags,source,session,resolves,created) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?)
        ON CONFLICT(fingerprint) DO NOTHING""",
        (key, *args, created or time.time()),
    )
    return (
        cur.lastrowid
        if cur.rowcount
        else db.execute(
            "SELECT id FROM records WHERE fingerprint=?", (key,)
        ).fetchone()[0]
    )


def seed(db, root):
    issues = fm.check(root)
    if issues:
        raise ValueError(issues[:10])
    graph = (root / "FIRMWARE_MAP.md").read_text()
    stream = (root / "STREAM.md").read_text()
    db.execute("INSERT INTO snapshot VALUES(1,?,?)", (graph, stream))
    for i, line in enumerate(stream.splitlines(), 1):
        if line.strip():
            insert(db, "history", line, f"STREAM.md:{i}")
    ids = []
    section = ""
    links = []
    for i, line in enumerate(graph.splitlines(), 1):
        src = f"FIRMWARE_MAP.md:{i}"
        if line.startswith("## "):
            ids = []
            section = line[3:]
        elif line.startswith("### ") and section.startswith("Subsystem: "):
            ids = []
            for part in line[4:].split(" / "):
                m = ID.match(part)
                if not m:
                    raise ValueError(line)
                node = m[0]
                ids.append(node)
                title = part[m.end() :].strip()
                db.execute(
                    "INSERT INTO nodes VALUES(?,?,?,?,?,?)",
                    (node, title, section[11:], line, i, src),
                )
                insert(db, "node", title + " " + section[11:], src, node)
        elif section == "Open questions" and line.startswith("- "):
            insert(db, "open", line[2:], src)
        elif section == "Links" and line.startswith("- "):
            links.append((*fm.LINK_RE.fullmatch(line).groups(), src))
        elif ids and line.startswith("- "):
            field = FIELDS.match(line)
            for node in ids:
                insert(
                    db,
                    "fact",
                    line[2:],
                    src,
                    node,
                    tags=tags(line),
                    field=field[1].lower() if field else None,
                    value=field[2].strip() if field else None,
                    scope="legacy",
                )
    for a, b, body, src in links:
        insert(db, "link", body, src, a, b, tags=tags(body))
    for path in root / "FIRMWARE_MAP.md", root / "STREAM.md":
        db.execute(
            "INSERT INTO metadata VALUES(?,?)",
            (path.name, hashlib.sha256(path.read_bytes()).hexdigest()),
        )


def tags(line):
    return " ".join(
        re.findall(r"\[(?:live|static|inferred|hypothesis|open)\b[^\]]*\]", line)
    )


def add(db, item):
    allowed = set(
        "kind text source subject dst field value scope session subsystem resolves created".split()
    )
    if set(item) - allowed:
        raise ValueError("unknown record attributes")
    kind = item["kind"]
    if kind not in KINDS:
        raise ValueError("unsupported evidence kind")
    for key, v in item.items():
        if key not in ("created", "resolves") and (
            not isinstance(v, str) or not v.strip() or "\x00" in v
        ):
            raise ValueError("invalid " + key)
    if not item.get("source") or not item.get("text"):
        raise ValueError("text and source required")
    subject = item.get("subject")
    if item.get("dst") and (not subject or kind not in TAGS):
        raise ValueError("links require two nodes and evidence kind")
    if "field" in item or "value" in item:
        if not all(item.get(k) for k in ("field", "value", "scope", "subject")):
            raise ValueError(
                "structured values require subject, field, value and scope"
            )
    if kind == "resolution" or "resolves" in item:
        if (
            kind != "resolution"
            or not db.execute(
                "SELECT 1 FROM records WHERE kind='open' AND id=?",
                (item.get("resolves"),),
            ).fetchone()
        ):
            raise ValueError("resolution requires an open record ID")
    original = item
    item = item.copy()
    old = None
    if kind == "node":
        subsystem = item.pop("subsystem")
        if (
            not ID.fullmatch(subject or "")
            or subject.endswith(":")
            or " / " in item["text"]
            or len(subsystem.splitlines()) != 1
        ):
            raise ValueError("invalid heading")
        node = (subject, item["text"], subsystem)
        old = db.execute(
            "SELECT id,title,subsystem FROM nodes WHERE id=?", (subject,)
        ).fetchone()
        if old and tuple(old) != node:
            raise ValueError("stable ID already exists, append evidence instead")
        if not old:
            db.execute(
                "INSERT INTO nodes VALUES(?,?,?,?,NULL,?)",
                (*node, "### " + subject + " " + item["text"], item["source"]),
            )
    project = (kind == "node" and not old) or (subject and kind in TAGS)
    if project:
        for v in original.values():
            if isinstance(v, str) and not projection_field(v):
                raise ValueError(
                    "use single-line plain text and source paths, no embedded tags or STREAM references"
                )
    before = db.total_changes
    rid = insert(db, **item)
    if db.total_changes != before:
        index_details(
            db, db.execute("SELECT * FROM records WHERE id=?", (rid,)).fetchone()
        )
    if project and db.total_changes != before:
        project_record(db, original, rid)
        graph, stream = db.execute("SELECT graph,stream FROM snapshot").fetchone()
        parsed = fm.parse_text(graph)
        issues = fm.validate(parsed, len(stream.splitlines()))
        if issues or set(parsed.elements) != {
            r[0] for r in db.execute("SELECT id FROM nodes")
        }:
            raise ValueError(issues or "snapshot ID mismatch")
    return rid


def project_record(db, item, rid):
    graph, stream = db.execute("SELECT graph,stream FROM snapshot").fetchone()
    lines = graph.splitlines()
    kind = item["kind"]
    node = item["subject"]
    body = item["text"]
    if "scope" in item and "field" not in item:
        body = item["scope"] + " — " + body
    if "field" in item:
        body = f"{item['field']} = {item['value']} ({item['scope']}) — " + body
    stream = (
        stream.rstrip("\n")
        + "\n"
        + f"- #{rid} {node} {kind} {body} ({item['source']})\n"
    )
    n = len(stream.splitlines())
    sync = next(i for i, l in enumerate(lines) if fm.SYNC_RE.search(l))
    lines[sync] = f"Last synced with STREAM.md: SQLite (line {n})."
    evidence = f"{body} [{kind}] (STREAM {n})"
    if kind == "node":
        title = "## Subsystem: " + item["subsystem"]
        at = lines.index("## Links")
        if title in lines:
            at = next(
                i
                for i in range(lines.index(title) + 1, len(lines))
                if lines[i].startswith("## ")
            )
        else:
            lines.insert(at, title)
            at += 1
        lines.insert(at, "### " + node + " " + body)
    elif "dst" in item:
        lines.insert(
            lines.index("## Links") + 1, f"- {node} -> {item['dst']} : {evidence}"
        )
    else:
        heading = db.execute(
            "SELECT heading FROM nodes WHERE id=?", (node,)
        ).fetchone()[0]
        at = lines.index(heading)
        # Split a compound heading before attaching a fact to just one endpoint.
        if " / " in heading:
            end = next(
                i for i in range(at + 1, len(lines)) if lines[i].startswith("##")
            )
            block = []
            for part in heading[4:].split(" / "):
                new = "### " + part
                db.execute(
                    "UPDATE nodes SET heading=? WHERE id=?", (new, ID.match(part)[0])
                )
                block.extend([new, *lines[at + 1 : end]])
                if part.split()[0] == node:
                    target = new
            lines[at:end] = block
            at = lines.index(target)
        lines.insert(at + 1, "- " + evidence)
    db.execute(
        "UPDATE snapshot SET graph=?,stream=?", ("\n".join(lines) + "\n", stream)
    )
