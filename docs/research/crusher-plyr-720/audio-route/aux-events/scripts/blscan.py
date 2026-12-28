# Thumb-2 BL/BLX scan: prints call sites to given targets, with the nearest preceding MOVS r0,#imm (heuristic arg).
import sys,struct
img=open(sys.argv[1],'rb').read(); base=int(sys.argv[2],16); targets={int(t,16) for t in sys.argv[3:]}
def h(o): return struct.unpack_from('<H',img,o)[0]
for o in range(0,len(img)-4,2):
    a=h(o); b=h(o+2)
    if (a>>11)!=0b11110 or not ((b>>14)==0b11 or ((b>>14)==0b10 and (b>>12)&1)): continue
    blx = ((b>>12)&1)==0
    bw = ((b>>14)==0b10) and ((b>>12)&1)==1
    if bw: blx=False
    elif (b>>14)!=0b11: continue
    elif not blx and ((b>>12)&5)!=5: continue
    S=(a>>10)&1; imm10=a&0x3ff; J1=(b>>13)&1; J2=(b>>11)&1; imm11=b&0x7ff
    I1=1^(J1^S); I2=1^(J2^S)
    off=(S<<24)|(I1<<23)|(I2<<22)|(imm10<<12)|(imm11<<1)
    if S: off-=1<<25
    pc=base+o+4; t=pc+off
    if blx: t&=~3
    if t in targets:
        arg=None; arg1=None; arg2=None; arg3=None
        for k in range(o-2,max(0,o-32),-2):
            w=h(k)
            if arg is None and (w>>8)==0x20: arg=w&0xff   # MOVS r0,#imm8
            if arg1 is None and (w>>8)==0x21: arg1=w&0xff # MOVS r1,#imm8
            if arg2 is None and (w>>8)==0x22: arg2=w&0xff # MOVS r2,#imm8
            if arg3 is None and (w>>8)==0x23: arg3=w&0xff # MOVS r3,#imm8
        print(("b.w " if bw else "call ")+f"{base+o:#010x} -> {t:#010x} r0~{arg} r1~{arg1} r2~{arg2} r3~{arg3}")
