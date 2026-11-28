# dis.py <image> <base> <start> <end>: Thumb-2 listing at runtime addresses; resolves pc-relative literal words
import sys,re,struct,subprocess,os
img,base,s,e=sys.argv[1],*[int(x,16) for x in sys.argv[2:5]]
d=open(img,"rb").read(); S=os.path.dirname(os.path.abspath(__file__)); L="/opt/homebrew/opt/llvm/bin"
open(S+"/win.bin","wb").write(d[s-base:e-base])
subprocess.run([L+"/llvm-objcopy","-I","binary","-O","elf32-littlearm","--rename-section=.data=.text,alloc,code,load,readonly","--strip-all",S+"/win.bin",S+"/win.o"],check=True)
out=subprocess.run([L+"/llvm-objdump","-d","--triple=thumbv7em","--no-show-raw-insn",S+"/win.o"],capture_output=True,text=True).stdout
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
