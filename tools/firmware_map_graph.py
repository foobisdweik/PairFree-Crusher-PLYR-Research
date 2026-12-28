#!/usr/bin/env python3
"""Render the SQLite snapshot as a Graphviz graph and a self-contained HTML viewer.

Writes to docs/research/crusher-plyr-720/map-view/:
  firmware-map.dot   the graph (one cluster per subsystem, one edge per link)
  firmware-map.svg   rendered with /opt/local/bin/dot -Tsvg
  firmware-map.html  the SVG inlined, with a side panel for the clicked element

Usage: python3 -I tools/firmware_map_graph.py [--root DIR]
FIRMWARE_MAP.md is only read, never changed. Standard library only.
"""
from __future__ import annotations

import argparse
import html
import hashlib
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

DOT_BIN = "/opt/local/bin/dot"
OUT_REL = Path("docs/research/crusher-plyr-720/map-view")

SHAPES = {"fn": "box", "ram": "cylinder", "flash": "cylinder", "nv": "cylinder",
          "race": "cds", "ev": "hexagon", "tbl": "folder",
          "dev": "component", "usb": "component", "hid": "component", "pin": "octagon"}
EDGE_STYLE = {  # tag -> (color, style, penwidth)
    "live": ("#1a7f37", "solid", 2),
    "static": ("#0969da", "solid", 1),
    "inferred": ("#9a6700", "dashed", 1),
}
EDGE_OTHER = ("#6e7781", "dotted", 1)
UNMAPPED = "unmapped"


def q(s: str) -> str:
    """Quote a string for DOT."""
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", " ") + '"'


def short(s: str, n: int = 40) -> str:
    return s if len(s) <= n else s[: n - 1].rstrip() + "\u2026"


def kind_of(i: str) -> str:
    return i.split(":", 1)[0]


def build(m, fm):
    # Safe ids: letters, digits, underscore. A numeric suffix keeps them unique.
    safe: dict[str, str] = {}
    used: set[str] = set()

    def sid(i: str) -> str:
        if i not in safe:
            base = "n_" + re.sub(r"[^A-Za-z0-9]", "_", i)
            s, k = base, 2
            while s in used:
                s, k = f"{base}_{k}", k + 1
            used.add(s)
            safe[i] = s
        return safe[i]

    clusters: dict[str, list[str]] = {}
    for el in m.elements.values():
        clusters.setdefault(el.subsystem or "(none)", []).append(el.id)
    unmapped: list[str] = []
    for l in m.links:
        for e in (l.src, l.dst):
            if e not in m.elements and e not in unmapped:
                unmapped.append(e)

    out = ['digraph firmware_map {',
           '  rankdir=LR;',
           '  graph [fontname="Helvetica", compound=true];',
           '  node [fontname="Helvetica", fontsize=10];',
           '  edge [fontname="Helvetica", arrowsize=0.7];']

    def node(i: str, title: str, extra: str = "") -> str:
        label = i + "\\n" + short(title) if title else i
        lab = label.replace("\\n", "\x00")
        lab = lab.replace("\\", "\\\\").replace('"', '\\"').replace("\x00", "\\n")
        return (f'    {sid(i)} [id={q(sid(i))}, label="{lab}", '
                f'shape={SHAPES.get(kind_of(i), "ellipse")}{extra}];')

    for n, (name, ids) in enumerate(clusters.items()):
        out.append(f'  subgraph cluster_{n} {{')
        out.append(f'    label={q(name)}; fontname="Helvetica"; style=rounded;')
        out += [node(i, m.elements[i].title) for i in ids]
        out.append('  }')
    if unmapped:
        out.append('  subgraph cluster_unmapped {')
        out.append(f'    label={q(UNMAPPED)}; fontname="Helvetica"; style="rounded,dashed"; color="#cf222e";')
        out += [node(i, "", ', color="#cf222e", style=dashed') for i in unmapped]
        out.append('  }')
    for l in m.links:
        color, style, pw = EDGE_STYLE.get(fm.tag_of(l.text), EDGE_OTHER)
        out.append(f'  {sid(l.src)} -> {sid(l.dst)} [color="{color}", style={style}, '
                   f'penwidth={pw}, tooltip={q(l.text)}];')
    out.append('}')
    return "\n".join(out) + "\n", safe, unmapped


