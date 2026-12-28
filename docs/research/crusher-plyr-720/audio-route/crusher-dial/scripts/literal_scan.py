import struct,sys,re
F='/Users/iphoobis/Developer/PairFree-Crusher-PLYR-Research/docs/research/crusher-plyr-720/bluetooth-query/current-firmware/'
def load(n,base):
    return open(F+n,'rb').read(),base
M=load('SG200X_Master_Headset_DFU_v1.0.0.35.decoded.bin',0x0806B000)
S=load('SG200X_Slave_Headset_DFU_v1.0.0.35.decoded.bin',0x08015000)
def pools(img,vals,span=0x10):
    d,b=img;out={}
    for o in range(0,len(d)-3,4):
        w=struct.unpack_from('<I',d,o)[0]
        for name,v in vals.items():
            if v-span<=w<=v+span: out.setdefault(name,[]).append((b+o,w))
    return out
def ldrs(img,pool):
    d,b=img;po=pool-b;r=[]
    # 16-bit LDR literal: 0100 1ttt iiiiiiii ; addr = Align(PC,4)+imm*4, PC=insn+4
    for o in range(max(0,po-1024),po,2):
        h=struct.unpack_from('<H',d,o)[0]
        if h>>11==0b01001 and ((o+4)&~3)+(h&0xff)*4==po: r.append(b+o)
    for o in range(max(0,po-4100),po,2):
        h1,h2=struct.unpack_from('<HH',d,o)
        if (h1&0xff7f)==0xf85f:
            imm=h2&0xfff; a=((o+4)&~3)+(imm if h1&0x80 else -imm)
            if a==po: r.append(b+o)
    return r
def strings(img,pat):
    d,b=img;return [(b+m.start(),m.group().decode()) for m in re.finditer(rb'[\x20-\x7e]*'+pat+rb'[\x20-\x7e]*',d)]
mv={'level':0x0420F4B0,'gate':0x0420F4A0,'onflag':0x04247C14,'gaintbl':0x04247C3C,'mode':0x04247C50,'preset':0x04247C34,'desc11':0x0420F4B4}
sv={'dial_raw':0x14235EE4,'lvlword':0x142028BC,'posword':0x142028C0}
for tag,img,vals in (('M',M,mv),('S',S,sv)):
    for s in strings(img,rb'[Cc][Rr][Uu][Ss][Hh][Ee][Rr]'):
        vals['str:'+s[1][:40]]=s[0]
    p=pools(img,vals,0x10)
    for name in vals:
        for pa,w in p.get(name,[]):
            if name.startswith('str:') and w!=vals[name]: continue
            print(tag,name,hex(vals[name]),'pool',hex(pa),'w',hex(w),'ldr',[hex(x) for x in ldrs(img,pa)])
