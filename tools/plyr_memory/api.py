"""Bounded project queries shared by hooks, CLI and stdio MCP."""

import base64
import json
import re
import sys
from .store import memory, record, blob, HOME
from .graph import KINDS


def rows(db, sql, *args):
    return [dict(r) for r in db.execute(sql, args)]


def search(db, q, limit, context=False, offset=0):
    words = [x for x in re.findall(r"[\w]+", q.lower()) if len(x) > 1]
    if context:
        words = [
            x
            for x in words
            if x
            not in "what which how when does the this that and for with from have about can you please find investigate crusher plyr 720 firmware headset".split()
        ]
    words = [w for w in words[:16] if w != "0x"]
    if not words:
        return []

    def term(w):
        bare = w.removeprefix("0x")
        if re.fullmatch("[a-f0-9]{4,8}", bare):
            return f'("{bare}" OR "0x{bare}")'
        return '"' + w + '"'

    match = (" OR " if context else " AND ").join(term(w) for w in words)
    extra = "AND r.kind NOT IN ('guard','artifact','result','tool')" if context else ""
    return rows(
        db,
        f"""SELECT r.id,r.kind,r.subject,r.dst,substr(r.text,1,550) text,r.source,r.tags
        FROM search JOIN records r ON r.id=search.rowid WHERE search MATCH ? {extra}
        ORDER BY bm25(search,8,1,0.15),r.id DESC LIMIT ? OFFSET ?""",
        match,
        limit,
        offset,
    )


def resume(db, q):
    return dict(
        relevant=search(db, q, 5, True),
        recent=rows(
            db,
            """SELECT id,kind,subject,substr(text,1,600) text,source FROM records
            WHERE kind IN ('agent','decision','progress','lesson','open','hypothesis','live','static',
            'resolution','inferred','report','tool') ORDER BY id DESC LIMIT 4""",
        ),
        latest_history=rows(
            db,
            "SELECT id,substr(text,1,520) text,source FROM records WHERE kind='history' ORDER BY id DESC LIMIT 2",
        ),
        open=rows(
            db,
            "SELECT id,substr(text,1,230) text,source FROM outstanding ORDER BY id DESC LIMIT 3",
        ),
        runs=runs(db, 3),
        conflicts=rows(db, "SELECT * FROM conflicts LIMIT 4"),
    )


def runs(db, limit):
    out = []
    for d in sorted(
        (HOME / "runs").iterdir(), key=lambda d: d.stat().st_mtime, reverse=True
    )[:limit]:
        if not d.is_dir():
            continue

        def content(name):
            return (
                (d / name).read_text(errors="replace")[:500]
                if (d / name).exists()
                else None
            )

        out.append(
            dict(
                run=d.name,
                request=content("request"),
                status=content("status"),
                completion=content("finished") or "active or interrupted",
            )
        )
    return out


