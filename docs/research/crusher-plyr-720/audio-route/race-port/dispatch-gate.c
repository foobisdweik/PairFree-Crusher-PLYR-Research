/* Functions containing given addresses. */

/* input 081f1934 function entry 081f1934 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081f1934(undefined4 param_1,int param_2,uint param_3,undefined4 param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  bool bVar7;
  undefined4 uStack_24;
  
  uStack_24 = param_4;
  iVar2 = func_0x081f07a0();
  iVar3 = func_0x081f17bc();
  cVar1 = func_0x081f08a8();
  iVar4 = func_0x081ecf1c(param_3);
  iVar5 = func_0x081ed264();
  if ((iVar4 != iVar5) && ((byte)(cVar1 - 1U) < 0xfe)) {
    if ((param_3 ^ 0x80) < 0x7f) {
      bVar7 = iVar3 == 2;
    }
    else {
      bVar7 = iVar3 == 1;
    }
    if (!bVar7) {
      func_0x082ee038(_DAT_081f19d4,_DAT_081f19d8,2,iVar3,param_3);
      return 0xb;
    }
  }
  iVar4 = func_0x081f0b28((int)&uStack_24 + 3,param_1,param_3,0);
  if (iVar4 == 0) {
    if ((param_2 == 0x5a) || (param_2 == 0x5c)) {
      if (iVar3 == 2) {
        func_0x081f14ac(3,4);
      }
      else {
        func_0x081f06c4(uStack_24._3_1_,param_3);
      }
    }
    uVar6 = 9;
  }
  else {
    uVar6 = 0;
    if (iVar2 != 0) {
      func_0x081f487c(iVar2);
      uVar6 = 0;
    }
  }
  return uVar6;
}


/* input 081f4010 function entry 081f3fe6 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_081f3fe6(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char in_CY;
  
  if (in_CY != '\0') {
    param_2 = 0x19;
  }
  func_0x082ee358(_DAT_081f400c,_DAT_081f4008,0x1e6,1,param_1,param_2,param_3,param_4);
  return;
}


/* input 081ecf1c function entry 081ecf0a (created) */

undefined4 aux_081ecf0a(void)

{
  undefined4 uVar1;
  char in_ZR;
  
  if (in_ZR == '\0') {
    func_0x081ec578();
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}


/* input 081ed9d8 function entry 081ed9d8 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 aux_081ed9d8(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int aiStack_20 [4];
  
  aiStack_20[0] = param_1;
  aiStack_20[1] = param_2;
  aiStack_20[2] = param_3;
  aiStack_20[3] = param_4;
  uVar2 = func_0x081ec000(aiStack_20,4,1);
  uVar1 = _DAT_081eda28;
  uVar4 = 0;
  while( true ) {
    if (uVar2 <= (uVar4 & 0xffff)) {
      func_0x082ee9d8(_DAT_081eda2c,_DAT_081eda30,0);
      return 0xff;
    }
    iVar3 = aiStack_20[uVar4];
    if (((iVar3 != 0) && (*(char *)(iVar3 + 8) == '\x01')) &&
       (iVar3 = func_0x081ec03c(iVar3,uVar1), iVar3 != 0)) break;
    uVar4 = uVar4 + 1;
  }
  return *(undefined1 *)aiStack_20[uVar4];
}

