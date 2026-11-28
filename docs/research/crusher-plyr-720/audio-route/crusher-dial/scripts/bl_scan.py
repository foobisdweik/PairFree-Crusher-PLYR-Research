import struct,sys
f,base=sys.argv[1],int(sys.argv[2],16); tg=[int(x,16) for x in sys.argv[3:]]
d=open(f,"rb").read()
for tgt in tg:
    out=[]
    for off in range(0,len(d)-4,2):
        h1,h2=struct.unpack_from("<HH",d,off)
        if (h1&0xF800)==0xF000 and (h2&0xD000) in (0xD000,0x9000,0xC000):
            S=(h1>>10)&1; J1=(h2>>13)&1; J2=(h2>>11)&1
            imm=(S<<24)|((1-(J1^S))<<23)|((1-(J2^S))<<22)|((h1&0x3FF)<<12)|((h2&0x7FF)<<1)
            if S: imm-=1<<25
            t=base+off+4+imm
            if (h2&0xD000)==0xC000: t&=~3
            if t==tgt: out.append(hex(base+off)+{0xD000:"/bl",0x9000:"/b.w",0xC000:"/blx"}[h2&0xD000])
    lits=[];i=0
    while (i:=d.find(struct.pack("<I",tgt|1),i))>=0: lits.append(hex(base+i)); i+=1
    print(hex(tgt),"calls",out,"lits",lits)
