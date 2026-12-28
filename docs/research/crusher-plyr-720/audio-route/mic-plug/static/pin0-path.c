/* Functions containing given addresses. */

/* input 082436c2 function entry 08243664 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08243664(int param_1,int param_2)

{
  undefined1 uVar1;
  byte *pbVar2;
  byte bStack_19;
  undefined1 uStack_18;
  undefined1 uStack_17;
  byte bStack_16;
  undefined1 uStack_15;
  undefined1 uStack_14;
  
  if ((param_1 == 0x46) && (param_2 == 1)) {
    uStack_15 = 1;
    uVar1 = *_DAT_08243704;
    uStack_17 = 1;
    bStack_19 = 0;
    uStack_18 = uVar1;
    aux_081be964(uVar1,&bStack_19);
    bStack_16 = bStack_19;
    uStack_14 = 0;
    aux_081be514(&uStack_18);
    aux_081be444(uVar1,_DAT_08243708,0);
    func_0x082ee038(_DAT_08243710,_DAT_0824370c,1,bStack_19);
    aux_0824c388(uVar1,bStack_19);
    pbVar2 = _DAT_08243714;
    *_DAT_08243714 = bStack_19 ^ 1;
    aux_082318d4(1,0x40);
    aux_0823181c(1,4,1,0x40,0,0,0,500);
    func_0x0823e550(0x23,10,pbVar2,1,0);
  }
  return;
}


/* input 0824c388 function entry 0824c388 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0824c388(int param_1,int param_2,undefined4 param_3)

{
  uint uVar1;
  
  uVar1 = (param_1 + 6) * 2;
  if (param_2 != 0) {
    uVar1 = uVar1 + 1;
  }
  uVar1 = (int)*_DAT_0824c3b8 | 1 << (uVar1 & 0xff);
  *_DAT_0824c3b8 = (short)uVar1;
  func_0x082ee038(_DAT_0824c3c0,_DAT_0824c3bc,3,param_1,param_2,uVar1 & 0xffff,param_3);
  return;
}

