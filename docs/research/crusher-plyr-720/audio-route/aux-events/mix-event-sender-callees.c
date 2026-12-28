/* Functions containing given addresses. */

/* input 082ee038 function entry 0824541c (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0824541c(undefined4 param_1)

{
                    /* WARNING: Could not recover jumptable at 0x082ee040. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_082ee044)(_DAT_0824542c,_DAT_08245428,1,param_1);
  return;
}


/* input 082ee9d8 : no PUSH {..,LR} found within 0x400 bytes */

/* input 082eeb08 function entry 0824554c (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0824554c(uint param_1,undefined1 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  if (param_2 == (undefined1 *)0x0) {
    uVar2 = 0;
    uVar1 = _DAT_0824559c;
  }
  else {
    if (param_1 < 2) {
      aux_0823181c(0,4,0x1f,4,param_1,0,0,0);
      *param_2 = 0;
      return;
    }
    uVar2 = 1;
    uVar1 = _DAT_082455a0;
  }
                    /* WARNING: Could not recover jumptable at 0x082eeb10. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_082eeb14)(_DAT_08245598,uVar1,uVar2,param_1);
  return;
}


/* input 081ed8b0 function entry 081ed8b0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 aux_081ed8b0(void)

{
  undefined1 *puVar1;
  
  puVar1 = _DAT_081ed8c4;
  func_0x082ee038(_DAT_081ed8cc,_DAT_081ed8c8,1,*_DAT_081ed8c4);
  return *puVar1;
}


/* input 081ecf28 function entry 081ecf0a (created) */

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


/* input 081f3f28 function entry 081f3f28 (created) */

undefined1 * aux_081f3f28(undefined1 param_1,undefined2 param_2,int param_3,undefined1 param_4)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)func_0x081ed1b4(param_3 + 0xc);
  if (puVar1 != (undefined1 *)0x0) {
    *(short *)(puVar1 + 2) = (short)param_3 + 6;
    *puVar1 = 6;
    puVar1[1] = 0;
    puVar1[5] = 0xcc;
    puVar1[4] = param_4;
    puVar1[6] = 5;
    puVar1[7] = param_1;
    *(short *)(puVar1 + 8) = (short)param_3 + 2;
    *(undefined2 *)(puVar1 + 10) = param_2;
    puVar1 = puVar1 + 0xc;
  }
  return puVar1;
}


/* input 082ee988 : no PUSH {..,LR} found within 0x400 bytes */

/* input 081ecd48 function entry 081ecd48 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081ecd48(int param_1,uint param_2)

{
  byte bVar1;
  int iVar2;
  undefined4 uStack_1c;
  uint *puStack_18;
  undefined4 uStack_14;
  
  func_0x082ee038(_DAT_081ecdfc,_DAT_081ecdf8,2,param_1,param_2);
  if (param_1 != 0) {
    iVar2 = func_0x081ed12e(param_1);
    if ((param_2 ^ 0x80) < 0x7f) {
      if (param_2 != 0xff) {
        param_2 = param_2 & 0x7f;
      }
      bVar1 = func_0x081f97ec(iVar2 + 6,*(undefined2 *)(iVar2 + 2),param_2,1);
      func_0x081ed1d0(iVar2);
      return (int)(char)-(bVar1 ^ 1);
    }
    puStack_18 = (uint *)0x0;
    uStack_14 = 0;
    if (param_2 != 0xff) {
      param_2 = param_2 & 0x7f;
    }
    uStack_1c = (uint)CONCAT12((char)param_2,2);
    puStack_18 = (uint *)func_0x081ed1b4(*(ushort *)(iVar2 + 2) + 4);
    if (puStack_18 != (uint *)0x0) {
      *puStack_18 = (uint)*(ushort *)(iVar2 + 2);
      func_0x082ee988(puStack_18 + 1,iVar2 + 6,*(undefined2 *)(iVar2 + 2));
      func_0x081ebe38(&uStack_1c);
      func_0x081f4010(iVar2 + 6,4);
      func_0x081ed1d0(iVar2);
      return 0;
    }
    func_0x082eeb08(_DAT_081ecdfc,_DAT_081ece00,0);
  }
  return -1;
}


/* input 081ed12e function entry 081ed11c (created) */