PAGE = r"""<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>PLYR firmware map</title>
<style>
:root{--bg:#fff;--fg:#1f2328;--muted:#656d76;--panel:#f6f8fa;--line:#d0d7de;--node:#1f2328;--sel:#bf3989;--hl:#fff8c5}
@media (prefers-color-scheme:dark){:root{--bg:#0d1117;--fg:#e6edf3;--muted:#8b949e;--panel:#161b22;--line:#30363d;--node:#c9d1d9;--sel:#ff7eb6;--hl:#3b2e00}}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--fg);font:14px/1.4 Helvetica,Arial,sans-serif;display:flex;height:100vh}
#left{flex:1;min-width:0;display:flex;flex-direction:column}
#bar{padding:6px 10px;border-bottom:1px solid var(--line);display:flex;gap:10px;align-items:center}
#view{flex:1;overflow:auto}
#side{width:380px;overflow:auto;border-left:1px solid var(--line);background:var(--panel);padding:10px 14px}
h1{font-size:16px;margin:0}h2{font-size:15px;margin:0 0 4px;word-break:break-all}h3{font-size:13px;margin:12px 0 4px}
ul{margin:0;padding-left:18px}li{margin-bottom:4px;word-break:break-word}
.muted{color:var(--muted)}
a.n{color:inherit;text-decoration:underline;cursor:pointer}
svg text{fill:var(--node)!important}
svg g.node polygon,svg g.node ellipse,svg g.node path,svg g.node polyline{stroke:var(--node)}
svg g.cluster polygon,svg g.cluster path{stroke:var(--muted)}
svg g.cluster text{fill:var(--muted)!important}
svg g.node{cursor:pointer}
svg g.node.sel polygon,svg g.node.sel ellipse,svg g.node.sel path{stroke:var(--sel);stroke-width:3}
svg #bg,svg g#graph0>polygon{fill:transparent;stroke:none}
svg g.cluster.unm polygon,svg g.cluster.unm path{stroke:#cf222e}
svg g.node.unm polygon,svg g.node.unm ellipse,svg g.node.unm path{stroke:#cf222e}
#legend{margin-top:16px;border-top:1px solid var(--line);padding-top:8px}
#legend td{padding:1px 6px 1px 0;vertical-align:middle;font-size:12px}
.sw{display:inline-block;width:34px;border-top-width:2px;vertical-align:middle}
</style></head><body>
<div id="left">
<div id="bar"><h1>PLYR firmware map</h1>
<label>Zoom <input id="zoom" type="range" min="25" max="400" value="100" step="5"> <span id="zv">100%</span></label>
<span class="muted">Click a node.</span></div>
<div id="view">__SVG__</div></div>
<div id="side"><div id="detail"><p class="muted">No element selected.</p></div>
<div id="legend"><h3>Edge colors</h3><table>
<tr><td><span class="sw" style="border-top:3px solid #1a7f37"></span></td><td>[live] seen on the headset</td></tr>
<tr><td><span class="sw" style="border-top:2px solid #0969da"></span></td><td>[static] read from the firmware</td></tr>
<tr><td><span class="sw" style="border-top:2px dashed #9a6700"></span></td><td>[inferred]</td></tr>
<tr><td><span class="sw" style="border-top:2px dotted #6e7781"></span></td><td>[hypothesis], [open], or no tag</td></tr></table>
<h3>Node shapes</h3><table>
<tr><td>box</td><td>fn</td></tr><tr><td>cylinder</td><td>ram, flash, nv</td></tr>
<tr><td>cds</td><td>race</td></tr><tr><td>hexagon</td><td>ev</td></tr>
<tr><td>folder</td><td>tbl</td></tr><tr><td>component</td><td>dev, usb, hid</td></tr>
<tr><td>octagon</td><td>pin</td></tr><tr><td>ellipse</td><td>any other kind</td></tr>
<tr><td>red dashed</td><td>id with no element heading (cluster "unmapped")</td></tr></table></div></div>
<script id="data" type="application/json">__JSON__</script>
<script>
(function(){
var D=JSON.parse(document.getElementById('data').textContent);
var svg=document.querySelector('#view svg'),detail=document.getElementById('detail');
var vb=svg.viewBox.baseVal,baseW=vb.width*96/72,baseH=vb.height*96/72;
function zoom(p){svg.setAttribute('width',baseW*p/100);svg.setAttribute('height',baseH*p/100);document.getElementById('zv').textContent=p+'%';}
document.getElementById('zoom').addEventListener('input',function(e){zoom(+e.target.value);});zoom(100);
function el(t,txt,cls){var e=document.createElement(t);if(txt!==undefined)e.textContent=txt;if(cls)e.className=cls;return e;}
function ref(id){var a=el('a',id,'n');a.addEventListener('click',function(){show(id,true);});return a;}
function linkList(title,list,other){
 detail.appendChild(el('h3',title+' ('+list.length+')'));
 var ul=el('ul');
 list.forEach(function(l){var li=el('li');li.appendChild(ref(l[other]));li.appendChild(el('span',' : '+l.text+' (map line '+l.line+')'));ul.appendChild(li);});
 detail.appendChild(ul);}
function show(id,scroll){
 var e=D.elements[id];
 document.querySelectorAll('g.node.sel').forEach(function(g){g.classList.remove('sel');});
 var sid=D.safe[id],g=sid&&document.getElementById(sid);
 if(g){g.classList.add('sel');if(scroll)g.scrollIntoView({block:'center',inline:'center'});}
 detail.textContent='';
 detail.appendChild(el('h2',id));
 if(!e){detail.appendChild(el('p','This id has no element heading in the map. It appears only in links.','muted'));}
 else{
  detail.appendChild(el('div',e.title));
  detail.appendChild(el('div','Subsystem: '+e.subsystem+'. Map line: '+e.line+'.','muted'));
  detail.appendChild(el('h3','Facts ('+e.facts.length+')'));
  var ul=el('ul');e.facts.forEach(function(f){ul.appendChild(el('li',f));});detail.appendChild(ul);}
 linkList('Incoming links',D.links.filter(function(l){return l.dst===id;}),'src');
 linkList('Outgoing links',D.links.filter(function(l){return l.src===id;}),'dst');
}
var back={};Object.keys(D.safe).forEach(function(k){back[D.safe[k]]=k;});
D.unmapped.forEach(function(i){var g=document.getElementById(D.safe[i]);if(g)g.classList.add('unm');});
document.querySelectorAll('g.cluster').forEach(function(c){var t=c.querySelector('title');if(t&&t.textContent==='cluster_unmapped')c.classList.add('unm');});
svg.addEventListener('click',function(ev){var g=ev.target.closest('g.node');if(g&&back[g.id])show(back[g.id],false);});
})();
</script></body></html>
"""


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=str(Path(__file__).resolve().parent.parent))
    root = Path(ap.parse_args().root)
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import firmware_map as fm
    m, length = fm.current(root)
    unmapped = render(root, m, length, fm)
    print(f"elements={len(m.elements)} links={len(m.links)} unmapped={len(unmapped)}")
    for i in unmapped:
        print("unmapped:", i)
    return 0


