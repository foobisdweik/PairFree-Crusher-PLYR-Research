/* Functions containing given addresses. */

/* input 08144c78 function entry 08144bbc (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

short aux_08144bbc(uint param_1,uint param_2,uint param_3)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  short sVar8;
  uint uVar9;
  
  piVar1 = _DAT_08144cd8;
  if ((param_2 < 0x62) && (uVar9 = (uint)*(byte *)(_DAT_08144cd4 + param_2), uVar9 < 0x10)) {
    if ((*_DAT_08144cd8 == 0) && (*_DAT_08144cdc == '\0')) {
      func_0x08144b8c();
      iVar5 = *piVar1;
      iVar2 = iVar5;
      for (uVar3 = 0; uVar3 < *_DAT_08144ce0; uVar3 = uVar3 + 1) {
        if (((*(char *)(iVar5 + uVar3 * 8) == '\x06') && (*(char *)(iVar2 + 1) == '\x18')) &&
           (*(short *)(iVar2 + 2) == 0)) {
          func_0x08144ad8();
          break;
        }
        iVar2 = iVar2 + 8;
      }
      func_0x08144b1c();
    }
    iVar2 = *piVar1;
    uVar3 = 1 << (param_3 & 0xff);
    if (iVar2 != 0) {
      iVar5 = iVar2;
      for (uVar6 = 0; uVar6 < *_DAT_08144ce0; uVar6 = uVar6 + 1) {
        if (((*(byte *)(iVar2 + uVar6 * 8) == uVar9) && (*(byte *)(iVar5 + 1) == param_1)) &&
           ((*(uint *)(iVar5 + 4) & uVar3) != 0)) {
          sVar8 = *(short *)(iVar5 + 2);
          uVar4 = _DAT_08144ce8;
          goto LAB_08144cb4;
        }
        iVar5 = iVar5 + 8;
      }
    }
    for (iVar2 = 0; *(int *)(_DAT_08144ce4 + uVar9 * 8) != iVar2; iVar2 = iVar2 + 1) {
      iVar5 = *(int *)(_DAT_08144ce4 + uVar9 * 8 + 4);
      sVar8 = 0;
      if (iVar5 == 0) goto LAB_08144c70;
      iVar7 = iVar5 + iVar2 * 7;
      if ((*(byte *)(iVar5 + iVar2 * 7) == param_1) && ((*(uint *)(iVar7 + 3) & uVar3) != 0)) {
        sVar8 = *(short *)(iVar7 + 1);
        if (sVar8 == 0x3e) goto LAB_08144c78;
        goto LAB_08144c70;
      }
    }
    sVar8 = 0;
LAB_08144c70:
    uVar4 = _DAT_08144cd0;
    if (sVar8 != -0xff9) goto LAB_08144cb4;
LAB_08144c78:
    iVar2 = func_0x0814bbdc();
    uVar4 = _DAT_08144cd0;
    if (iVar2 != 0) goto LAB_08144cb4;
  }
  sVar8 = 0;
  uVar4 = _DAT_08144cd0;
LAB_08144cb4:
  func_0x081e75f8(_DAT_08144cec,uVar4,5,param_1,param_2,param_3,sVar8,0);
  return sVar8;
}