undefined1 aux_081ed11c(void)

{
  undefined1 uVar1;
  
  uVar1 = func_0x0822f3ec(7);
  return uVar1;
}


/* input 081ece8c function entry 081ece08 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081ece08(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uStack_1c;
  int *piStack_18;
  undefined4 uStack_14;
  
  uStack_1c = param_2;
  piStack_18 = (int *)param_3;
  uStack_14 = param_4;
  iVar2 = func_0x081ed8d0();
  if ((iVar2 == param_1) || (iVar2 = func_0x081ed964(), iVar2 == param_1)) {
    piStack_18 = (int *)0x0;
    uStack_14 = 0;
    uStack_1c = 2;
    iVar2 = func_0x081ed8d0();
    if (iVar2 == param_1) {
      uVar1 = aux_081ed8b0();
    }
    else {
      uVar1 = func_0x081ed8dc();
    }
    uStack_1c._0_3_ = CONCAT12(uVar1,(undefined2)uStack_1c);
    piStack_18 = (int *)func_0x081ed1b4(param_3 + 4);
    if (piStack_18 == (int *)0x0) {
      func_0x082eeb08(_DAT_081ece88,_DAT_081ece84,0);
      param_3 = 0;
    }
    else {
      *piStack_18 = param_3;
      func_0x082ee988(piStack_18 + 1,param_2,param_3);
      func_0x081ebe38(&uStack_1c);
    }
  }
  else {
    param_3 = func_0x081ec0c4(param_1,param_2,param_3);
  }
  return param_3;
}


/* input 081ec0c4 function entry 081ec0c4 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081ec0c4(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar2 = param_3;
  func_0x081f1ce8(param_2);
  func_0x081edf24(param_1,param_2);
  uVar1 = func_0x081ec088(param_1,param_2,param_3);
  func_0x082ee038(_DAT_081ec100,_DAT_081ec0fc,3,param_1,param_3,uVar1,uVar2);
  return uVar1;
}


/* input 081ed1d0 function entry 0823ffc8 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0823ffc8(undefined4 param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined2 *puVar3;
  int iVar4;
  undefined4 unaff_r4;
  undefined4 unaff_lr;
  
  iVar4 = param_3;
  iVar1 = func_0x0824a2d4();
  if (iVar1 == 0) {
    iVar1 = func_0x081f44a8();
    func_0x082ee038(_DAT_08240068,_DAT_08240064,3,param_1,param_2,param_3,iVar4);
    if (iVar1 == 0xffff) {
      uVar2 = 6;
    }
    else {
      uVar2 = 7;
    }
    func_0x081ecf2a(uVar2);
    uVar2 = func_0x081ecf38();
    puVar3 = (undefined2 *)aux_081f3f28(0x5c,0x2c82,param_3 + 2U & 0xffff,uVar2);
    if (puVar3 == (undefined2 *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x082eeb10. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*_DAT_082eeb14)(_DAT_08240068,_DAT_0824006c,0);
      return;
    }
    *puVar3 = (short)param_1;
    func_0x082ee988(puVar3 + 1,param_2,param_3);
    iVar4 = func_0x081ee5b8(puVar3,uVar2,0);
    func_0x082ee038(_DAT_08240068,_DAT_08240070,1,iVar4);
    if (iVar4 != 0) {
      iVar4 = func_0x081ed12e(puVar3);
      func_0x082ee038(_DAT_081ed1f4,_DAT_081ed1f0,1,iVar4,unaff_r4,unaff_lr);
      if (iVar4 == 0) {
        return;
      }
                    /* WARNING: Could not recover jumptable at 0x082ee4b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*_DAT_082ee4b4)(iVar4);
      return;
    }
  }
  return;
}