def stamp(graph):
    digest = hashlib.sha256(graph.rstrip("\n").encode()).hexdigest()
    return f"<!-- PLYR snapshot {digest} -->"


def is_current(root, graph):
    try:
        with (root / OUT_REL / "firmware-map.html").open("rb") as f:
            return stamp(graph).encode() in f.read(160)
    except OSError:
        return False


def render(root, m, length, fm):
    """Render the committed graph without reopening the memory service."""
    issues = fm.validate(m, length)
    if issues:
        raise ValueError(issues)

    dot, safe, unmapped = build(m, fm)
    out = root / OUT_REL
    out.mkdir(parents=True, exist_ok=True)
    r = subprocess.run([DOT_BIN, "-Tsvg"], input=dot, timeout=15,
                       capture_output=True, text=True, check=True)
    svg = r.stdout

    svg_inline = re.sub(r"^.*?(?=<svg)", "", svg, count=1, flags=re.S)
    data = {
        "elements": {i: {"title": e.title, "subsystem": e.subsystem, "line": e.line, "facts": e.facts}
                     for i, e in m.elements.items()},
        "links": [{"src": l.src, "dst": l.dst, "text": l.text, "line": l.line, "tag": fm.tag_of(l.text)}
                  for l in m.links],
        "safe": safe,
        "unmapped": unmapped,
    }
    js = json.dumps(data, ensure_ascii=False).replace("<", "\\u003c").replace(">", "\\u003e").replace("&", "\\u0026")
    page = PAGE.replace("__SVG__", svg_inline).replace("__JSON__", js)
    page = page.replace("<!DOCTYPE html>", "<!DOCTYPE html>\n" + stamp("\n".join(m.lines)), 1)
    # Keep the previous self-contained viewer available until rendering succeeds.
    with tempfile.TemporaryDirectory(dir=out) as staging:
        for ext, content in (("dot", dot), ("svg", svg), ("html", page)):
            path = Path(staging) / ("firmware-map." + ext)
            path.write_text(content)
            path.replace(out / path.name)
    return unmapped


if __name__ == "__main__":
    sys.exit(main())
