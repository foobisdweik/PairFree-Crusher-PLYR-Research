/* Selected Master .35 functions. Pointer-derived MCU mapping. */

/* function at 081be53c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081be53c(byte *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  byte bVar2;
  
  if ((param_1 == (byte *)0x0) || (3 < *param_1)) {
    uVar1 = 0xffffffff;
  }
  else {
    if (param_1[1] == 0) {
      if (param_1[2] == 0) {
        bVar2 = 0x30;
      }
      else {
        bVar2 = 0x20;
      }
    }
    else {
      bVar2 = 0;
    }
    if (param_1[3] != 0) {
      bVar2 = bVar2 | 2;
    }
    if (param_1[4] != 0) {
      bVar2 = bVar2 | 1;
    }
    *(byte *)(_DAT_081be598 + (uint)*param_1 + 0x50) = bVar2;
    func_0x081ad6f0(0,0,0,0,param_4);
    func_0x081ad704(*param_1 + 3,bVar2);
    uVar1 = 0;
  }
  return uVar1;
}


/* function at 081be514 */

undefined4 aux_081be514(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    uVar1 = 0xfffffffe;
  }
  else {
    func_0x081beb14(0,1);
    func_0x081beda0(param_1);
    func_0x081beb14(0);
    uVar1 = 0;
  }
  return uVar1;
}


/* function at 081be444 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081be444(uint param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = _DAT_081be468;
  if ((param_2 == 0) || (3 < param_1)) {
    uVar2 = 0xfffffffe;
  }
  else {
    *(undefined4 *)(_DAT_081be468 + (param_1 + 0x10) * 4) = param_3;
    uVar2 = 0;
    *(int *)(iVar1 + (param_1 + 0xc) * 4) = param_2;
  }
  return uVar2;
}


/* function at 081be964 */

undefined4 aux_081be964(uint param_1,undefined1 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((param_1 < 4) && (param_2 != (undefined1 *)0x0)) {
    iVar1 = func_0x081ad710(param_1 + 3 & 0xff);
    if (iVar1 == 0) {
      *param_2 = 0;
      uVar2 = 0;
    }
    else {
      uVar2 = 0;
      *param_2 = 1;
    }
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}


/* function at 081ad710 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_081ad710(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  switch(param_1) {
  case 3:
    uVar1 = 0x300;
    break;
  case 4:
    uVar1 = 0x400;
    break;
  case 5:
    uVar1 = 0x500;
    break;
  case 6:
    uVar1 = 0x600;
    break;
  default:
    goto LAB_081ad72a;
  }
  *puRam081ad764 = uVar1;
LAB_081ad72a:
  uVar2 = *_DAT_081ad768 >> 7;
  func_0x082ee038(_DAT_081ad770,_DAT_081ad76c,3,param_1 + -3,*_DAT_081ad768,uVar2);
  return uVar2;
}


/* function at 0824c388 */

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


/* function at 081aa488 */

undefined4 aux_081aa488(void)

{
  return 0;
}


/* function at 081a77e4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081a77e4(uint param_1,undefined1 *param_2)

{
  int *piVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  undefined1 *puStack_14;
  
  piVar1 = _DAT_081a7850;
  puStack_14 = param_2;
  if (*_DAT_081a7850 == 0) {
    func_0x082ee938();
    func_0x081a7664(0x21,_DAT_081a7854);
    *piVar1 = 1;
  }
  if ((param_1 < 0x41) && (param_2 != (undefined1 *)0x0)) {
    func_0x082eeb38(&puStack_14);
    iVar4 = _DAT_081a7858;
    *(undefined4 *)(_DAT_081a7858 + param_1 * 8) = 0;
    *(undefined4 *)(iVar4 + param_1 * 8 + 4) = 0;
    func_0x082ef438(puStack_14);
    bVar2 = func_0x081a76e8(param_1,*param_2);
    bVar3 = func_0x081a777c(param_1,*(undefined4 *)(param_2 + 4));
    func_0x082ee938(param_1);
    iVar4 = (int)(char)(bVar2 | bVar3);
    func_0x082ee5f8(param_1);
  }
  else {
    iVar4 = -2;
  }
  return iVar4;
}


/* function at 081a76b0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081a76b0(uint param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iStack_14;
  
  if ((param_1 < 0x41) && (param_2 != 0)) {
    iStack_14 = param_2;
    func_0x082eeb38(&iStack_14);
    iVar1 = _DAT_081a76e4;
    *(int *)(_DAT_081a76e4 + param_1 * 8) = param_2;
    *(undefined4 *)(iVar1 + param_1 * 8 + 4) = param_3;
    func_0x082ef438(iStack_14);
    uVar2 = 0;
  }
  else {
    uVar2 = 0xfffffffe;
  }
  return uVar2;
}


/* function at 082318d4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_082318d4(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  undefined4 uVar2;
  
  piVar1 = _DAT_08231904;
  if (*_DAT_08231904 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    func_0x082ee038(_DAT_08231908,_DAT_0823190c,2,param_1,param_2,param_2);
    (**(code **)(*piVar1 + 0xc))(*piVar1,param_1,param_2);
    uVar2 = 0;
  }
  return uVar2;
}

