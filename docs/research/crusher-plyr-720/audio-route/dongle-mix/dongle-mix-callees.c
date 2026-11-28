/* Functions containing given addresses. */

/* input 081e7988 : no PUSH {..,LR} found within 0x400 bytes */

/* input 081397ac function entry 081397ac (created) */

undefined4 aux_081397ac(void)

{
  char *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (char *)func_0x08132a78();
  if (*pcVar1 == '\x02') {
    uVar2 = 2;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


/* input 081387c4 function entry 08138774 (created) */

/* WARNING: Possible PIC construction at 0x08138706: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0813871a: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08138730: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08138790: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x0813871e) */
/* WARNING: Removing unreachable block (ram,0x0813870a) */
/* WARNING: Removing unreachable block (ram,0x08138734) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_08138774(undefined4 param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 unaff_r4;
  char in_ZR;
  undefined1 auStack_140 [8];
  int *piStack_138;
  undefined4 uStack_134;
  undefined1 *puStack_130;
  uint uStack_12c;
  undefined4 uStack_128;
  undefined1 auStack_120 [256];
  undefined4 uStack_20;
  int iStack_10;
  undefined4 uVar7;
  
  iVar2 = _DAT_081387c0;
  if (in_ZR == '\0') {
    if (param_4 != 1) {
      iVar4 = _DAT_081387c0 + 0x57;
      iStack_10 = unaff_r4;
      iVar5 = func_0x080ecaaa();
      uStack_20 = iStack_10;
      if (iVar5 != 0) {
        bVar1 = (bool)isCurrentModePrivileged();
        if (bVar1) {
          isIRQinterruptsEnabled();
        }
        disableIRQinterrupts();
        func_0x080ed13a();
        *(uint *)(_DAT_0815e3a4 + 0x14) = *(uint *)(_DAT_0815e3a4 + 0x14) | 8;
        *_DAT_0815e3a8 = 2;
        _DAT_0815e3a8[1] = iVar4;
        _DAT_0815e3a8[4] = _DAT_0815e3ac;
        _DAT_0815e3a8[2] = iVar2;
        _DAT_0815e3a8[3] = 0x56a;
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      iStack_10 = _DAT_0815e3a0;
      uVar6 = 0;
      if (*_DAT_0815dcd8 != '\0') {
        uVar6 = func_0x081e56b0(auStack_120,0x100,_DAT_0815e3a0);
        piVar3 = _DAT_0815dcdc;
        if ((int)uVar6 < 0) {
          uVar6 = 0;
        }
        else {
          piStack_138 = _DAT_0815dcdc;
          if (0xff < uVar6) {
            uVar6 = 0xff;
          }
          uStack_134 = 4;
          uStack_128 = 0;
          puStack_130 = auStack_120;
          uStack_12c = uVar6;
          func_0x081e7998(0xf12,0,auStack_140);
          *piVar3 = *piVar3 + 1;
        }
      }
      return uVar6;
    }
    uVar7 = _DAT_081387b8;
    if ((param_2 == 0) && (uVar7 = _DAT_081387bc, param_2 = param_3, param_3 == 0)) {
      return 0;
    }
  }
  else {
    uVar7 = _DAT_08138754;
    iStack_10 = param_2;
    if ((param_2 == 0) && (uVar7 = _DAT_08138764, param_2 = param_3, param_3 == 0)) {
      return 0;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x081e79b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar6 = (*_DAT_081e79bc)(uVar7,param_2,0x10);
  return uVar6;
}


/* input 08134920 function entry 081348b0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_081348b0(void)

{
  uint uVar1;
  int iVar2;
  byte *pbVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  uVar5 = 0;
  uStack_20 = 0;
  uStack_1c = 0;
  uStack_24 = 0;
  func_0x08133a20(0xffff,1);
  uVar1 = aux_081397ac();
  iVar2 = func_0x0813995c();
  func_0x081e7988(_DAT_0813491c,_DAT_08134918,2,iVar2);
  uVar4 = 0;
  uVar6 = uVar5;
  if (iVar2 != 0) {
    for (; uVar4 = uVar5, uVar6 < uVar1; uVar6 = uVar6 + 1) {
      pbVar3 = (byte *)func_0x08139814(uVar6 & 0xff);
      if (((pbVar3 != (byte *)0x0) && (*(short *)(pbVar3 + 2) != -1)) && (3 < *pbVar3)) {
        uVar5 = func_0x08134788(*(short *)(pbVar3 + 2),&uStack_24);
      }
    }
  }
  return uVar4;
}


/* input 08139814 function entry 08139814 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_08139814(uint param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = aux_081397ac();
  if (param_1 < uVar1) {
    iVar2 = _DAT_0813983c + param_1 * 0x30;
  }
  else {
    func_0x081e7808(_DAT_08139840,_DAT_08139844,1,param_1);
    iVar2 = 0;
  }
  return iVar2;
}


/* input 0813492c function entry 0813492c (created) */

int aux_0813492c(undefined4 param_1)

{
  int iVar1;
  undefined4 extraout_r3;
  undefined4 uVar2;
  
  uVar2 = param_1;
  iVar1 = func_0x081e80c0();
  if (iVar1 != 0) {
    func_0x0815c7e8(iVar1,0,param_1,extraout_r3,uVar2);
  }
  return iVar1;
}


/* input 0813d864 function entry 0813d864 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_0813d864(int param_1,int param_2,uint param_3)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar2 = func_0x081397c0();
  iVar3 = _DAT_0813d900;
  if ((param_1 == 0xffff) || (iVar2 == 0)) {
    func_0x081e7808(_DAT_0813d8fc,_DAT_0813d8f8,0);
  }
  else {
    if (*(uint *)(iVar2 + 0xc) < param_3) {
      uVar4 = *(uint *)(iVar2 + 0xc) & 0xffff;
      iVar3 = func_0x0813d794(param_1,param_2,uVar4);
      bVar1 = iVar3 != 0;
      if (!bVar1) {
        iVar3 = aux_0813d864(param_1,param_2 + uVar4,param_3 - uVar4 & 0xffff);
      }
      func_0x081e7988(_DAT_0813d8fc,_DAT_0813d904,4,param_3,uVar4,iVar3,bVar1);
    }
    else {
      iVar3 = func_0x0813d794(param_1,param_2,param_3);
      uVar4 = param_3;
    }
    func_0x081e7988(_DAT_0813d8fc,_DAT_0813d908,4,iVar3,param_1,param_3,uVar4);
  }
  return iVar3;
}


/* input 08134946 function entry 0813492c (created) */

int aux_0813492c(undefined4 param_1)

{
  int iVar1;
  undefined4 extraout_r3;
  undefined4 uVar2;
  
  uVar2 = param_1;
  iVar1 = func_0x081e80c0();
  if (iVar1 != 0) {
    func_0x0815c7e8(iVar1,0,param_1,extraout_r3,uVar2);
  }
  return iVar1;
}


/* input 0815e358 function entry 08138774 (existing) */

/* WARNING: Possible PIC construction at 0x08138706: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0813871a: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08138730: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08138790: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x0813871e) */
/* WARNING: Removing unreachable block (ram,0x0813870a) */
/* WARNING: Removing unreachable block (ram,0x08138734) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_08138774(undefined4 param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 unaff_r4;
  char in_ZR;
  undefined1 auStack_140 [8];
  int *piStack_138;
  undefined4 uStack_134;
  undefined1 *puStack_130;
  uint uStack_12c;
  undefined4 uStack_128;
  undefined1 auStack_120 [256];
  undefined4 uStack_20;
  int iStack_10;
  undefined4 uVar7;
  
  iVar2 = _DAT_081387c0;
  if (in_ZR == '\0') {
    if (param_4 != 1) {
      iVar4 = _DAT_081387c0 + 0x57;
      iStack_10 = unaff_r4;
      iVar5 = func_0x080ecaaa();
      uStack_20 = iStack_10;
      if (iVar5 != 0) {
        bVar1 = (bool)isCurrentModePrivileged();
        if (bVar1) {
          isIRQinterruptsEnabled();
        }
        disableIRQinterrupts();
        func_0x080ed13a();
        *(uint *)(_DAT_0815e3a4 + 0x14) = *(uint *)(_DAT_0815e3a4 + 0x14) | 8;
        *_DAT_0815e3a8 = 2;
        _DAT_0815e3a8[1] = iVar4;
        _DAT_0815e3a8[4] = _DAT_0815e3ac;
        _DAT_0815e3a8[2] = iVar2;
        _DAT_0815e3a8[3] = 0x56a;
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      iStack_10 = _DAT_0815e3a0;
      uVar6 = 0;
      if (*_DAT_0815dcd8 != '\0') {
        uVar6 = func_0x081e56b0(auStack_120,0x100,_DAT_0815e3a0);
        piVar3 = _DAT_0815dcdc;
        if ((int)uVar6 < 0) {
          uVar6 = 0;
        }
        else {
          piStack_138 = _DAT_0815dcdc;
          if (0xff < uVar6) {
            uVar6 = 0xff;
          }
          uStack_134 = 4;
          uStack_128 = 0;
          puStack_130 = auStack_120;
          uStack_12c = uVar6;
          func_0x081e7998(0xf12,0,auStack_140);
          *piVar3 = *piVar3 + 1;
        }
      }
      return uVar6;
    }
    uVar7 = _DAT_081387b8;
    if ((param_2 == 0) && (uVar7 = _DAT_081387bc, param_2 = param_3, param_3 == 0)) {
      return 0;
    }
  }
  else {
    uVar7 = _DAT_08138754;
    iStack_10 = param_2;
    if ((param_2 == 0) && (uVar7 = _DAT_08138764, param_2 = param_3, param_3 == 0)) {
      return 0;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x081e79b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar6 = (*_DAT_081e79bc)(uVar7,param_2,0x10);
  return uVar6;
}


/* input 081e79b8 function entry 08138774 (existing) */

/* WARNING: Possible PIC construction at 0x08138706: Changing call to branch */
/* WARNING: Possible PIC construction at 0x0813871a: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08138730: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08138790: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x0813871e) */
/* WARNING: Removing unreachable block (ram,0x0813870a) */
/* WARNING: Removing unreachable block (ram,0x08138734) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_08138774(undefined4 param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  undefined4 unaff_r4;
  char in_ZR;
  undefined1 auStack_140 [8];
  int *piStack_138;
  undefined4 uStack_134;
  undefined1 *puStack_130;
  uint uStack_12c;
  undefined4 uStack_128;
  undefined1 auStack_120 [256];
  undefined4 uStack_20;
  int iStack_10;
  undefined4 uVar7;
  
  iVar2 = _DAT_081387c0;
  if (in_ZR == '\0') {
    if (param_4 != 1) {
      iVar4 = _DAT_081387c0 + 0x57;
      iStack_10 = unaff_r4;
      iVar5 = func_0x080ecaaa();
      uStack_20 = iStack_10;
      if (iVar5 != 0) {
        bVar1 = (bool)isCurrentModePrivileged();
        if (bVar1) {
          isIRQinterruptsEnabled();
        }
        disableIRQinterrupts();
        func_0x080ed13a();
        *(uint *)(_DAT_0815e3a4 + 0x14) = *(uint *)(_DAT_0815e3a4 + 0x14) | 8;
        *_DAT_0815e3a8 = 2;
        _DAT_0815e3a8[1] = iVar4;
        _DAT_0815e3a8[4] = _DAT_0815e3ac;
        _DAT_0815e3a8[2] = iVar2;
        _DAT_0815e3a8[3] = 0x56a;
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      iStack_10 = _DAT_0815e3a0;
      uVar6 = 0;
      if (*_DAT_0815dcd8 != '\0') {
        uVar6 = func_0x081e56b0(auStack_120,0x100,_DAT_0815e3a0);
        piVar3 = _DAT_0815dcdc;
        if ((int)uVar6 < 0) {
          uVar6 = 0;
        }
        else {
          piStack_138 = _DAT_0815dcdc;
          if (0xff < uVar6) {
            uVar6 = 0xff;
          }
          uStack_134 = 4;
          uStack_128 = 0;
          puStack_130 = auStack_120;
          uStack_12c = uVar6;
          func_0x081e7998(0xf12,0,auStack_140);
          *piVar3 = *piVar3 + 1;
        }
      }
      return uVar6;
    }
    uVar7 = _DAT_081387b8;
    if ((param_2 == 0) && (uVar7 = _DAT_081387bc, param_2 = param_3, param_3 == 0)) {
      return 0;
    }
  }
  else {
    uVar7 = _DAT_08138754;
    iStack_10 = param_2;
    if ((param_2 == 0) && (uVar7 = _DAT_08138764, param_2 = param_3, param_3 == 0)) {
      return 0;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x081e79b8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar6 = (*_DAT_081e79bc)(uVar7,param_2,0x10);
  return uVar6;
}


/* input 08136a30 function entry 08136a30 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08136a30(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = func_0x0813677c();
  if (iVar1 == 0) {
    func_0x0815e358(_DAT_08136a74 + 0x5f,_DAT_08136a74,0x619);
  }
  func_0x081e7988(_DAT_08136a7c,_DAT_08136a78,1,*(undefined1 *)(iVar1 + 0x19),param_4);
  if (*(char *)(iVar1 + 0x19) == '\0') {
    func_0x0813692c(param_1,1);
    uVar2 = 2;
  }
  else {
    uVar2 = 0;
  }
  func_0x0813692c(param_1,uVar2);
  return 0;
}

