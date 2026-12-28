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


/* input 081e79a0 function entry 081e79a0 (created) */

undefined4 aux_081e79a0(void)

{
  char *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = (char *)func_0x081e2c60();
  if (*pcVar1 == '\x02') {
    uVar2 = 2;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}


/* input 081e6cc8 function entry 081e6c78 (created) */

/* WARNING: Possible PIC construction at 0x081e6c0a: Changing call to branch */
/* WARNING: Possible PIC construction at 0x081e6c1e: Changing call to branch */
/* WARNING: Possible PIC construction at 0x081e6c34: Changing call to branch */
/* WARNING: Possible PIC construction at 0x081e6c94: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x081e6c22) */
/* WARNING: Removing unreachable block (ram,0x081e6c0e) */
/* WARNING: Removing unreachable block (ram,0x081e6c38) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_081e6c78(undefined4 param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  uint uVar7;
  undefined4 unaff_r4;
  undefined1 *puVar8;
  char in_ZR;
  undefined1 auStack_140 [8];
  int *piStack_138;
  undefined4 uStack_134;
  undefined1 *puStack_130;
  uint uStack_12c;
  undefined4 uStack_128;
  undefined1 auStack_120 [256];
  undefined4 uStack_20;
  int iStack_18;
  undefined4 uStack_14;
  
  piVar3 = _DAT_08254488;
  iVar2 = _DAT_081e6cc4;
  puVar8 = &stack0xfffffff8;
  if (in_ZR == '\0') {
    if (param_4 != 1) {
      iVar4 = _DAT_081e6cc4 + 0x57;
      iStack_18 = param_4;
      uStack_14 = unaff_r4;
      if (*_DAT_08254488 == 0) {
        func_0x0824db8e();
        *piVar3 = 1;
      }
      iVar5 = func_0x081c4d10();
      if (iVar5 != 0) {
        bVar1 = (bool)isCurrentModePrivileged();
        if (bVar1) {
          isIRQinterruptsEnabled();
        }
        disableIRQinterrupts();
        func_0x081c53ba();
        *(uint *)(_DAT_08254490 + 0x14) = *(uint *)(_DAT_08254490 + 0x14) | 8;
        *_DAT_08254494 = 2;
        _DAT_08254494[1] = iVar4;
        _DAT_08254494[2] = iVar2;
        _DAT_08254494[3] = 0x56a;
        _DAT_08254494[4] = _DAT_08254498;
        do {
                    /* WARNING: Do nothing block with infinite loop */
        } while( true );
      }
      uStack_20 = uStack_14;
      uVar7 = 0;
      if (*_DAT_08253d90 != '\0') {
        uVar7 = func_0x082ebd20(auStack_120,0x100,_DAT_0825448c);
        piVar3 = _DAT_08253d94;
        if ((int)uVar7 < 0) {
          uVar7 = 0;
        }
        else {
          if (0xff < uVar7) {
            uVar7 = 0xff;
          }
          uStack_134 = 4;
          piStack_138 = _DAT_08253d94;
          uStack_128 = 0;
          puStack_130 = auStack_120;
          uStack_12c = uVar7;
          func_0x082ede38(0xf12,0,auStack_140);
          *piVar3 = *piVar3 + 1;
        }
      }
      return uVar7;
    }
    uVar6 = _DAT_081e6cbc;
    if ((param_2 == 0) &&
       (uVar6 = _DAT_081e6cc0, param_2 = param_3, puVar8 = (undefined1 *)register0x00000054,
       param_3 == 0)) {
      return 0;
    }
  }
  else {
    puVar8 = &stack0xfffffff0;
    uVar6 = _DAT_081e6c58;
    if ((param_2 == 0) && (uVar6 = _DAT_081e6c68, param_2 = param_3, param_3 == 0)) {
      return 0;
    }
  }
  *(undefined4 *)(puVar8 + -4) = uVar6;
                    /* WARNING: Could not recover jumptable at 0x082ee990. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  uVar7 = (*_DAT_082ee994)(*(undefined4 *)(puVar8 + -4),param_2,0x10);
  return uVar7;
}


/* input 081e4bf8 function entry 081e4b88 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_081e4b88(void)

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
  func_0x081e3d54(0xffff,1);
  uVar1 = aux_081e79a0();
  iVar2 = func_0x081e7b4c();
  func_0x082ee038(_DAT_081e4bf4,_DAT_081e4bf0,2,iVar2);
  uVar4 = 0;
  uVar6 = uVar5;
  if (iVar2 != 0) {
    for (; uVar4 = uVar5, uVar6 < uVar1; uVar6 = uVar6 + 1) {
      pbVar3 = (byte *)func_0x081e7a04(uVar6 & 0xff);
      if (((pbVar3 != (byte *)0x0) && (*(short *)(pbVar3 + 2) != -1)) && (3 < *pbVar3)) {
        uVar5 = func_0x081e4a60(*(short *)(pbVar3 + 2),&uStack_24);
      }
    }
  }
  return uVar4;
}


/* input 081e7a04 function entry 081e7a04 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081e7a04(uint param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = aux_081e79a0();
  if (param_1 < uVar1) {
    iVar2 = _DAT_081e7a2c + param_1 * 0x30;
  }
  else {
    func_0x082eeb08(_DAT_081e7a30,_DAT_081e7a34,1,param_1);
    iVar2 = 0;
  }
  return iVar2;
}


/* input 081e4c04 function entry 081e4c04 (created) */

int aux_081e4c04(undefined4 param_1)

{
  int iVar1;
  undefined4 extraout_r3;
  undefined4 uVar2;
  
  uVar2 = param_1;
  iVar1 = func_0x082ee408();
  if (iVar1 != 0) {
    func_0x082528d0(iVar1,0,param_1,extraout_r3,uVar2);
  }
  return iVar1;
}


/* input 081eb8e8 function entry 081eb8e8 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081eb8e8(int param_1,int param_2,uint param_3)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = func_0x081e79b4();
  if ((param_1 == 0xffff) || (iVar2 == 0)) {
    func_0x082eeb08(_DAT_081eb980,_DAT_081eb97c,0);
    iVar2 = _DAT_081eb984;
  }
  else {
    if (*(uint *)(iVar2 + 0xc) < param_3) {
      uVar3 = *(uint *)(iVar2 + 0xc) & 0xffff;
      iVar2 = func_0x081eb818(param_1,param_2,uVar3);
      bVar1 = iVar2 != 0;
      if (!bVar1) {
        iVar2 = aux_081eb8e8(param_1,param_2 + uVar3,param_3 - uVar3 & 0xffff);
      }
      func_0x082ee038(_DAT_081eb980,_DAT_081eb988,4,param_3,uVar3,iVar2,bVar1);
    }
    else {
      iVar2 = func_0x081eb818(param_1,param_2,param_3);
      uVar3 = param_3;
    }
    func_0x082ee038(_DAT_081eb980,_DAT_081eb98c,4,iVar2,param_1,param_3,uVar3);
  }
  return iVar2;
}


/* input 081e4c1e function entry 081e4c04 (created) */

int aux_081e4c04(undefined4 param_1)

{
  int iVar1;
  undefined4 extraout_r3;
  undefined4 uVar2;
  
  uVar2 = param_1;
  iVar1 = func_0x082ee408();
  if (iVar1 != 0) {
    func_0x082528d0(iVar1,0,param_1,extraout_r3,uVar2);
  }
  return iVar1;
}

