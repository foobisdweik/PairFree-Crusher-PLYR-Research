/* Functions containing given addresses. */

/* input 081f3fac function entry 081f3fac (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081f3fac(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  
  piVar1 = _DAT_081f3fdc;
  if (*_DAT_081f3fdc == 0x14) {
    uVar2 = 0xfffffffe;
  }
  else if (param_1 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    func_0x082ee988(_DAT_081f3fe0 + *_DAT_081f3fdc * 8,param_1,8);
    uVar2 = 0;
    *piVar1 = *piVar1 + 1;
  }
  return uVar2;
}


/* input 081f3f5e function entry 081f3f5e (existing) */

undefined1 *
aux_081f3f5e(char param_1,undefined1 param_2,undefined2 param_3,int param_4,undefined1 param_5)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)func_0x081ed1b4(param_4 + 0xc);
  if (puVar1 != (undefined1 *)0x0) {
    puVar1[4] = param_5;
    *(short *)(puVar1 + 2) = (short)param_4 + 6;
    *puVar1 = 6;
    puVar1[1] = 0;
    puVar1[5] = 0xcc;
    puVar1[6] = param_1 << 4 | 5;
    puVar1[7] = param_2;
    *(short *)(puVar1 + 8) = (short)param_4 + 2;
    *(undefined2 *)(puVar1 + 10) = param_3;
    puVar1 = puVar1 + 0xc;
  }
  return puVar1;
}


/* input 081f3fe4 function entry 081f3fac (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081f3fac(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  
  piVar1 = _DAT_081f3fdc;
  if (*_DAT_081f3fdc == 0x14) {
    uVar2 = 0xfffffffe;
  }
  else if (param_1 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    func_0x082ee988(_DAT_081f3fe0 + *_DAT_081f3fdc * 8,param_1,8);
    uVar2 = 0;
    *piVar1 = *piVar1 + 1;
  }
  return uVar2;
}

