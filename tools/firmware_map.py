#!/usr/bin/env python3
"""Parse and check FIRMWARE_MAP.md (the map of traced PLYR 720 firmware paths).

FIRMWARE_MAP.md is the frozen import source. This module reads it into elements and links,
so that a checker and the graph generator (firmware_map_graph.py) share one parser.

Checks (each problem is one line of output; exit status 1 if any):
  - a link endpoint that is not the id of an element heading ("### <id> ...");
  - an element id that appears in two headings;
  - a "STREAM n" reference past the last line of STREAM.md;
  - a fact or link line without an evidence tag ([live], [static], [inferred], [open], [hypothesis]);
  - a "Last synced with STREAM.md ... (line n)" value that differs from the STREAM.md line count.

Usage: python3 tools/firmware_map.py [--root DIR]
"""
from __future__ import annotations

import argparse
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

# An id is "<kind>:<rest>", for example fn:0824D6D8, ram:dongle:14230510, race:2C82/000B, ev:grp10.
ID_RE = re.compile(r"\b[A-Za-z][A-Za-z0-9-]*:[^\s`,;():]+(?::[^\s`,;():]+)*")
TAG_RE = re.compile(r"\[(?:live|static|inferred|open|hypothesis)\b")
LINK_RE = re.compile(r"^- (\S+) -> (\S+) : (.*)$")
# "STREAM 12", "STREAM 12-14", "STREAM 179, 180", "STREAM 87, 88, 90"
STREAM_RE = re.compile(r"STREAM ((?:\d+(?:-\d+)?)(?:, \d+(?:-\d+)?)*)")
SYNC_RE = re.compile(r"Last synced with STREAM\.md: .*\(line (\d+)\)")


@dataclass
class Element:
    id: str
    title: str          # heading text after the id
    subsystem: str      # the "## Subsystem: ..." it sits under
    line: int           # 1-based line of the heading
    facts: list[str] = field(default_factory=list)


@dataclass
class Link:
    src: str
    dst: str
    text: str           # what flows, with tags and sources
    line: int


@dataclass
class Map:
    elements: dict[str, Element]
    links: list[Link]
    duplicates: list[tuple[str, int, int]]   # (id, first heading line, later heading line)
    lines: list[str]


def tag_of(text: str) -> str:
    """Strongest evidence named in a line: live > static > inferred > hypothesis > open."""
    for t in ("live", "static", "inferred", "hypothesis", "open"):
        if re.search(r"\[" + t + r"\b", text):
            return t
    return "none"


def parse(path: Path) -> Map:
    return parse_text(path.read_text())


def parse_text(text: str) -> Map:
    lines = text.splitlines()
    elements: dict[str, Element] = {}
    links: list[Link] = []
    dups: list[tuple[str, int, int]] = []
    section = ""
    current: list[Element] = []   # a heading may name two ids, for example "fn:A set / fn:B clear"
    for n, raw in enumerate(lines, 1):
        if raw.startswith("## "):
            section = raw[3:].strip()
            current = []
            continue
        if raw.startswith("### "):
            head = raw[4:].strip()
            # The heading's own ids: the leading id, plus any id that starts a " / " part.
            # Ids inside the title text (for example "... -> ev:grp10") are mentions, not elements.
            headings = []
            for part in head.split(" / "):
                part = part.strip()
                if match := ID_RE.match(part):
                    headings.append((match[0], part[match.end():].strip()))
                elif headings:
                    key, title = headings[-1]
                    headings[-1] = (key, title + " / " + part)
            current = []
            for i, title in headings:
                el = Element(i, title, section.removeprefix("Subsystem: "), n)
                if i in elements:
                    dups.append((i, elements[i].line, n))
                    el = elements[i]          # merge facts into the first block
                else:
                    elements[i] = el
                current.append(el)
            continue
        if section == "Links":
            m = LINK_RE.match(raw)
            if m:
                links.append(Link(m.group(1), m.group(2), m.group(3), n))
            continue
        if current and raw.startswith("- "):
            for el in current:
                el.facts.append(raw[2:])
    return Map(elements, links, dups, lines)


def stream_refs(text: str) -> list[int]:
    out: list[int] = []
    for group in STREAM_RE.findall(text):
        for part in group.split(", "):
            a, _, b = part.partition("-")
            out += [int(a)] + ([int(b)] if b else [])
    return out


def check(root: Path) -> list[str]:
    fmap = parse(root / "FIRMWARE_MAP.md")
    stream_len = len((root / "STREAM.md").read_text().splitlines())
    return validate(fmap, stream_len)


def validate(fmap: Map, stream_len: int) -> list[str]:
    problems: list[str] = []
    for i, first, later in fmap.duplicates:
        problems.append(f"line {later}: id {i} already has a heading at line {first}")
    for ln in fmap.links:
        for end in (ln.src, ln.dst):
            if end not in fmap.elements:
                problems.append(f"line {ln.line}: link end {end} has no element heading")
    # Missing tags on fact and link lines are reported by the line loop below.
    section = ""
    for n, raw in enumerate(fmap.lines, 1):
        if raw.startswith("## "):
            section = raw[3:].strip()
        for ref in stream_refs(raw):
            if not 1 <= ref <= stream_len:
                problems.append(f"line {n}: STREAM {ref} is past the end of STREAM.md ({stream_len} lines)")
        in_facts = section.startswith("Subsystem") or section == "Links"
        if in_facts and raw.startswith("- ") and tag_of(raw) == "none" and "status: retired" not in raw:
            problems.append(f"line {n}: no evidence tag: {raw[:70]}")
        m = SYNC_RE.search(raw)
        if m and int(m.group(1)) != stream_len:
            problems.append(f"line {n}: synced line {m.group(1)} but STREAM.md has {stream_len} lines")
    return problems


def current(root: Path):
    if root.resolve() != Path(__file__).resolve().parents[1]:
        return parse(root / "FIRMWARE_MAP.md"), len((root / "STREAM.md").read_text().splitlines())
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from plyr_memory.store import memory
    with memory() as db:
        graph, stream = db.execute("SELECT graph,stream FROM snapshot").fetchone()
    return parse_text(graph), len(stream.splitlines())


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--root", type=Path, default=Path(__file__).resolve().parent.parent)
    args = ap.parse_args()
    m, length = current(args.root)
    problems = validate(m, length)
    for p in problems:
        print(p)
    if not problems:
        print(f"ok: {len(m.elements)} elements, {len(m.links)} links")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