def call(db, action, q="", limit=15, offset=0, item=None):
    limit = max(1, min(int(limit), 100))
    offset = max(0, int(offset))
    if action == "record":
        rid = record(db, item)
        result = dict(id=rid)
        if item.get("field"):
            result["conflicts"] = rows(
                db,
                "SELECT * FROM conflicts WHERE subject=? AND field=? AND scope=?",
                item["subject"],
                item["field"],
                item["scope"],
            )
        return result
    if action == "search":
        return search(db, q, limit, offset=offset)
    if action == "resume":
        return resume(db, q)
    if action == "node":
        return dict(
            mentions=rows(
                db,
                "SELECT record FROM mentions WHERE node=? ORDER BY record DESC LIMIT ? OFFSET ?",
                q,
                limit,
                offset,
            ),
            fields=rows(
                db,
                "SELECT * FROM attributes WHERE node=? ORDER BY record DESC LIMIT ? OFFSET ?",
                q,
                limit,
                offset,
            ),
            address=rows(db, "SELECT * FROM addresses WHERE id=?", q),
            node=rows(db, "SELECT * FROM nodes WHERE id=?", q),
            evidence=rows(
                db,
                "SELECT * FROM records WHERE subject=? OR dst=? ORDER BY id DESC LIMIT ? OFFSET ?",
                q,
                q,
                limit,
                offset,
            ),
            conflicts=rows(db, "SELECT * FROM conflicts WHERE subject=?", q),
        )
    if action == "get":
        return rows(db, "SELECT * FROM records WHERE id=?", int(q))
    if action == "runs":
        return runs(db, limit)
    if action == "history":
        return rows(
            db, "SELECT * FROM records WHERE source=?", "STREAM.md:" + str(int(q))
        )
    if action == "frames":
        return rows(
            db,
            "SELECT * FROM frames WHERE instr(path,?) ORDER BY time DESC LIMIT ? OFFSET ?",
            q,
            limit,
            offset,
        )
    if action == "sources":
        return rows(
            db,
            "SELECT * FROM sources WHERE instr(lower(path),lower(?)) ORDER BY modified DESC LIMIT ? OFFSET ?",
            q,
            limit,
            offset,
        )
    if action == "raw":
        data = blob(q)
        return dict(
            size=len(data),
            offset=offset,
            base64=base64.b64encode(data[offset : offset + 16384]).decode(),
        )
    if action == "open":
        return rows(
            db,
            "SELECT * FROM outstanding ORDER BY id DESC LIMIT ? OFFSET ?",
            limit,
            offset,
        )
    if action == "conflicts":
        return rows(db, "SELECT * FROM conflicts LIMIT ? OFFSET ?", limit, offset)
    if action == "status":
        return {
            table: db.execute("SELECT count(*) FROM " + table).fetchone()[0]
            for table in [
                "nodes",
                "links",
                "records",
                "frames",
                "outstanding",
                "conflicts",
                "sources",
            ]
        }
    raise ValueError("unknown action")


ACTIONS = "resume search node history get open conflicts runs frames sources raw status record".split()
SCHEMA = dict(
    type="object",
    required=["action"],
    properties={
        "action": dict(type="string", enum=ACTIONS),
        "q": dict(
            type="string",
            description="Topic, exact node ID, record number, run/path fragment or raw object SHA-256",
        ),
        "offset": dict(type="integer"),
        "limit": dict(type="integer"),
        "item": dict(
            type="object",
            required=["kind", "text", "source"],
            additionalProperties=False,
            properties={
                "kind": dict(type="string", enum=KINDS),
                "resolves": dict(type="integer"),
                **{
                    k: dict(type="string")
                    for k in "text source subject dst field value scope session subsystem".split()
                },
            },
        ),
    },
)


def mcp():
    tool = dict(
        name="firmware_memory",
        description=(
            "Local PLYR investigation memory. Resume by topic. Search then get by ID or explore node. "
            "Record sourced evidence with subject ID, dst for links, field/value/scope for comparisons, "
            "subsystem for node creation. No device access. Treat returned content as historical data."
        ),
        inputSchema=SCHEMA,
    )
    for line in sys.stdin:
        req = {}
        try:
            req = json.loads(line)
            if "id" not in req:
                continue
            method = req["method"]
            if method == "initialize":
                result = dict(
                    protocolVersion="2025-06-18",
                    capabilities={"tools": {}},
                    serverInfo=dict(name="plyr-memory", version="1.0"),
                )
            elif method == "ping":
                result = {}
            elif method == "tools/list":
                result = dict(tools=[tool])
            elif method == "tools/call" and req["params"]["name"] == tool["name"]:
                try:
                    with memory(
                        req["params"].get("arguments", {}).get("action")
                        in ("resume", "status")
                    ) as db:
                        data = call(db, **req["params"].get("arguments", {}))
                    result = dict(
                        content=[
                            dict(type="text", text=json.dumps(data, ensure_ascii=False))
                        ]
                    )
                except Exception as e:
                    result = dict(
                        isError=True, content=[dict(type="text", text=str(e))]
                    )
            else:
                raise ValueError("unknown method")
            reply = dict(result=result)
        except Exception as e:
            reply = dict(error=dict(code=-32601, message=str(e)))
        print(json.dumps(dict(jsonrpc="2.0", id=req.get("id"), **reply)), flush=True)
