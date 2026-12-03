# dis.py <image> <base> <start> <end>: Thumb-2 listing at runtime addresses; resolves pc-relative literal words
from pathlib import Path
import re, struct, subprocess, sys, tempfile

img,base,s,e=sys.argv[1],*[int(x,16) for x in sys.argv[2:5]]
d=Path(img).read_bytes()
llvm=Path("/opt/homebrew/opt/llvm/bin")
with tempfile.TemporaryDirectory(prefix="plyr-thumb-") as directory:
    window=Path(directory)/"win.bin"
    obj=Path(directory)/"win.o"
    window.write_bytes(d[s-base:e-base])
    subprocess.run([llvm/"llvm-objcopy","-I","binary","-O","elf32-littlearm",
                    "--rename-section=.data=.text,alloc,code,load,readonly","--strip-all",window,obj],check=True)
    out=subprocess.check_output([llvm/"llvm-objdump","-d","--triple=thumbv7em","--no-show-raw-insn",obj],text=True)
go=False
for ln in out.splitlines():
    if "<.text>:" in ln: go=True; continue
    if not go or not ln.strip(): continue
    m=re.match(r"\s*([0-9a-f]+):\s*(.*)",ln)
    if not m: continue
    a=int(m.group(1),16)+s; t=m.group(2).strip()
    t=re.sub(r"\s*<\.text[^>]*>","",t)
    def fix(mm): return hex((int(mm.group(1),16)+s)&0xffffffff)
    t=re.sub(r"(?<=\s)0x([0-9a-f]+)(?=\s*(@|$))",fix,t)
    lit=re.search(r"@ (0x[0-9a-f]+)$",t)
    if lit and t.startswith("ldr"):
        la=int(lit.group(1),16)
        if base<=la<base+len(d)-4: t+=" = "+hex(struct.unpack_from("<I",d,la-base)[0])
    t=re.sub(r"\s*@ imm = #-?0x[0-9a-f]+","",t)
    print(f"{a:08x}: {t}")
