/* Functions containing given addresses. */

/* input 080ecc6e function entry 080ecc34 (created) */

bool aux_080ecc34(int param_1,byte *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  undefined4 uStack_14;
  
  uStack_14 = (uint)param_2 & 0xffffff;
  if (((((param_2 == (byte *)0x0) || (param_3 == 0)) ||
       ((iVar2 = param_1, iVar1 = func_0x080ecbe8(), iVar1 != param_1 &&
        (iVar1 = func_0x080ecc14(), iVar1 != param_1)))) || ((*param_2 & 0xef) != 5)) ||
     ((((param_2[1] != 0x5a && (1 < param_2[1] - 0x5c)) || (*(short *)(param_2 + 4) != 0x110f)) ||
      (iVar2 = func_0x080eb9f0((int)&uStack_14 + 3,1,param_3,0x110f,iVar2), iVar2 == 0)))) {
    bVar3 = false;
  }
  else {
    bVar3 = uStack_14 >> 0x18 != 0;
  }
  return bVar3;
}


/* input 080f8090 function entry 080f8038 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool aux_080f8038(undefined4 param_1,int param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  func_0x081e75f8(_DAT_080f8100,_DAT_080f80fc,3,param_1,param_2,param_4,param_3,param_4);
  if ((param_3 == 0) || (param_4 == 0)) {
    func_0x081e7a40(_DAT_080f8100,_DAT_080f8104,0);
  }
  else {
    if (((*(uint *)(_DAT_080f8108 + 4) & 0x1ff) == 0) || (uVar1 = _DAT_080f810c, param_2 == 0)) {
      func_0x080ecbe8();
      uVar1 = func_0x080ec314();
      puVar2 = (undefined1 *)func_0x080f26a0(0x5c,0x110f,param_4 + 2U & 0xffff,uVar1);
      uVar1 = _DAT_080f8110;
      if (puVar2 != (undefined1 *)0x0) {
        *puVar2 = (char)param_2;
        puVar2[1] = (char)param_1;
        func_0x081e7dd0(puVar2 + 2,param_3,param_4);
        func_0x080ecbe8();
        uVar1 = func_0x080ec314();
        if (param_2 == 0) {
          iVar3 = func_0x080ec14c(puVar2);
        }
        else {
          iVar4 = func_0x080ec516(puVar2,uVar1);
          uVar1 = func_0x080ec278(uVar1);
          uVar5 = func_0x080eb4e0(uVar1,iVar4 + 6,*(undefined2 *)(iVar4 + 2));
          iVar3 = 0;
          if (*(ushort *)(iVar4 + 2) != uVar5) {
            iVar3 = -1;
          }
          func_0x080ec5b8(iVar4);
        }
        return iVar3 == 0;
      }
    }
    func_0x081e7810(_DAT_080f8100,uVar1,0);
  }
  return false;
}


/* input 080f811c function entry 080f8114 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 slave_cosystem_110f(int param_1,undefined4 param_2,undefined4 param_3)

{
  byte bVar1;
  uint uVar2;
  code *pcVar3;
  int iVar4;
  int iVar5;
  
  if (*(short *)(param_1 + 4) == 0x110f) {
    func_0x081e75f8(_DAT_080f8194,_DAT_080f8198,2,param_3,param_2);
    iVar4 = *(ushort *)(param_1 + 2) - 4;
    if ((param_1 == -6) || (iVar4 == 0)) {
      func_0x081e7a40(_DAT_080f8194,_DAT_080f819c,0);
    }
    else {
      bVar1 = *(byte *)(param_1 + 7);
      uVar2 = (uint)*(byte *)(param_1 + 6);
      iVar5 = iVar4;
      func_0x081e75f8(_DAT_080f8194,_DAT_080f81a0,3,(uint)bVar1,uVar2,iVar4);
      pcVar3 = *(code **)(_DAT_080f81a4 + (uint)bVar1 * 4);
      if (pcVar3 == (code *)0x0) {
        func_0x081e75f8(_DAT_080f8194,_DAT_080f81a8,0,0,uVar2,iVar5);
      }
      else {
        (*pcVar3)(*(char *)(param_1 + 6) != '\0',param_1 + 8,iVar4);
      }
    }
  }
  else {
    func_0x081e7810(_DAT_080f8194,_DAT_080f81ac,1,*(short *)(param_1 + 4),param_1,param_2);
  }
  return 0;
}


/* input 0806ed16 function entry 0806ecdc (created) */

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0806ecdc(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  undefined1 *unaff_r4;
  int iVar8;
  int unaff_r6;
  int iVar9;
  int iVar10;
  uint unaff_r7;
  int unaff_r10;
  undefined4 *puVar11;
  undefined4 unaff_lr;
  undefined4 in_cr1;
  undefined1 auStack_1c [8];
  
  puVar11 = (undefined4 *)auStack_1c;
  *unaff_r4 = 0xa8;
  if (-1 < param_4 >> 4) {
    *(undefined4 *)((param_4 >> 4) + 100) = 1;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  uVar2 = *(ushort *)(param_3 * unaff_r6 + 0x1a);
  uVar6 = 0;
  _Reserved2 = unaff_r7;
  *(undefined1 *)(unaff_r7 + 7) = 0;
  *(undefined1 *)(unaff_r7 + 0x10) = 1;
  iVar9 = uVar2 + 2;
  while( true ) {
    uVar6 = uVar6 >> 4;
    bVar1 = *(byte *)(uVar6 + 0xf);
    iVar8 = **(int **)(iVar9 + param_4 * 0x4000000) - uVar6;
    puVar11[0x88] = 0x806f0bc;
    *(byte *)(uVar6 + 0xe) = bVar1;
    *(short *)(iVar9 + 0xc) = (short)iVar8;
    puVar11[-1] = unaff_lr;
    puVar11[-2] = iVar9;
    puVar11[-3] = iVar8;
    puVar11[-4] = uVar6;
    puVar11[-5] = param_4;
    puVar11[-6] = 0x806f0bc;
    iVar4 = puVar11[-6];
    cVar3 = *(char *)(iVar9 + (uint)bVar1);
    coprocessor_load(4,in_cr1,unaff_r10);
    iVar7 = param_4 >> (unaff_r7 & 0xff);
    puVar11[-7] = unaff_lr;
    puVar11[-8] = iVar9;
    puVar11[-9] = iVar8;
    puVar11[-10] = iVar7;
    puVar11[-0xb] = param_4 * 0x4000000;
    puVar11[-0xc] = (int)cVar3;
    puVar11[-0xd] = iVar4;
    iVar10 = iVar9 + 0x30;
    *(char *)(iVar4 + 3) = (char)iVar4;
    *(int *)iVar4 = iVar4;
    *(int *)(iVar4 + 4) = iVar7;
    *(uint *)(iVar4 + 8) = uVar6;
    *(int *)(iVar4 + 0xc) = iVar8;
    *(int *)(iVar4 + 0x10) = iVar10;
    *(uint *)(iVar4 + 0x14) = unaff_r7;
    unaff_r10 = unaff_r10 + 0x224;
    bVar1 = *(byte *)(iVar4 + uVar6);
    uVar5 = (uint)bVar1;
    *(uint *)uVar5 = uVar5;
    *(undefined4 *)(uVar5 + 4) = 0x88;
    *(uint *)(uVar5 + 8) = uVar6;
    *(int *)(uVar5 + 0xc) = iVar8;
    param_4 = 0x806f1a8;
    *(byte *)(uVar5 + 0x1c) = bVar1;
    puVar11[0xdf] = 0x806f1a8;
    bVar1 = *(byte *)(uVar5 + unaff_r7);
    *(uint *)(unaff_r7 + 0x92) = uVar5;
    if (0x9f < bVar1) break;
    puVar11[0x15] = 0x806eefc;
    uVar6 = (uint)bRam000000ac;
    *(short *)(iVar9 + 0x3c) = (short)iVar8;
    puVar11[-0xe] = unaff_lr;
    puVar11[-0xf] = unaff_r7;
    puVar11 = puVar11 + -0x10;
    *puVar11 = 0xbd;
    iVar9 = iVar10;
  }
  puVar11[0x2a] = 0x8800;
  puVar11[-0xe] = unaff_lr;
  puVar11[-0xf] = iVar10;
  puVar11[-0x10] = puVar11[0x34];
  puVar11[-0x11] = iRam0806ef84 + 4;
  puVar11[-0x12] = 0x88;
  puVar11[-0x13] = 0xf0;
  iRam00000104 = iRam0806ef84;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* input 0806ed54 function entry 0806ed1e (created) */

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Removing unreachable block (ram,0x0806ee0a) */
/* WARNING: Removing unreachable block (ram,0x0806effc) */
/* WARNING: Removing unreachable block (ram,0x0806effe) */

void aux_0806ed1e(undefined1 *param_1)

{
  int unaff_r4;
  undefined1 unaff_r7;
  
  *param_1 = unaff_r7;
  *(undefined1 *)((unaff_r4 >> 0x16) + (unaff_r4 >> 0x1f)) = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* input 0814316a function entry 08143144 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08143144(undefined4 param_1,int *param_2,int param_3)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uStack_18;
  uint auStack_14 [2];
  
  if ((param_2 == (int *)0x0) || (iVar6 = param_2[2], iVar6 + 0xc != param_3)) {
    func_0x081e7810(_DAT_0814334c,_DAT_08143348,1,param_2);
    return;
  }
  if (*param_2 != 0x23) {
LAB_081432ce:
    func_0x081e75f8(_DAT_0814334c,_DAT_08143370,3,*param_2,param_2[1],iVar6);
    if (param_2[2] == 0) {
      uVar5 = 0;
    }
    else if ((*param_2 == 1) && ((param_2[1] == 5 || (param_2[1] - 7U < 3)))) {
      auStack_14[0] = 0;
      func_0x081e7dd0(auStack_14,param_2 + 3,param_2[2]);
      param_2[2] = 0;
      uVar5 = auStack_14[0];
    }
    else {
      uVar5 = func_0x081e7ba0();
      if (uVar5 == 0) {
        return;
      }
      func_0x081e7dd0(uVar5,param_2 + 3,param_2[2]);
    }
    if ((*param_2 == 1) && (param_2[1] == 6)) {
      func_0x080d37dc(1,0);
    }
    uVar4 = 0;
    uVar10 = 0;
    iVar8 = param_2[2];
    uVar7 = 2;
    iVar6 = *param_2;
    iVar9 = param_2[1];
    goto LAB_0814320c;
  }
  switch(param_2[1]) {
  case 0:
    iVar6 = func_0x080c415c(uRam08143350);
    func_0x081430ee(0x23,0,uRam08143350,iVar6 + 1,1);
    uStack_18 = func_0x08143780();
    func_0x081430ee(1,0x65,&uStack_18,4,0);
    auStack_14[0] = func_0x081438d8();
    func_0x081430ee(1,0x66,auStack_14,4,0);
    func_0x081e75f8(_DAT_0814334c,uRam08143354,2,uStack_18,auStack_14[0]);
    func_0x0814d234();
    break;
  default:
    goto LAB_081432ce;
  case 10:
    func_0x081e75f8(_DAT_0814334c,uRam08143358,1,(char)param_2[3]);
    func_0x0814bbd0((char)param_2[3]);
    break;
  case 0xb:
    uVar10 = 0x32;
    iVar8 = 0;
    uVar5 = (uint)*(byte *)(param_2 + 3);
    iVar6 = 1;
    iVar9 = 0x95;
    uVar7 = 3;
    uVar4 = 1;
    goto LAB_0814320c;
  case 0xc:
    func_0x081e75f8(_DAT_0814334c,uRam0814335c,0);
    func_0x080f8764(param_2 + 3,param_2[2]);
    break;
  case 0xd:
    if (2 < *(byte *)(param_2 + 3)) {
      return;
    }
    if (*(byte *)(param_2 + 3) != 2) {
      func_0x08145880();
    }
    uVar4 = 0;
    uVar10 = 100;
    uVar5 = 0;
    iVar8 = 0;
    iVar9 = 0xb0;
    iVar6 = 1;
    uVar7 = 4;
LAB_0814320c:
    func_0x08133f84(uVar4,uVar7,iVar6,iVar9,uVar5,iVar8,0,uVar10);
    break;
  case 0xe:
    func_0x080f9020(param_2 + 3);
    break;
  case 0x11:
    func_0x081e75f8(_DAT_0814334c,uRam08143360,1,iVar6);
    iVar6 = param_2[2];
    if (iVar6 == 3) {
      func_0x080dce98(0xf603,param_2 + 3);
      uVar1 = *(undefined1 *)((int)param_2 + 0xe);
      uVar3 = *(undefined1 *)((int)param_2 + 0xd);
      uVar2 = (undefined1)param_2[3];
      uVar4 = uRam0814336c;
    }
    else {
      if (iVar6 != 6) {
        if (iVar6 != 2) {
          return;
        }
        func_0x080dce98(0xf602,param_2 + 3);
        func_0x081e75f8(_DAT_0814334c,uRam08143364,2,(char)param_2[3],
                        *(undefined1 *)((int)param_2 + 0xd));
        return;
      }
      func_0x080dce98(0xf66c,param_2 + 3);
      uVar1 = *(undefined1 *)((int)param_2 + 0x11);
      uVar3 = (undefined1)param_2[4];
      uVar2 = *(undefined1 *)((int)param_2 + 0xf);
      uVar4 = uRam08143368;
    }
    func_0x081e75f8(_DAT_0814334c,uVar4,3,uVar2,uVar3,uVar1);
  }
  return;
}


/* input 08143176 function entry 08143144 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08143144(undefined4 param_1,int *param_2,int param_3)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uStack_18;
  uint auStack_14 [2];
  
  if ((param_2 == (int *)0x0) || (iVar6 = param_2[2], iVar6 + 0xc != param_3)) {
    func_0x081e7810(_DAT_0814334c,_DAT_08143348,1,param_2);
    return;
  }
  if (*param_2 != 0x23) {
LAB_081432ce:
    func_0x081e75f8(_DAT_0814334c,_DAT_08143370,3,*param_2,param_2[1],iVar6);
    if (param_2[2] == 0) {
      uVar5 = 0;
    }
    else if ((*param_2 == 1) && ((param_2[1] == 5 || (param_2[1] - 7U < 3)))) {
      auStack_14[0] = 0;
      func_0x081e7dd0(auStack_14,param_2 + 3,param_2[2]);
      param_2[2] = 0;
      uVar5 = auStack_14[0];
    }
    else {
      uVar5 = func_0x081e7ba0();
      if (uVar5 == 0) {
        return;
      }
      func_0x081e7dd0(uVar5,param_2 + 3,param_2[2]);
    }
    if ((*param_2 == 1) && (param_2[1] == 6)) {
      func_0x080d37dc(1,0);
    }
    uVar4 = 0;
    uVar10 = 0;
    iVar8 = param_2[2];
    uVar7 = 2;
    iVar6 = *param_2;
    iVar9 = param_2[1];
    goto LAB_0814320c;
  }
  switch(param_2[1]) {
  case 0:
    iVar6 = func_0x080c415c(uRam08143350);
    func_0x081430ee(0x23,0,uRam08143350,iVar6 + 1,1);
    uStack_18 = func_0x08143780();
    func_0x081430ee(1,0x65,&uStack_18,4,0);
    auStack_14[0] = func_0x081438d8();
    func_0x081430ee(1,0x66,auStack_14,4,0);
    func_0x081e75f8(_DAT_0814334c,uRam08143354,2,uStack_18,auStack_14[0]);
    func_0x0814d234();
    break;
  default:
    goto LAB_081432ce;
  case 10:
    func_0x081e75f8(_DAT_0814334c,uRam08143358,1,(char)param_2[3]);
    func_0x0814bbd0((char)param_2[3]);
    break;
  case 0xb:
    uVar10 = 0x32;
    iVar8 = 0;
    uVar5 = (uint)*(byte *)(param_2 + 3);
    iVar6 = 1;
    iVar9 = 0x95;
    uVar7 = 3;
    uVar4 = 1;
    goto LAB_0814320c;
  case 0xc:
    func_0x081e75f8(_DAT_0814334c,uRam0814335c,0);
    func_0x080f8764(param_2 + 3,param_2[2]);
    break;
  case 0xd:
    if (2 < *(byte *)(param_2 + 3)) {
      return;
    }
    if (*(byte *)(param_2 + 3) != 2) {
      func_0x08145880();
    }
    uVar4 = 0;
    uVar10 = 100;
    uVar5 = 0;
    iVar8 = 0;
    iVar9 = 0xb0;
    iVar6 = 1;
    uVar7 = 4;
LAB_0814320c:
    func_0x08133f84(uVar4,uVar7,iVar6,iVar9,uVar5,iVar8,0,uVar10);
    break;
  case 0xe:
    func_0x080f9020(param_2 + 3);
    break;
  case 0x11:
    func_0x081e75f8(_DAT_0814334c,uRam08143360,1,iVar6);
    iVar6 = param_2[2];
    if (iVar6 == 3) {
      func_0x080dce98(0xf603,param_2 + 3);
      uVar1 = *(undefined1 *)((int)param_2 + 0xe);
      uVar3 = *(undefined1 *)((int)param_2 + 0xd);
      uVar2 = (undefined1)param_2[3];
      uVar4 = uRam0814336c;
    }
    else {
      if (iVar6 != 6) {
        if (iVar6 != 2) {
          return;
        }
        func_0x080dce98(0xf602,param_2 + 3);
        func_0x081e75f8(_DAT_0814334c,uRam08143364,2,(char)param_2[3],
                        *(undefined1 *)((int)param_2 + 0xd));
        return;
      }
      func_0x080dce98(0xf66c,param_2 + 3);
      uVar1 = *(undefined1 *)((int)param_2 + 0x11);
      uVar3 = (undefined1)param_2[4];
      uVar2 = *(undefined1 *)((int)param_2 + 0xf);
      uVar4 = uRam08143368;
    }
    func_0x081e75f8(_DAT_0814334c,uVar4,3,uVar2,uVar3,uVar1);
  }
  return;
}


/* input 081421e8 function entry 08141dfc (created) */

undefined4 aux_08141dfc(int *param_1,undefined4 param_2,int param_3,ushort *param_4)

{
  char cVar1;
  ushort uVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  uint uVar9;
  ushort *puVar10;
  int iVar11;
  bool bVar12;
  undefined1 uStack_22;
  undefined1 uStack_21;
  undefined4 uStack_20;
  undefined2 uStack_1c;
  undefined1 uStack_1a;
  
  uVar3 = uRam08142224;
  uVar5 = uRam0814221c;
  iVar11 = iRam08142110;
  switch(param_2) {
  case 0:
    if (param_3 != 0) {
      return 1;
    }
    *param_1 = iRam08142110;
    func_0x08152250(iVar11,0,7);
    iVar11 = *param_1;
    *(undefined1 *)(iVar11 + 5) = 0;
    *(undefined1 *)(iVar11 + 6) = 0;
    func_0x08144a24();
    func_0x081405fc(1,uRam08142114);
    return 1;
  case 1:
    if (param_3 == 0x93) {
      uVar2 = *param_4;
      *pcRam08142228 = (char)uVar2;
      func_0x08127984(1,'\x14' - (char)uVar2);
    }
    else if (param_3 == 0xbe) {
      *pcRam0814222c = (char)*param_4;
      func_0x081e75f8(uRam0814221c,uRam08142230,1);
    }
    break;
  case 2:
    iVar11 = *param_1;
    func_0x081435c0(&uStack_22,&uStack_21);
    if (param_4 == (ushort *)0x0) {
      uVar9 = func_0x08144cf0(uStack_22,uStack_21);
    }
    else {
      uVar9 = (uint)*param_4;
    }
    if (uVar9 == 0x23) {
code_r0x08141ed6:
      bVar12 = uVar9 != 0x23;
      func_0x081e75f8(uRam08142118,uRam0814211c,1,bVar12);
      iVar7 = func_0x081425d0(bVar12);
      if (iVar7 == 0) {
        return 1;
      }
      *(bool *)(iVar11 + 4) = bVar12;
      if (uVar9 != 0x23) {
        func_0x08133eb8(0,uRam08142120,5,iVar11,0);
        return 1;
      }
      func_0x08133f84(0,4,1,0xf,0,0,0,0);
      return 1;
    }
    if (uVar9 < 0x24) {
      if (0x21 < uVar9) {
        if (uVar9 != 0x22) {
          return 0;
        }
        func_0x081459ba();
        return 1;
      }
      if (0x1f < uVar9) goto code_r0x08141ed6;
      if (1 < (uVar9 - 10 & 0xffff)) {
        return 0;
      }
      iVar11 = func_0x08142620();
      if (iVar11 == 0) {
        return 0;
      }
      func_0x081e75f8(uRam08142118,uRam08142128,0);
      func_0x08113194();
      iVar11 = func_0x08115678();
      if ((iVar11 != 0xffff) &&
         ((iVar7 = func_0x08148638(), iVar7 != 0 || (iVar7 = func_0x0814863e(iVar11), iVar7 != 0))))
      {
        uStack_20 = uRam0814212c;
        func_0x08148644(iVar11,uVar9 != 10,&uStack_20,4);
        return 1;
      }
      func_0x081e75f8(uRam08142118,uRam08142130,1,iVar11);
      puVar8 = (undefined4 *)0x0;
      uVar5 = uRam08142134;
      if (uVar9 != 10) {
        uVar5 = uRam08142138;
      }
code_r0x08141f3e:
      func_0x08106378(uVar5,puVar8);
      return 1;
    }
    if (uVar9 != 0x3e) {
      if (0x3e < uVar9) {
        if (1 < (uVar9 - 0x212 & 0xffff)) {
          return 0;
        }
        piVar4 = (int *)func_0x08144a04();
        iVar11 = *piVar4;
        if (uVar9 == 0x212) {
          iVar7 = iVar11 + 3;
        }
        else {
          iVar7 = iVar11 + -3;
        }
        if (0x17 < iVar7) {
          iVar7 = 0x18;
        }
        if (iVar7 < -100) {
          iVar7 = -100;
        }
        if (iVar11 == iVar7) {
          func_0x081459cc();
          return 1;
        }
        uVar5 = func_0x08144a1e(iVar7);
        func_0x081e75f8(uRam08142118,uRam0814213c,3,iVar11,iVar7,uVar5);
        return 1;
      }
      if (uVar9 != 0x34) {
        return 0;
      }
      uStack_20 = 0;
      uStack_1c = 0;
      uStack_1a = 1;
      iVar11 = func_0x081422fc(&uStack_20);
      func_0x081459c0();
      uVar5 = uRam08142124;
      if (iVar11 == 0) {
        puVar8 = (undefined4 *)0x0;
      }
      else {
        puVar8 = &uStack_20;
      }
      goto code_r0x08141f3e;
    }
    if (*(short *)(iVar11 + 2) == 0x400) {
      return 0;
    }
    uVar9 = func_0x08113194();
    if (2 < uVar9) {
      return 0;
    }
    iVar7 = func_0x0814a31c(1);
    if (iVar7 == 0xffff) {
      return 0;
    }
    iVar6 = func_0x0814863e();
    if (iVar6 == 0) {
      return 0;
    }
    *(byte *)(iVar11 + 6) = *(byte *)(iVar11 + 6) ^ 1;
    iVar6 = func_0x081ded28();
    if (*(byte *)(iVar11 + 6) == 0) {
      if (iVar6 != 0) goto code_r0x08142018;
    }
    else if (iVar6 != 1) goto code_r0x08142018;
    *(byte *)(iVar11 + 6) = *(byte *)(iVar11 + 6) ^ 1;
code_r0x08142018:
    uStack_20 = CONCAT31(uStack_20._1_3_,*(undefined1 *)(iVar11 + 6));
    func_0x081e75f8(uRam08142118,uRam08142140,2,*(undefined1 *)(iVar11 + 6),iVar6);
    func_0x08148644(iVar7,4,&uStack_20,1);
    return 0;
  case 4:
    if ((param_3 == 0) && (param_4 != (ushort *)0x0)) {
      func_0x081424a4(param_4);
      return 0;
    }
    break;
  case 6:
    iVar11 = *param_1;
    if (param_3 == iRam08142144) {
      func_0x081e75f8(uRam08142118,uRam08142154,2,*(undefined1 *)(iVar11 + 4),(char)param_4[3]);
      cVar1 = (char)param_4[3];
      if (*(char *)(iVar11 + 4) != cVar1) {
        *(char *)(iVar11 + 4) = cVar1;
        if (cVar1 == '\0') {
          func_0x08133f84(0,4,1,0xf,0,0,0,0);
          return 0;
        }
        func_0x08133eb8(0,uRam08142120,5,iVar11,0);
        return 0;
      }
    }
    else if (param_3 == iRam08142144 + 2) {
      if (param_4 != (ushort *)0x0) {
        func_0x081e75f8(uRam0814221c,uRam08142218,1,(char)param_4[3]);
        iVar7 = func_0x08142620();
        if (iVar7 == 0) {
          *(undefined1 *)(iVar11 + 6) = 0;
          func_0x0811a5d4(1,0);
          func_0x08107738(1,*(undefined1 *)(iVar11 + 6));
          return 0;
        }
      }
    }
    else if ((param_3 == iRam08142148) && (param_4 != (ushort *)0x0)) {
      func_0x081e75f8(uRam08142118,uRam0814214c,2,*param_4,param_4[1]);
      puVar10 = (ushort *)*param_1;
      if (puVar10 != (ushort *)0x0) {
        *puVar10 = *param_4;
        puVar10[1] = param_4[1];
        iVar11 = func_0x08142304();
        iVar7 = func_0x08142304(puVar10[1]);
        if (((iVar11 == 0x20) && (iVar7 != 0x20)) && (*(char *)((int)puVar10 + 5) == '\0')) {
          *(undefined1 *)((int)puVar10 + 5) = 1;
          func_0x08133eb8(0,uRam08142150,5,puVar10,0);
        }
        if (((puVar10[1] == 0x40) || (puVar10[1] == 4)) &&
           (iVar11 = func_0x08144a04(), *(char *)(iVar11 + 4) != '\0')) {
          func_0x081430ee(1,0x8b,0,0,0);
          return 0;
        }
      }
    }
    break;
  case 7:
    if (((param_3 == iRam08142220) && (param_4 != (ushort *)0x0)) && (*param_1 != 0)) {
      if ((*(uint *)(param_4 + 4) & 2) == 0) {
        if ((int)(*(uint *)(param_4 + 6) << 0x1e) < 0) {
          func_0x08131cd0(0);
          func_0x081424a4();
        }
      }
      else if ((*(uint *)(param_4 + 6) & 2) == 0) {
        *(undefined1 *)(*param_1 + 4) = 0;
        func_0x081e75f8(uVar5,uVar3,0);
        return 0;
      }
    }
  }
  return 0;
}


/* input 081421fa function entry 08141dfc (created) */

undefined4 aux_08141dfc(int *param_1,undefined4 param_2,int param_3,ushort *param_4)

{
  char cVar1;
  ushort uVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  undefined4 *puVar8;
  uint uVar9;
  ushort *puVar10;
  int iVar11;
  bool bVar12;
  undefined1 uStack_22;
  undefined1 uStack_21;
  undefined4 uStack_20;
  undefined2 uStack_1c;
  undefined1 uStack_1a;
  
  uVar3 = uRam08142224;
  uVar5 = uRam0814221c;
  iVar11 = iRam08142110;
  switch(param_2) {
  case 0:
    if (param_3 != 0) {
      return 1;
    }
    *param_1 = iRam08142110;
    func_0x08152250(iVar11,0,7);
    iVar11 = *param_1;
    *(undefined1 *)(iVar11 + 5) = 0;
    *(undefined1 *)(iVar11 + 6) = 0;
    func_0x08144a24();
    func_0x081405fc(1,uRam08142114);
    return 1;
  case 1:
    if (param_3 == 0x93) {
      uVar2 = *param_4;
      *pcRam08142228 = (char)uVar2;
      func_0x08127984(1,'\x14' - (char)uVar2);
    }
    else if (param_3 == 0xbe) {
      *pcRam0814222c = (char)*param_4;
      func_0x081e75f8(uRam0814221c,uRam08142230,1);
    }
    break;
  case 2:
    iVar11 = *param_1;
    func_0x081435c0(&uStack_22,&uStack_21);
    if (param_4 == (ushort *)0x0) {
      uVar9 = func_0x08144cf0(uStack_22,uStack_21);
    }
    else {
      uVar9 = (uint)*param_4;
    }
    if (uVar9 == 0x23) {
code_r0x08141ed6:
      bVar12 = uVar9 != 0x23;
      func_0x081e75f8(uRam08142118,uRam0814211c,1,bVar12);
      iVar7 = func_0x081425d0(bVar12);
      if (iVar7 == 0) {
        return 1;
      }
      *(bool *)(iVar11 + 4) = bVar12;
      if (uVar9 != 0x23) {
        func_0x08133eb8(0,uRam08142120,5,iVar11,0);
        return 1;
      }
      func_0x08133f84(0,4,1,0xf,0,0,0,0);
      return 1;
    }
    if (uVar9 < 0x24) {
      if (0x21 < uVar9) {
        if (uVar9 != 0x22) {
          return 0;
        }
        func_0x081459ba();
        return 1;
      }
      if (0x1f < uVar9) goto code_r0x08141ed6;
      if (1 < (uVar9 - 10 & 0xffff)) {
        return 0;
      }
      iVar11 = func_0x08142620();
      if (iVar11 == 0) {
        return 0;
      }
      func_0x081e75f8(uRam08142118,uRam08142128,0);
      func_0x08113194();
      iVar11 = func_0x08115678();
      if ((iVar11 != 0xffff) &&
         ((iVar7 = func_0x08148638(), iVar7 != 0 || (iVar7 = func_0x0814863e(iVar11), iVar7 != 0))))
      {
        uStack_20 = uRam0814212c;
        func_0x08148644(iVar11,uVar9 != 10,&uStack_20,4);
        return 1;
      }
      func_0x081e75f8(uRam08142118,uRam08142130,1,iVar11);
      puVar8 = (undefined4 *)0x0;
      uVar5 = uRam08142134;
      if (uVar9 != 10) {
        uVar5 = uRam08142138;
      }
code_r0x08141f3e:
      func_0x08106378(uVar5,puVar8);
      return 1;
    }
    if (uVar9 != 0x3e) {
      if (0x3e < uVar9) {
        if (1 < (uVar9 - 0x212 & 0xffff)) {
          return 0;
        }
        piVar4 = (int *)func_0x08144a04();
        iVar11 = *piVar4;
        if (uVar9 == 0x212) {
          iVar7 = iVar11 + 3;
        }
        else {
          iVar7 = iVar11 + -3;
        }
        if (0x17 < iVar7) {
          iVar7 = 0x18;
        }
        if (iVar7 < -100) {
          iVar7 = -100;
        }
        if (iVar11 == iVar7) {
          func_0x081459cc();
          return 1;
        }
        uVar5 = func_0x08144a1e(iVar7);
        func_0x081e75f8(uRam08142118,uRam0814213c,3,iVar11,iVar7,uVar5);
        return 1;
      }
      if (uVar9 != 0x34) {
        return 0;
      }
      uStack_20 = 0;
      uStack_1c = 0;
      uStack_1a = 1;
      iVar11 = func_0x081422fc(&uStack_20);
      func_0x081459c0();
      uVar5 = uRam08142124;
      if (iVar11 == 0) {
        puVar8 = (undefined4 *)0x0;
      }
      else {
        puVar8 = &uStack_20;
      }
      goto code_r0x08141f3e;
    }
    if (*(short *)(iVar11 + 2) == 0x400) {
      return 0;
    }
    uVar9 = func_0x08113194();
    if (2 < uVar9) {
      return 0;
    }
    iVar7 = func_0x0814a31c(1);
    if (iVar7 == 0xffff) {
      return 0;
    }
    iVar6 = func_0x0814863e();
    if (iVar6 == 0) {
      return 0;
    }
    *(byte *)(iVar11 + 6) = *(byte *)(iVar11 + 6) ^ 1;
    iVar6 = func_0x081ded28();
    if (*(byte *)(iVar11 + 6) == 0) {
      if (iVar6 != 0) goto code_r0x08142018;
    }
    else if (iVar6 != 1) goto code_r0x08142018;
    *(byte *)(iVar11 + 6) = *(byte *)(iVar11 + 6) ^ 1;
code_r0x08142018:
    uStack_20 = CONCAT31(uStack_20._1_3_,*(undefined1 *)(iVar11 + 6));
    func_0x081e75f8(uRam08142118,uRam08142140,2,*(undefined1 *)(iVar11 + 6),iVar6);
    func_0x08148644(iVar7,4,&uStack_20,1);
    return 0;
  case 4:
    if ((param_3 == 0) && (param_4 != (ushort *)0x0)) {
      func_0x081424a4(param_4);
      return 0;
    }
    break;
  case 6:
    iVar11 = *param_1;
    if (param_3 == iRam08142144) {
      func_0x081e75f8(uRam08142118,uRam08142154,2,*(undefined1 *)(iVar11 + 4),(char)param_4[3]);
      cVar1 = (char)param_4[3];
      if (*(char *)(iVar11 + 4) != cVar1) {
        *(char *)(iVar11 + 4) = cVar1;
        if (cVar1 == '\0') {
          func_0x08133f84(0,4,1,0xf,0,0,0,0);
          return 0;
        }
        func_0x08133eb8(0,uRam08142120,5,iVar11,0);
        return 0;
      }
    }
    else if (param_3 == iRam08142144 + 2) {
      if (param_4 != (ushort *)0x0) {
        func_0x081e75f8(uRam0814221c,uRam08142218,1,(char)param_4[3]);
        iVar7 = func_0x08142620();
        if (iVar7 == 0) {
          *(undefined1 *)(iVar11 + 6) = 0;
          func_0x0811a5d4(1,0);
          func_0x08107738(1,*(undefined1 *)(iVar11 + 6));
          return 0;
        }
      }
    }
    else if ((param_3 == iRam08142148) && (param_4 != (ushort *)0x0)) {
      func_0x081e75f8(uRam08142118,uRam0814214c,2,*param_4,param_4[1]);
      puVar10 = (ushort *)*param_1;
      if (puVar10 != (ushort *)0x0) {
        *puVar10 = *param_4;
        puVar10[1] = param_4[1];
        iVar11 = func_0x08142304();
        iVar7 = func_0x08142304(puVar10[1]);
        if (((iVar11 == 0x20) && (iVar7 != 0x20)) && (*(char *)((int)puVar10 + 5) == '\0')) {
          *(undefined1 *)((int)puVar10 + 5) = 1;
          func_0x08133eb8(0,uRam08142150,5,puVar10,0);
        }
        if (((puVar10[1] == 0x40) || (puVar10[1] == 4)) &&
           (iVar11 = func_0x08144a04(), *(char *)(iVar11 + 4) != '\0')) {
          func_0x081430ee(1,0x8b,0,0,0);
          return 0;
        }
      }
    }
    break;
  case 7:
    if (((param_3 == iRam08142220) && (param_4 != (ushort *)0x0)) && (*param_1 != 0)) {
      if ((*(uint *)(param_4 + 4) & 2) == 0) {
        if ((int)(*(uint *)(param_4 + 6) << 0x1e) < 0) {
          func_0x08131cd0(0);
          func_0x081424a4();
        }
      }
      else if ((*(uint *)(param_4 + 6) & 2) == 0) {
        *(undefined1 *)(*param_1 + 4) = 0;
        func_0x081e75f8(uVar5,uVar3,0);
        return 0;
      }
    }
  }
  return 0;
}

