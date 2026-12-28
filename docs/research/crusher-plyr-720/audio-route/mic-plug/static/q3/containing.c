/* Functions containing given addresses. */

/* input 08245d70 function entry 08245cd0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08245cd0(int *param_1)

{
  uint uVar1;
  uint uVar2;
  undefined1 auStack_418 [1024];
  undefined2 uStack_18;
  undefined4 uStack_14;
  
  func_0x082528d0(auStack_418,0,0x408);
  func_0x082eb594(param_1[2] + 1 + *param_1,_DAT_08245d48);
  uVar1 = func_0x082ea500();
  func_0x082eb594(0,_DAT_08245d48);
  uVar2 = func_0x082ea500();
  func_0x082ee038(_DAT_08245d50,_DAT_08245d4c,2,uVar1,uVar2);
  func_0x08247856(*_DAT_08245d54,uVar1 & 0xff);
  func_0x08247856(*_DAT_08245d58,uVar2 & 0xff);
  uStack_14 = 0x40;
  uStack_18 = func_0x081a61a8(auStack_418);
  func_0x081d27e8(auStack_418);
  return 0;
}


/* input 08245e6c function entry 08245e10 (created) */

void aux_08245e10(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uStack_1c;
  undefined1 auStack_18 [8];
  
  aux_08247848();
  if (param_4 == 0) {
    iVar1 = func_0x0821e5e0();
    if (iVar1 == param_2) goto LAB_08243bac;
    iVar1 = func_0x0821e5e0();
  }
  else {
    iVar1 = func_0x0821e5ec();
    if (iVar1 == param_2) goto LAB_08243bac;
    iVar1 = func_0x0821e5ec();
  }
  if (iVar1 != param_3) {
    return;
  }
LAB_08243bac:
  func_0x082528d0(auStack_18,0,0x10);
  uStack_1c = 10;
  func_0x082439a4(&uStack_1c,0);
  return;
}


/* input 08245e8e function entry 08245e80 (created) */

/* WARNING: Possible PIC construction at 0x08245e9c: Changing call to branch */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08245e80(void)

{
  undefined4 uVar1;
  undefined4 in_r3;
  undefined4 uStack_10;
  
  uStack_10 = in_r3;
  if ((*(char *)(_DAT_08245eb4 + 2) == '\0') || (*_DAT_08245eb8 != '\0')) {
    *_DAT_08245eb8 = '\x01';
    uVar1 = _DAT_08245ec8;
  }
  else {
    func_0x08247898(*_DAT_08245ebc);
    uVar1 = _DAT_08245ec0;
    register0x00000054 = (BADSPACEBASE *)&uStack_10;
  }
  *(undefined4 *)((int)register0x00000054 + -4) = _DAT_08245ec4;
                    /* WARNING: Could not recover jumptable at 0x082ee040. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_082ee044)(*(undefined4 *)((int)register0x00000054 + -4),uVar1,0);
  return;
}


/* input 08245eda function entry 08245ecc (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08245ecc(void)

{
  char *pcVar1;
  
  pcVar1 = _DAT_08245ef4;
  if ((*_DAT_08245ef4 != '\0') && (*(char *)(_DAT_08245ef8 + 2) != '\0')) {
    aux_08247842(*_DAT_08245efc);
    func_0x082ee038(_DAT_08245f04,_DAT_08245f00,0);
  }
  *pcVar1 = '\0';
  return;
}


/* input 082460c6 function entry 08245ffc (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08245ffc(undefined4 param_1,uint param_2,uint param_3,ushort *param_4)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined4 *puVar4;
  char *pcVar5;
  undefined1 *puVar6;
  char *pcVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  undefined1 *puVar11;
  int iVar12;
  undefined4 uVar13;
  uint uVar14;
  undefined4 uVar15;
  byte *pbVar16;
  int iVar17;
  uint uVar18;
  undefined4 uVar19;
  char *pcVar20;
  bool bVar21;
  uint in_fpscr;
  float extraout_s11;
  float extraout_s12;
  float fVar22;
  float fVar23;
  float extraout_s15;
  undefined4 uVar24;
  undefined1 uStack_44;
  undefined1 uStack_3e;
  undefined1 uStack_3d;
  uint uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined2 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  pcVar8 = _DAT_082468dc;
  pcVar7 = _DAT_082468d8;
  iVar10 = _DAT_082468d4;
  pcVar5 = pcRam0824636c;
  pcVar20 = pcRam08246310;
  if (param_2 < 4) {
    switch(param_2) {
    case 0:
      if (param_3 != 0) {
        return 1;
      }
      *pcRam08246310 = '\0';
      iVar10 = func_0x08240d3c();
      if (iVar10 == 1) {
        *pcVar20 = '\x01';
      }
      uVar13 = func_0x081d2660(uRam08246314,1);
      func_0x082ee038(uRam0824631c,uRam08246318,1,uVar13);
      func_0x082528d0(&uStack_3c,0,0x24);
      uStack_38 = uRam08246320;
      uStack_34 = 0;
      uStack_30 = 0;
      uStack_1c = 0;
      uStack_2c = uRam08246324;
      uStack_28 = 0x100;
      uStack_24 = 0xd;
      uStack_20 = uRam08246328;
      uStack_3c._0_1_ = 2;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam0824632c = uVar13;
      func_0x0824783c();
      uStack_3c._0_1_ = 3;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam08246330 = uVar13;
      func_0x0824783c();
      *puRam08246334 = 0xd;
      uStack_24 = 2;
      *puRam08246338 = 0xd;
      uStack_3c = CONCAT31(uStack_3c._1_3_,4);
      uStack_28 = 1;
      uStack_20 = uRam0824633c;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam08246340 = uVar13;
      func_0x0824783c();
      uVar13 = func_0x081d2660(uRam08246344,1);
      func_0x082ee038(uRam0824631c,uRam08246348,1,uVar13);
      pbVar16 = pbRam0824634c;
      uStack_3c = 1;
      iVar10 = func_0x081c62f8(0xf601,pbRam0824634c,&uStack_3c);
      if (iVar10 != 0) {
        *pbVar16 = 10;
      }
      func_0x082ee038(uRam0824631c,uRam08246350,0);
      return 1;
    case 1:
      if (param_3 == 0x4c) {
        bVar3 = (byte)*param_4;
        pbVar16 = pbRam0824634c;
        goto code_r0x08246252;
      }
      if (param_3 < 0x4d) {
        if (param_3 != 0x29) {
          if (param_3 == 0x40) {
            if (pcRam08246368[2] == '\0') {
              return 0;
            }
            uVar13 = *puRam08246340;
            aux_08247848(uVar13,0);
            aux_0824786e(uVar13);
            aux_08247842(uVar13);
            aux_08247848(uVar13,*puRam08246338,*puRam08246334);
            return 0;
          }
          if (param_3 != 0x13) {
            return 0;
          }
          uVar18 = func_0x08241e60();
          func_0x082ee038(uRam0824631c,uRam08246354,0);
          if (2 < uVar18) {
            return 0;
          }
          func_0x081d0c30();
          return 0;
        }
        func_0x082ee038(uRam0824631c,uRam08246364,0);
        aux_0824786e(*puRam0824632c);
        uVar13 = *puRam08246330;
        goto LAB_082461b0;
      }
      if (param_3 != 99) {
        if (param_3 == 0x94) {
          uVar18 = (uint)(param_4 != (ushort *)0x0);
          pcVar20 = pcRam08246368;
          for (iVar10 = 0; uVar13 = uRam08246378, iVar10 != 3; iVar10 = iVar10 + 1) {
            if (*pcVar20 != '\0') {
              func_0x08245e58(iVar10);
              if (param_4 == (ushort *)0x0) {
                aux_0824786e();
              }
              else {
                aux_08247842();
              }
            }
            pcVar20 = pcVar20 + 1;
          }
        }
        else {
          if (param_3 != 0x4d) {
            return 0;
          }
          uVar1 = *param_4;
          uVar13 = func_0x0821e5e0();
          puVar4 = puRam08246340;
          fVar22 = (float)VectorSignedToFloat((uint)(byte)uVar1,(byte)(in_fpscr >> 0x16) & 3);
          fVar23 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
          uVar18 = VectorFloatToUnsigned((fVar23 * fVar22) / fRam08246358 + fRam0824635c,3);
          uStack_44 = (undefined1)uVar18;
          uVar18 = uVar18 & 0xff;
          *puRam08246338 = uStack_44;
          *puRam08246334 = uStack_44;
          aux_08245e10(*puVar4,uVar18,uVar18,0);
          uVar13 = uRam08246360;
        }
        goto code_r0x0824626e;
      }
      bVar21 = param_4 != (ushort *)0x0;
      if (bVar21 == (bool)*pcRam0824636c) {
        return 0;
      }
      func_0x082ee038(uRam0824631c,uRam08246370,2,*pcRam0824636c,bVar21);
      *pcVar5 = bVar21;
      pcVar20 = pcRam08246368;
      for (iVar10 = 0; iVar10 != 3; iVar10 = iVar10 + 1) {
        if (*pcVar20 != '\0') {
          func_0x08245e58(iVar10);
          if (param_4 == (ushort *)0x0) {
            aux_0824786e();
          }
          else {
            aux_08247842();
          }
        }
        pcVar20 = pcVar20 + 1;
      }
      if (*pcRam08246374 == '\0') {
        return 0;
      }
      uVar13 = 0x28;
      uVar15 = 1;
      uVar19 = 4;
      uVar24 = 0;
      break;
    case 2:
      if (*pcRam08246310 != '\0') {
        return 0;
      }
      if (*pcRam08246374 == '\0') {
        return 0;
      }
      if (param_4 == (ushort *)0x0) {
        func_0x0823e980(&uStack_3d,&uStack_3c);
        uVar18 = func_0x08241d04(uStack_3d,uStack_3c & 0xff,0x10);
      }
      else {
        uVar18 = (uint)*param_4;
      }
      if ((uVar18 == 0x53) || (uVar18 == 0x55)) {
code_r0x0824637c:
        if ((uVar18 - 0x53 & 0xffff) < 9) {
          switch(uVar18 - 0x53) {
          case 0:
          case 2:
            goto code_r0x082463b8;
          default:
            return 0;
          case 7:
            func_0x081d0c7c();
            return 1;
          case 8:
            func_0x081d0cc8();
            return 1;
          }
        }
        return 0;
      }
      if (*pcRam0824636c == '\0') {
        return 0;
      }
      if (0xb < uVar18) goto code_r0x0824637c;
      if (uVar18 < 10) {
        return 0;
      }
      if ((((*pcRam08246368 == '\0') && (pcRam08246368[1] == '\0')) && (pcRam08246368[2] == '\0'))
         && (iVar10 = func_0x0823e328(), iVar10 == 0x18)) {
        return 0;
      }
      iVar10 = func_0x08245f50();
      if ((iVar10 == 0) && (uVar18 == 10)) {
        func_0x081d0b48(1);
      }
      else {
        iVar10 = func_0x08245f9c();
        if ((iVar10 == 0) && (uVar18 == 0xb)) {
          func_0x081d0bbc(1);
        }
      }
      uVar15 = 1;
      uVar24 = 400;
      uVar19 = 2;
      uVar13 = 0x97;
      bVar21 = false;
      break;
    case 3:
      if (param_4 == (ushort *)0x0) {
        return 0;
      }
      uVar1 = *param_4;
      func_0x0823e9a8(&uStack_3e,&uStack_3d,&uStack_3c,param_3);
      if (uVar1 == 0x210) {
        if (*pbRam082466e4 < uStack_3c) {
          return 0;
        }
        uStack_3c = *pbRam082466e4 - uStack_3c;
      }
      else {
        if (uVar1 < 0x211) {
          if (uVar1 == 10) {
            func_0x081d0b48(uStack_3c & 0xff);
            uVar13 = uRam082466e8;
            uVar18 = uStack_3c;
          }
          else {
            if (uVar1 != 0xb) {
              return 0;
            }
            func_0x081d0bbc(uStack_3c & 0xff);
            uVar13 = uRam082466e0;
            uVar18 = uStack_3c;
          }
code_r0x0824626e:
          func_0x082ee038(uRam0824631c,uVar13,1,uVar18);
          return 0;
        }
        if (uVar1 != 0x211) {
          return 0;
        }
        uStack_3c = *pbRam082466e4 + uStack_3c;
        if (0x14 < uStack_3c) {
          return 0;
        }
      }
      bVar3 = (byte)uStack_3c;
      pbVar16 = pbRam082466e4;
code_r0x08246252:
      *pbVar16 = bVar3;
      func_0x08245f08();
      return 0;
    default:
      return 0;
    }
    goto code_r0x0824622c;
  }
  if (param_2 == 0x20) {
    if (param_3 == 3) {
      return 0;
    }
    if (param_3 == 2) {
      func_0x082ee038(_DAT_082468bc,_DAT_082468e0,4,param_4 != (ushort *)0x0,*_DAT_082468dc,
                      *(undefined1 *)(_DAT_082468d4 + 2),*_DAT_082468d8);
      puVar4 = _DAT_082468e4;
      if (param_4 != (ushort *)0x0) {
        if (((*pcVar8 == '\0') && (*(char *)(iVar10 + 2) == '\0')) && (*pcVar7 != '\0')) {
          aux_08247842(*_DAT_082468e4);
          uVar19 = *puVar4;
          uVar13 = func_0x0824a7d4();
          func_0x08247862(uVar19,uVar13);
        }
        *(undefined1 *)(iVar10 + 2) = 1;
        return 0;
      }
      if (((*pcVar8 == '\0') && (*(char *)(iVar10 + 2) != '\0')) && (*pcVar7 != '\0')) {
        aux_0824786e(*_DAT_082468e4);
      }
      *(undefined1 *)(iVar10 + 2) = 0;
      return 0;
    }
    if (param_4 != (ushort *)0x0) {
      if (*(char *)(_DAT_082468d4 + param_3) != '\0') {
        return 0;
      }
      *(undefined1 *)(_DAT_082468d4 + param_3) = 1;
      if (*_DAT_082468d8 == '\0') {
        return 0;
      }
      func_0x08245e58(param_3);
      aux_08247842();
      return 0;
    }
    if (*(char *)(_DAT_082468d4 + param_3) == '\0') {
      return 0;
    }
    *(undefined1 *)(_DAT_082468d4 + param_3) = 0;
    if (*_DAT_082468d8 == '\0') {
      return 0;
    }
    uVar13 = func_0x08245e58(param_3);
LAB_082461b0:
    aux_0824786e(uVar13);
    return 0;
  }
  if (param_2 != 0x24) {
    return 0;
  }
  uVar2 = (undefined1)((uint)param_4 >> 0x10);
  switch(param_3) {
  case 0:
    func_0x08245d84(0);
  case 8:
    pcVar20 = pcRam082466ec;
    for (iVar10 = 0; iVar10 != 3; iVar10 = iVar10 + 1) {
      aux_082318d4(0x20,iVar10);
      if (*pcVar20 != '\0') {
        *pcVar20 = '\0';
        func_0x08245e58(iVar10);
        aux_0824786e();
      }
      pcVar20 = pcVar20 + 1;
    }
    if (param_3 == 8) {
      aux_082318d4(0x24,9);
code_r0x08246510:
      uVar24 = 100;
      uVar13 = 9;
code_r0x082467f4:
      bVar21 = false;
      uVar15 = 0x24;
code_r0x0824657e:
      uVar19 = 3;
code_r0x0824622c:
      aux_0823181c(0,uVar19,uVar15,uVar13,bVar21,0,0,uVar24);
    }
    break;
  case 1:
    func_0x08245d84(1);
    if (((uint)param_4 & 0xff) == 1) {
      uVar13 = 0;
      if (((uint)param_4 & 0xff00) != 0) {
        uVar13 = 1;
      }
    }
    else {
      uVar13 = 2;
    }
    aux_082318d4(0x20,uVar13);
    bVar21 = true;
    goto code_r0x0824657a;
  case 2:
    func_0x08245d84(1);
    if (((uint)param_4 & 0xff) == 1) {
      uVar13 = 0;
      if (((uint)param_4 & 0xff00) != 0) {
        uVar13 = 1;
      }
    }
    else {
      uVar13 = 2;
    }
    aux_082318d4(0x20,uVar13);
    bVar21 = false;
code_r0x0824657a:
    uVar24 = 100;
    uVar15 = 0x20;
    goto code_r0x0824657e;
  case 3:
    if (param_4 != (ushort *)0x0) {
      func_0x082ee038(uRam082466dc,uRam082466f0,4,(byte)*param_4,*(byte *)((int)param_4 + 1),
                      (byte)param_4[1],*(byte *)((int)param_4 + 3));
      if ((byte)*param_4 == 1) {
        func_0x0821e5ec();
        uVar13 = uRam082466f4;
        if (*(byte *)((int)param_4 + 1) != 1) {
          uVar13 = uRam082466f8;
        }
        func_0x082ee988(uVar13,param_4,0xc);
      }
      else {
        func_0x0821e5e0();
      }
      if ((byte)*param_4 == 1) {
        iVar10 = 0;
        if (*(byte *)((int)param_4 + 1) != 0) {
          iVar10 = 1;
        }
      }
      else {
        iVar10 = 2;
      }
      uVar13 = func_0x0821e5ec();
      fVar22 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
      if (iVar10 == 2) {
        uVar13 = func_0x0821e5e0();
        fVar22 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
      }
      fVar23 = (float)VectorSignedToFloat((uint)(byte)param_4[1],(byte)(in_fpscr >> 0x16) & 3);
      uVar18 = VectorFloatToUnsigned((fVar23 * fVar22) / fRam082466fc + fRam08246700,3);
      uVar13 = func_0x08245d5c((byte)*param_4,*(byte *)((int)param_4 + 1));
      uStack_44 = (undefined1)uVar18;
      fVar22 = (float)VectorSignedToFloat((uint)*(byte *)((int)param_4 + 3),
                                          (byte)(in_fpscr >> 0x16) & 3);
      uVar14 = VectorFloatToUnsigned((fVar22 * extraout_s15) / extraout_s11 + extraout_s12,3);
      aux_08245e10(uVar13,uVar18 & 0xff,uVar14 & 0xff,iVar10 != 2);
      puVar6 = puRam08246708;
      if ((byte)*param_4 != 1) {
        *puRam08246704 = uStack_44;
        *puVar6 = uStack_44;
        puVar11 = (undefined1 *)func_0x082ee408(1);
        *puVar11 = *puVar6;
        iVar10 = aux_0823181c(0,3,1,0xcc,puVar11,1,0,0);
        if (iVar10 != 0) {
          func_0x082ee4a8(puVar11);
        }
      }
    }
    break;
  case 4:
    uVar13 = func_0x08245d5c((uint)param_4 & 0xff,((uint)param_4 & 0xffff) >> 8);
    func_0x08247862(uVar13,((uint)param_4 & 0xffffff) >> 0x10);
    break;
  case 5:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    iVar12 = func_0x08240cd4(((uint)param_4 & 0xffffff) >> 0x10);
    iVar9 = iRam082468e8;
    iVar17 = *(int *)(iRam082468e8 + iVar10 * 4);
    if (iVar12 == iVar17) {
      return 0;
    }
    func_0x082ee038(_DAT_082468bc,uRam082468b8,3,iVar10,iVar12,iVar17);
    *(int *)(iVar9 + iVar10 * 4) = iVar12;
    goto code_r0x08246748;
  case 7:
    aux_082318d4(0x24,9);
    uVar13 = 9;
    uVar15 = 0x24;
    uVar19 = 3;
    uVar24 = 0;
    bVar21 = false;
    goto code_r0x0824622c;
  case 9:
    iVar10 = func_0x081cb370();
    func_0x082ee038(_DAT_082468bc,uRam082468d0,1,iVar10);
    if (iVar10 != 3) goto code_r0x08246510;
    uVar13 = 10;
    uVar24 = 0;
    goto code_r0x082467f4;
  case 10:
    func_0x08245d84(1);
    break;
  case 0xb:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    uVar14 = ((uint)param_4 & 0xffffff) >> 0x10;
    if (((uint)param_4 & 0xff0000) == 0) {
      return 0;
    }
    if (*(byte *)(iRam082468c0 + iVar10) == uVar14) {
      return 0;
    }
    *(undefined1 *)(iRam082468c0 + iVar10) = uVar2;
    uVar13 = uRam082468c4;
    goto code_r0x0824678e;
  case 0xc:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    uVar14 = ((uint)param_4 & 0xffffff) >> 0x10;
    if (((uint)param_4 & 0xff0000) == 0) {
      return 0;
    }
    if (*(byte *)(iRam082468c8 + iVar10) == uVar14) {
      return 0;
    }
    *(undefined1 *)(iRam082468c8 + iVar10) = uVar2;
    uVar13 = uRam082468cc;
code_r0x0824678e:
    func_0x082ee038(_DAT_082468bc,uVar13,2,iVar10,uVar14);
code_r0x08246748:
    uVar13 = func_0x08245d5c((uint)param_4 & 0xff,uVar18);
    func_0x08245db8(iVar10,uVar13);
  }
  return 0;
code_r0x082463b8:
  uVar18 = func_0x08241e60();
  iVar10 = func_0x0824787c();
  func_0x082ee038(uRam082466dc,uRam082466d8,2,uVar18,iVar10);
  if (3 < uVar18) {
    if (iVar10 == 0) {
      return 0;
    }
    if (uVar18 < 0x10) {
      return 0;
    }
  }
  func_0x081d0c30();
  return 1;
}


/* input 0824617e function entry 08245ffc (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08245ffc(undefined4 param_1,uint param_2,uint param_3,ushort *param_4)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined4 *puVar4;
  char *pcVar5;
  undefined1 *puVar6;
  char *pcVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  undefined1 *puVar11;
  int iVar12;
  undefined4 uVar13;
  uint uVar14;
  undefined4 uVar15;
  byte *pbVar16;
  int iVar17;
  uint uVar18;
  undefined4 uVar19;
  char *pcVar20;
  bool bVar21;
  uint in_fpscr;
  float extraout_s11;
  float extraout_s12;
  float fVar22;
  float fVar23;
  float extraout_s15;
  undefined4 uVar24;
  undefined1 uStack_44;
  undefined1 uStack_3e;
  undefined1 uStack_3d;
  uint uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined2 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  pcVar8 = _DAT_082468dc;
  pcVar7 = _DAT_082468d8;
  iVar10 = _DAT_082468d4;
  pcVar5 = pcRam0824636c;
  pcVar20 = pcRam08246310;
  if (param_2 < 4) {
    switch(param_2) {
    case 0:
      if (param_3 != 0) {
        return 1;
      }
      *pcRam08246310 = '\0';
      iVar10 = func_0x08240d3c();
      if (iVar10 == 1) {
        *pcVar20 = '\x01';
      }
      uVar13 = func_0x081d2660(uRam08246314,1);
      func_0x082ee038(uRam0824631c,uRam08246318,1,uVar13);
      func_0x082528d0(&uStack_3c,0,0x24);
      uStack_38 = uRam08246320;
      uStack_34 = 0;
      uStack_30 = 0;
      uStack_1c = 0;
      uStack_2c = uRam08246324;
      uStack_28 = 0x100;
      uStack_24 = 0xd;
      uStack_20 = uRam08246328;
      uStack_3c._0_1_ = 2;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam0824632c = uVar13;
      func_0x0824783c();
      uStack_3c._0_1_ = 3;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam08246330 = uVar13;
      func_0x0824783c();
      *puRam08246334 = 0xd;
      uStack_24 = 2;
      *puRam08246338 = 0xd;
      uStack_3c = CONCAT31(uStack_3c._1_3_,4);
      uStack_28 = 1;
      uStack_20 = uRam0824633c;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam08246340 = uVar13;
      func_0x0824783c();
      uVar13 = func_0x081d2660(uRam08246344,1);
      func_0x082ee038(uRam0824631c,uRam08246348,1,uVar13);
      pbVar16 = pbRam0824634c;
      uStack_3c = 1;
      iVar10 = func_0x081c62f8(0xf601,pbRam0824634c,&uStack_3c);
      if (iVar10 != 0) {
        *pbVar16 = 10;
      }
      func_0x082ee038(uRam0824631c,uRam08246350,0);
      return 1;
    case 1:
      if (param_3 == 0x4c) {
        bVar3 = (byte)*param_4;
        pbVar16 = pbRam0824634c;
        goto code_r0x08246252;
      }
      if (param_3 < 0x4d) {
        if (param_3 != 0x29) {
          if (param_3 == 0x40) {
            if (pcRam08246368[2] == '\0') {
              return 0;
            }
            uVar13 = *puRam08246340;
            aux_08247848(uVar13,0);
            aux_0824786e(uVar13);
            aux_08247842(uVar13);
            aux_08247848(uVar13,*puRam08246338,*puRam08246334);
            return 0;
          }
          if (param_3 != 0x13) {
            return 0;
          }
          uVar18 = func_0x08241e60();
          func_0x082ee038(uRam0824631c,uRam08246354,0);
          if (2 < uVar18) {
            return 0;
          }
          func_0x081d0c30();
          return 0;
        }
        func_0x082ee038(uRam0824631c,uRam08246364,0);
        aux_0824786e(*puRam0824632c);
        uVar13 = *puRam08246330;
        goto LAB_082461b0;
      }
      if (param_3 != 99) {
        if (param_3 == 0x94) {
          uVar18 = (uint)(param_4 != (ushort *)0x0);
          pcVar20 = pcRam08246368;
          for (iVar10 = 0; uVar13 = uRam08246378, iVar10 != 3; iVar10 = iVar10 + 1) {
            if (*pcVar20 != '\0') {
              func_0x08245e58(iVar10);
              if (param_4 == (ushort *)0x0) {
                aux_0824786e();
              }
              else {
                aux_08247842();
              }
            }
            pcVar20 = pcVar20 + 1;
          }
        }
        else {
          if (param_3 != 0x4d) {
            return 0;
          }
          uVar1 = *param_4;
          uVar13 = func_0x0821e5e0();
          puVar4 = puRam08246340;
          fVar22 = (float)VectorSignedToFloat((uint)(byte)uVar1,(byte)(in_fpscr >> 0x16) & 3);
          fVar23 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
          uVar18 = VectorFloatToUnsigned((fVar23 * fVar22) / fRam08246358 + fRam0824635c,3);
          uStack_44 = (undefined1)uVar18;
          uVar18 = uVar18 & 0xff;
          *puRam08246338 = uStack_44;
          *puRam08246334 = uStack_44;
          aux_08245e10(*puVar4,uVar18,uVar18,0);
          uVar13 = uRam08246360;
        }
        goto code_r0x0824626e;
      }
      bVar21 = param_4 != (ushort *)0x0;
      if (bVar21 == (bool)*pcRam0824636c) {
        return 0;
      }
      func_0x082ee038(uRam0824631c,uRam08246370,2,*pcRam0824636c,bVar21);
      *pcVar5 = bVar21;
      pcVar20 = pcRam08246368;
      for (iVar10 = 0; iVar10 != 3; iVar10 = iVar10 + 1) {
        if (*pcVar20 != '\0') {
          func_0x08245e58(iVar10);
          if (param_4 == (ushort *)0x0) {
            aux_0824786e();
          }
          else {
            aux_08247842();
          }
        }
        pcVar20 = pcVar20 + 1;
      }
      if (*pcRam08246374 == '\0') {
        return 0;
      }
      uVar13 = 0x28;
      uVar15 = 1;
      uVar19 = 4;
      uVar24 = 0;
      break;
    case 2:
      if (*pcRam08246310 != '\0') {
        return 0;
      }
      if (*pcRam08246374 == '\0') {
        return 0;
      }
      if (param_4 == (ushort *)0x0) {
        func_0x0823e980(&uStack_3d,&uStack_3c);
        uVar18 = func_0x08241d04(uStack_3d,uStack_3c & 0xff,0x10);
      }
      else {
        uVar18 = (uint)*param_4;
      }
      if ((uVar18 == 0x53) || (uVar18 == 0x55)) {
code_r0x0824637c:
        if ((uVar18 - 0x53 & 0xffff) < 9) {
          switch(uVar18 - 0x53) {
          case 0:
          case 2:
            goto code_r0x082463b8;
          default:
            return 0;
          case 7:
            func_0x081d0c7c();
            return 1;
          case 8:
            func_0x081d0cc8();
            return 1;
          }
        }
        return 0;
      }
      if (*pcRam0824636c == '\0') {
        return 0;
      }
      if (0xb < uVar18) goto code_r0x0824637c;
      if (uVar18 < 10) {
        return 0;
      }
      if ((((*pcRam08246368 == '\0') && (pcRam08246368[1] == '\0')) && (pcRam08246368[2] == '\0'))
         && (iVar10 = func_0x0823e328(), iVar10 == 0x18)) {
        return 0;
      }
      iVar10 = func_0x08245f50();
      if ((iVar10 == 0) && (uVar18 == 10)) {
        func_0x081d0b48(1);
      }
      else {
        iVar10 = func_0x08245f9c();
        if ((iVar10 == 0) && (uVar18 == 0xb)) {
          func_0x081d0bbc(1);
        }
      }
      uVar15 = 1;
      uVar24 = 400;
      uVar19 = 2;
      uVar13 = 0x97;
      bVar21 = false;
      break;
    case 3:
      if (param_4 == (ushort *)0x0) {
        return 0;
      }
      uVar1 = *param_4;
      func_0x0823e9a8(&uStack_3e,&uStack_3d,&uStack_3c,param_3);
      if (uVar1 == 0x210) {
        if (*pbRam082466e4 < uStack_3c) {
          return 0;
        }
        uStack_3c = *pbRam082466e4 - uStack_3c;
      }
      else {
        if (uVar1 < 0x211) {
          if (uVar1 == 10) {
            func_0x081d0b48(uStack_3c & 0xff);
            uVar13 = uRam082466e8;
            uVar18 = uStack_3c;
          }
          else {
            if (uVar1 != 0xb) {
              return 0;
            }
            func_0x081d0bbc(uStack_3c & 0xff);
            uVar13 = uRam082466e0;
            uVar18 = uStack_3c;
          }
code_r0x0824626e:
          func_0x082ee038(uRam0824631c,uVar13,1,uVar18);
          return 0;
        }
        if (uVar1 != 0x211) {
          return 0;
        }
        uStack_3c = *pbRam082466e4 + uStack_3c;
        if (0x14 < uStack_3c) {
          return 0;
        }
      }
      bVar3 = (byte)uStack_3c;
      pbVar16 = pbRam082466e4;
code_r0x08246252:
      *pbVar16 = bVar3;
      func_0x08245f08();
      return 0;
    default:
      return 0;
    }
    goto code_r0x0824622c;
  }
  if (param_2 == 0x20) {
    if (param_3 == 3) {
      return 0;
    }
    if (param_3 == 2) {
      func_0x082ee038(_DAT_082468bc,_DAT_082468e0,4,param_4 != (ushort *)0x0,*_DAT_082468dc,
                      *(undefined1 *)(_DAT_082468d4 + 2),*_DAT_082468d8);
      puVar4 = _DAT_082468e4;
      if (param_4 != (ushort *)0x0) {
        if (((*pcVar8 == '\0') && (*(char *)(iVar10 + 2) == '\0')) && (*pcVar7 != '\0')) {
          aux_08247842(*_DAT_082468e4);
          uVar19 = *puVar4;
          uVar13 = func_0x0824a7d4();
          func_0x08247862(uVar19,uVar13);
        }
        *(undefined1 *)(iVar10 + 2) = 1;
        return 0;
      }
      if (((*pcVar8 == '\0') && (*(char *)(iVar10 + 2) != '\0')) && (*pcVar7 != '\0')) {
        aux_0824786e(*_DAT_082468e4);
      }
      *(undefined1 *)(iVar10 + 2) = 0;
      return 0;
    }
    if (param_4 != (ushort *)0x0) {
      if (*(char *)(_DAT_082468d4 + param_3) != '\0') {
        return 0;
      }
      *(undefined1 *)(_DAT_082468d4 + param_3) = 1;
      if (*_DAT_082468d8 == '\0') {
        return 0;
      }
      func_0x08245e58(param_3);
      aux_08247842();
      return 0;
    }
    if (*(char *)(_DAT_082468d4 + param_3) == '\0') {
      return 0;
    }
    *(undefined1 *)(_DAT_082468d4 + param_3) = 0;
    if (*_DAT_082468d8 == '\0') {
      return 0;
    }
    uVar13 = func_0x08245e58(param_3);
LAB_082461b0:
    aux_0824786e(uVar13);
    return 0;
  }
  if (param_2 != 0x24) {
    return 0;
  }
  uVar2 = (undefined1)((uint)param_4 >> 0x10);
  switch(param_3) {
  case 0:
    func_0x08245d84(0);
  case 8:
    pcVar20 = pcRam082466ec;
    for (iVar10 = 0; iVar10 != 3; iVar10 = iVar10 + 1) {
      aux_082318d4(0x20,iVar10);
      if (*pcVar20 != '\0') {
        *pcVar20 = '\0';
        func_0x08245e58(iVar10);
        aux_0824786e();
      }
      pcVar20 = pcVar20 + 1;
    }
    if (param_3 == 8) {
      aux_082318d4(0x24,9);
code_r0x08246510:
      uVar24 = 100;
      uVar13 = 9;
code_r0x082467f4:
      bVar21 = false;
      uVar15 = 0x24;
code_r0x0824657e:
      uVar19 = 3;
code_r0x0824622c:
      aux_0823181c(0,uVar19,uVar15,uVar13,bVar21,0,0,uVar24);
    }
    break;
  case 1:
    func_0x08245d84(1);
    if (((uint)param_4 & 0xff) == 1) {
      uVar13 = 0;
      if (((uint)param_4 & 0xff00) != 0) {
        uVar13 = 1;
      }
    }
    else {
      uVar13 = 2;
    }
    aux_082318d4(0x20,uVar13);
    bVar21 = true;
    goto code_r0x0824657a;
  case 2:
    func_0x08245d84(1);
    if (((uint)param_4 & 0xff) == 1) {
      uVar13 = 0;
      if (((uint)param_4 & 0xff00) != 0) {
        uVar13 = 1;
      }
    }
    else {
      uVar13 = 2;
    }
    aux_082318d4(0x20,uVar13);
    bVar21 = false;
code_r0x0824657a:
    uVar24 = 100;
    uVar15 = 0x20;
    goto code_r0x0824657e;
  case 3:
    if (param_4 != (ushort *)0x0) {
      func_0x082ee038(uRam082466dc,uRam082466f0,4,(byte)*param_4,*(byte *)((int)param_4 + 1),
                      (byte)param_4[1],*(byte *)((int)param_4 + 3));
      if ((byte)*param_4 == 1) {
        func_0x0821e5ec();
        uVar13 = uRam082466f4;
        if (*(byte *)((int)param_4 + 1) != 1) {
          uVar13 = uRam082466f8;
        }
        func_0x082ee988(uVar13,param_4,0xc);
      }
      else {
        func_0x0821e5e0();
      }
      if ((byte)*param_4 == 1) {
        iVar10 = 0;
        if (*(byte *)((int)param_4 + 1) != 0) {
          iVar10 = 1;
        }
      }
      else {
        iVar10 = 2;
      }
      uVar13 = func_0x0821e5ec();
      fVar22 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
      if (iVar10 == 2) {
        uVar13 = func_0x0821e5e0();
        fVar22 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
      }
      fVar23 = (float)VectorSignedToFloat((uint)(byte)param_4[1],(byte)(in_fpscr >> 0x16) & 3);
      uVar18 = VectorFloatToUnsigned((fVar23 * fVar22) / fRam082466fc + fRam08246700,3);
      uVar13 = func_0x08245d5c((byte)*param_4,*(byte *)((int)param_4 + 1));
      uStack_44 = (undefined1)uVar18;
      fVar22 = (float)VectorSignedToFloat((uint)*(byte *)((int)param_4 + 3),
                                          (byte)(in_fpscr >> 0x16) & 3);
      uVar14 = VectorFloatToUnsigned((fVar22 * extraout_s15) / extraout_s11 + extraout_s12,3);
      aux_08245e10(uVar13,uVar18 & 0xff,uVar14 & 0xff,iVar10 != 2);
      puVar6 = puRam08246708;
      if ((byte)*param_4 != 1) {
        *puRam08246704 = uStack_44;
        *puVar6 = uStack_44;
        puVar11 = (undefined1 *)func_0x082ee408(1);
        *puVar11 = *puVar6;
        iVar10 = aux_0823181c(0,3,1,0xcc,puVar11,1,0,0);
        if (iVar10 != 0) {
          func_0x082ee4a8(puVar11);
        }
      }
    }
    break;
  case 4:
    uVar13 = func_0x08245d5c((uint)param_4 & 0xff,((uint)param_4 & 0xffff) >> 8);
    func_0x08247862(uVar13,((uint)param_4 & 0xffffff) >> 0x10);
    break;
  case 5:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    iVar12 = func_0x08240cd4(((uint)param_4 & 0xffffff) >> 0x10);
    iVar9 = iRam082468e8;
    iVar17 = *(int *)(iRam082468e8 + iVar10 * 4);
    if (iVar12 == iVar17) {
      return 0;
    }
    func_0x082ee038(_DAT_082468bc,uRam082468b8,3,iVar10,iVar12,iVar17);
    *(int *)(iVar9 + iVar10 * 4) = iVar12;
    goto code_r0x08246748;
  case 7:
    aux_082318d4(0x24,9);
    uVar13 = 9;
    uVar15 = 0x24;
    uVar19 = 3;
    uVar24 = 0;
    bVar21 = false;
    goto code_r0x0824622c;
  case 9:
    iVar10 = func_0x081cb370();
    func_0x082ee038(_DAT_082468bc,uRam082468d0,1,iVar10);
    if (iVar10 != 3) goto code_r0x08246510;
    uVar13 = 10;
    uVar24 = 0;
    goto code_r0x082467f4;
  case 10:
    func_0x08245d84(1);
    break;
  case 0xb:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    uVar14 = ((uint)param_4 & 0xffffff) >> 0x10;
    if (((uint)param_4 & 0xff0000) == 0) {
      return 0;
    }
    if (*(byte *)(iRam082468c0 + iVar10) == uVar14) {
      return 0;
    }
    *(undefined1 *)(iRam082468c0 + iVar10) = uVar2;
    uVar13 = uRam082468c4;
    goto code_r0x0824678e;
  case 0xc:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    uVar14 = ((uint)param_4 & 0xffffff) >> 0x10;
    if (((uint)param_4 & 0xff0000) == 0) {
      return 0;
    }
    if (*(byte *)(iRam082468c8 + iVar10) == uVar14) {
      return 0;
    }
    *(undefined1 *)(iRam082468c8 + iVar10) = uVar2;
    uVar13 = uRam082468cc;
code_r0x0824678e:
    func_0x082ee038(_DAT_082468bc,uVar13,2,iVar10,uVar14);
code_r0x08246748:
    uVar13 = func_0x08245d5c((uint)param_4 & 0xff,uVar18);
    func_0x08245db8(iVar10,uVar13);
  }
  return 0;
code_r0x082463b8:
  uVar18 = func_0x08241e60();
  iVar10 = func_0x0824787c();
  func_0x082ee038(uRam082466dc,uRam082466d8,2,uVar18,iVar10);
  if (3 < uVar18) {
    if (iVar10 == 0) {
      return 0;
    }
    if (uVar18 < 0x10) {
      return 0;
    }
  }
  func_0x081d0c30();
  return 1;
}


/* input 082461c2 function entry 08245ffc (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08245ffc(undefined4 param_1,uint param_2,uint param_3,ushort *param_4)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined4 *puVar4;
  char *pcVar5;
  undefined1 *puVar6;
  char *pcVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  undefined1 *puVar11;
  int iVar12;
  undefined4 uVar13;
  uint uVar14;
  undefined4 uVar15;
  byte *pbVar16;
  int iVar17;
  uint uVar18;
  undefined4 uVar19;
  char *pcVar20;
  bool bVar21;
  uint in_fpscr;
  float extraout_s11;
  float extraout_s12;
  float fVar22;
  float fVar23;
  float extraout_s15;
  undefined4 uVar24;
  undefined1 uStack_44;
  undefined1 uStack_3e;
  undefined1 uStack_3d;
  uint uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined2 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  pcVar8 = _DAT_082468dc;
  pcVar7 = _DAT_082468d8;
  iVar10 = _DAT_082468d4;
  pcVar5 = pcRam0824636c;
  pcVar20 = pcRam08246310;
  if (param_2 < 4) {
    switch(param_2) {
    case 0:
      if (param_3 != 0) {
        return 1;
      }
      *pcRam08246310 = '\0';
      iVar10 = func_0x08240d3c();
      if (iVar10 == 1) {
        *pcVar20 = '\x01';
      }
      uVar13 = func_0x081d2660(uRam08246314,1);
      func_0x082ee038(uRam0824631c,uRam08246318,1,uVar13);
      func_0x082528d0(&uStack_3c,0,0x24);
      uStack_38 = uRam08246320;
      uStack_34 = 0;
      uStack_30 = 0;
      uStack_1c = 0;
      uStack_2c = uRam08246324;
      uStack_28 = 0x100;
      uStack_24 = 0xd;
      uStack_20 = uRam08246328;
      uStack_3c._0_1_ = 2;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam0824632c = uVar13;
      func_0x0824783c();
      uStack_3c._0_1_ = 3;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam08246330 = uVar13;
      func_0x0824783c();
      *puRam08246334 = 0xd;
      uStack_24 = 2;
      *puRam08246338 = 0xd;
      uStack_3c = CONCAT31(uStack_3c._1_3_,4);
      uStack_28 = 1;
      uStack_20 = uRam0824633c;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam08246340 = uVar13;
      func_0x0824783c();
      uVar13 = func_0x081d2660(uRam08246344,1);
      func_0x082ee038(uRam0824631c,uRam08246348,1,uVar13);
      pbVar16 = pbRam0824634c;
      uStack_3c = 1;
      iVar10 = func_0x081c62f8(0xf601,pbRam0824634c,&uStack_3c);
      if (iVar10 != 0) {
        *pbVar16 = 10;
      }
      func_0x082ee038(uRam0824631c,uRam08246350,0);
      return 1;
    case 1:
      if (param_3 == 0x4c) {
        bVar3 = (byte)*param_4;
        pbVar16 = pbRam0824634c;
        goto code_r0x08246252;
      }
      if (param_3 < 0x4d) {
        if (param_3 != 0x29) {
          if (param_3 == 0x40) {
            if (pcRam08246368[2] == '\0') {
              return 0;
            }
            uVar13 = *puRam08246340;
            aux_08247848(uVar13,0);
            aux_0824786e(uVar13);
            aux_08247842(uVar13);
            aux_08247848(uVar13,*puRam08246338,*puRam08246334);
            return 0;
          }
          if (param_3 != 0x13) {
            return 0;
          }
          uVar18 = func_0x08241e60();
          func_0x082ee038(uRam0824631c,uRam08246354,0);
          if (2 < uVar18) {
            return 0;
          }
          func_0x081d0c30();
          return 0;
        }
        func_0x082ee038(uRam0824631c,uRam08246364,0);
        aux_0824786e(*puRam0824632c);
        uVar13 = *puRam08246330;
        goto LAB_082461b0;
      }
      if (param_3 != 99) {
        if (param_3 == 0x94) {
          uVar18 = (uint)(param_4 != (ushort *)0x0);
          pcVar20 = pcRam08246368;
          for (iVar10 = 0; uVar13 = uRam08246378, iVar10 != 3; iVar10 = iVar10 + 1) {
            if (*pcVar20 != '\0') {
              func_0x08245e58(iVar10);
              if (param_4 == (ushort *)0x0) {
                aux_0824786e();
              }
              else {
                aux_08247842();
              }
            }
            pcVar20 = pcVar20 + 1;
          }
        }
        else {
          if (param_3 != 0x4d) {
            return 0;
          }
          uVar1 = *param_4;
          uVar13 = func_0x0821e5e0();
          puVar4 = puRam08246340;
          fVar22 = (float)VectorSignedToFloat((uint)(byte)uVar1,(byte)(in_fpscr >> 0x16) & 3);
          fVar23 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
          uVar18 = VectorFloatToUnsigned((fVar23 * fVar22) / fRam08246358 + fRam0824635c,3);
          uStack_44 = (undefined1)uVar18;
          uVar18 = uVar18 & 0xff;
          *puRam08246338 = uStack_44;
          *puRam08246334 = uStack_44;
          aux_08245e10(*puVar4,uVar18,uVar18,0);
          uVar13 = uRam08246360;
        }
        goto code_r0x0824626e;
      }
      bVar21 = param_4 != (ushort *)0x0;
      if (bVar21 == (bool)*pcRam0824636c) {
        return 0;
      }
      func_0x082ee038(uRam0824631c,uRam08246370,2,*pcRam0824636c,bVar21);
      *pcVar5 = bVar21;
      pcVar20 = pcRam08246368;
      for (iVar10 = 0; iVar10 != 3; iVar10 = iVar10 + 1) {
        if (*pcVar20 != '\0') {
          func_0x08245e58(iVar10);
          if (param_4 == (ushort *)0x0) {
            aux_0824786e();
          }
          else {
            aux_08247842();
          }
        }
        pcVar20 = pcVar20 + 1;
      }
      if (*pcRam08246374 == '\0') {
        return 0;
      }
      uVar13 = 0x28;
      uVar15 = 1;
      uVar19 = 4;
      uVar24 = 0;
      break;
    case 2:
      if (*pcRam08246310 != '\0') {
        return 0;
      }
      if (*pcRam08246374 == '\0') {
        return 0;
      }
      if (param_4 == (ushort *)0x0) {
        func_0x0823e980(&uStack_3d,&uStack_3c);
        uVar18 = func_0x08241d04(uStack_3d,uStack_3c & 0xff,0x10);
      }
      else {
        uVar18 = (uint)*param_4;
      }
      if ((uVar18 == 0x53) || (uVar18 == 0x55)) {
code_r0x0824637c:
        if ((uVar18 - 0x53 & 0xffff) < 9) {
          switch(uVar18 - 0x53) {
          case 0:
          case 2:
            goto code_r0x082463b8;
          default:
            return 0;
          case 7:
            func_0x081d0c7c();
            return 1;
          case 8:
            func_0x081d0cc8();
            return 1;
          }
        }
        return 0;
      }
      if (*pcRam0824636c == '\0') {
        return 0;
      }
      if (0xb < uVar18) goto code_r0x0824637c;
      if (uVar18 < 10) {
        return 0;
      }
      if ((((*pcRam08246368 == '\0') && (pcRam08246368[1] == '\0')) && (pcRam08246368[2] == '\0'))
         && (iVar10 = func_0x0823e328(), iVar10 == 0x18)) {
        return 0;
      }
      iVar10 = func_0x08245f50();
      if ((iVar10 == 0) && (uVar18 == 10)) {
        func_0x081d0b48(1);
      }
      else {
        iVar10 = func_0x08245f9c();
        if ((iVar10 == 0) && (uVar18 == 0xb)) {
          func_0x081d0bbc(1);
        }
      }
      uVar15 = 1;
      uVar24 = 400;
      uVar19 = 2;
      uVar13 = 0x97;
      bVar21 = false;
      break;
    case 3:
      if (param_4 == (ushort *)0x0) {
        return 0;
      }
      uVar1 = *param_4;
      func_0x0823e9a8(&uStack_3e,&uStack_3d,&uStack_3c,param_3);
      if (uVar1 == 0x210) {
        if (*pbRam082466e4 < uStack_3c) {
          return 0;
        }
        uStack_3c = *pbRam082466e4 - uStack_3c;
      }
      else {
        if (uVar1 < 0x211) {
          if (uVar1 == 10) {
            func_0x081d0b48(uStack_3c & 0xff);
            uVar13 = uRam082466e8;
            uVar18 = uStack_3c;
          }
          else {
            if (uVar1 != 0xb) {
              return 0;
            }
            func_0x081d0bbc(uStack_3c & 0xff);
            uVar13 = uRam082466e0;
            uVar18 = uStack_3c;
          }
code_r0x0824626e:
          func_0x082ee038(uRam0824631c,uVar13,1,uVar18);
          return 0;
        }
        if (uVar1 != 0x211) {
          return 0;
        }
        uStack_3c = *pbRam082466e4 + uStack_3c;
        if (0x14 < uStack_3c) {
          return 0;
        }
      }
      bVar3 = (byte)uStack_3c;
      pbVar16 = pbRam082466e4;
code_r0x08246252:
      *pbVar16 = bVar3;
      func_0x08245f08();
      return 0;
    default:
      return 0;
    }
    goto code_r0x0824622c;
  }
  if (param_2 == 0x20) {
    if (param_3 == 3) {
      return 0;
    }
    if (param_3 == 2) {
      func_0x082ee038(_DAT_082468bc,_DAT_082468e0,4,param_4 != (ushort *)0x0,*_DAT_082468dc,
                      *(undefined1 *)(_DAT_082468d4 + 2),*_DAT_082468d8);
      puVar4 = _DAT_082468e4;
      if (param_4 != (ushort *)0x0) {
        if (((*pcVar8 == '\0') && (*(char *)(iVar10 + 2) == '\0')) && (*pcVar7 != '\0')) {
          aux_08247842(*_DAT_082468e4);
          uVar19 = *puVar4;
          uVar13 = func_0x0824a7d4();
          func_0x08247862(uVar19,uVar13);
        }
        *(undefined1 *)(iVar10 + 2) = 1;
        return 0;
      }
      if (((*pcVar8 == '\0') && (*(char *)(iVar10 + 2) != '\0')) && (*pcVar7 != '\0')) {
        aux_0824786e(*_DAT_082468e4);
      }
      *(undefined1 *)(iVar10 + 2) = 0;
      return 0;
    }
    if (param_4 != (ushort *)0x0) {
      if (*(char *)(_DAT_082468d4 + param_3) != '\0') {
        return 0;
      }
      *(undefined1 *)(_DAT_082468d4 + param_3) = 1;
      if (*_DAT_082468d8 == '\0') {
        return 0;
      }
      func_0x08245e58(param_3);
      aux_08247842();
      return 0;
    }
    if (*(char *)(_DAT_082468d4 + param_3) == '\0') {
      return 0;
    }
    *(undefined1 *)(_DAT_082468d4 + param_3) = 0;
    if (*_DAT_082468d8 == '\0') {
      return 0;
    }
    uVar13 = func_0x08245e58(param_3);
LAB_082461b0:
    aux_0824786e(uVar13);
    return 0;
  }
  if (param_2 != 0x24) {
    return 0;
  }
  uVar2 = (undefined1)((uint)param_4 >> 0x10);
  switch(param_3) {
  case 0:
    func_0x08245d84(0);
  case 8:
    pcVar20 = pcRam082466ec;
    for (iVar10 = 0; iVar10 != 3; iVar10 = iVar10 + 1) {
      aux_082318d4(0x20,iVar10);
      if (*pcVar20 != '\0') {
        *pcVar20 = '\0';
        func_0x08245e58(iVar10);
        aux_0824786e();
      }
      pcVar20 = pcVar20 + 1;
    }
    if (param_3 == 8) {
      aux_082318d4(0x24,9);
code_r0x08246510:
      uVar24 = 100;
      uVar13 = 9;
code_r0x082467f4:
      bVar21 = false;
      uVar15 = 0x24;
code_r0x0824657e:
      uVar19 = 3;
code_r0x0824622c:
      aux_0823181c(0,uVar19,uVar15,uVar13,bVar21,0,0,uVar24);
    }
    break;
  case 1:
    func_0x08245d84(1);
    if (((uint)param_4 & 0xff) == 1) {
      uVar13 = 0;
      if (((uint)param_4 & 0xff00) != 0) {
        uVar13 = 1;
      }
    }
    else {
      uVar13 = 2;
    }
    aux_082318d4(0x20,uVar13);
    bVar21 = true;
    goto code_r0x0824657a;
  case 2:
    func_0x08245d84(1);
    if (((uint)param_4 & 0xff) == 1) {
      uVar13 = 0;
      if (((uint)param_4 & 0xff00) != 0) {
        uVar13 = 1;
      }
    }
    else {
      uVar13 = 2;
    }
    aux_082318d4(0x20,uVar13);
    bVar21 = false;
code_r0x0824657a:
    uVar24 = 100;
    uVar15 = 0x20;
    goto code_r0x0824657e;
  case 3:
    if (param_4 != (ushort *)0x0) {
      func_0x082ee038(uRam082466dc,uRam082466f0,4,(byte)*param_4,*(byte *)((int)param_4 + 1),
                      (byte)param_4[1],*(byte *)((int)param_4 + 3));
      if ((byte)*param_4 == 1) {
        func_0x0821e5ec();
        uVar13 = uRam082466f4;
        if (*(byte *)((int)param_4 + 1) != 1) {
          uVar13 = uRam082466f8;
        }
        func_0x082ee988(uVar13,param_4,0xc);
      }
      else {
        func_0x0821e5e0();
      }
      if ((byte)*param_4 == 1) {
        iVar10 = 0;
        if (*(byte *)((int)param_4 + 1) != 0) {
          iVar10 = 1;
        }
      }
      else {
        iVar10 = 2;
      }
      uVar13 = func_0x0821e5ec();
      fVar22 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
      if (iVar10 == 2) {
        uVar13 = func_0x0821e5e0();
        fVar22 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
      }
      fVar23 = (float)VectorSignedToFloat((uint)(byte)param_4[1],(byte)(in_fpscr >> 0x16) & 3);
      uVar18 = VectorFloatToUnsigned((fVar23 * fVar22) / fRam082466fc + fRam08246700,3);
      uVar13 = func_0x08245d5c((byte)*param_4,*(byte *)((int)param_4 + 1));
      uStack_44 = (undefined1)uVar18;
      fVar22 = (float)VectorSignedToFloat((uint)*(byte *)((int)param_4 + 3),
                                          (byte)(in_fpscr >> 0x16) & 3);
      uVar14 = VectorFloatToUnsigned((fVar22 * extraout_s15) / extraout_s11 + extraout_s12,3);
      aux_08245e10(uVar13,uVar18 & 0xff,uVar14 & 0xff,iVar10 != 2);
      puVar6 = puRam08246708;
      if ((byte)*param_4 != 1) {
        *puRam08246704 = uStack_44;
        *puVar6 = uStack_44;
        puVar11 = (undefined1 *)func_0x082ee408(1);
        *puVar11 = *puVar6;
        iVar10 = aux_0823181c(0,3,1,0xcc,puVar11,1,0,0);
        if (iVar10 != 0) {
          func_0x082ee4a8(puVar11);
        }
      }
    }
    break;
  case 4:
    uVar13 = func_0x08245d5c((uint)param_4 & 0xff,((uint)param_4 & 0xffff) >> 8);
    func_0x08247862(uVar13,((uint)param_4 & 0xffffff) >> 0x10);
    break;
  case 5:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    iVar12 = func_0x08240cd4(((uint)param_4 & 0xffffff) >> 0x10);
    iVar9 = iRam082468e8;
    iVar17 = *(int *)(iRam082468e8 + iVar10 * 4);
    if (iVar12 == iVar17) {
      return 0;
    }
    func_0x082ee038(_DAT_082468bc,uRam082468b8,3,iVar10,iVar12,iVar17);
    *(int *)(iVar9 + iVar10 * 4) = iVar12;
    goto code_r0x08246748;
  case 7:
    aux_082318d4(0x24,9);
    uVar13 = 9;
    uVar15 = 0x24;
    uVar19 = 3;
    uVar24 = 0;
    bVar21 = false;
    goto code_r0x0824622c;
  case 9:
    iVar10 = func_0x081cb370();
    func_0x082ee038(_DAT_082468bc,uRam082468d0,1,iVar10);
    if (iVar10 != 3) goto code_r0x08246510;
    uVar13 = 10;
    uVar24 = 0;
    goto code_r0x082467f4;
  case 10:
    func_0x08245d84(1);
    break;
  case 0xb:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    uVar14 = ((uint)param_4 & 0xffffff) >> 0x10;
    if (((uint)param_4 & 0xff0000) == 0) {
      return 0;
    }
    if (*(byte *)(iRam082468c0 + iVar10) == uVar14) {
      return 0;
    }
    *(undefined1 *)(iRam082468c0 + iVar10) = uVar2;
    uVar13 = uRam082468c4;
    goto code_r0x0824678e;
  case 0xc:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    uVar14 = ((uint)param_4 & 0xffffff) >> 0x10;
    if (((uint)param_4 & 0xff0000) == 0) {
      return 0;
    }
    if (*(byte *)(iRam082468c8 + iVar10) == uVar14) {
      return 0;
    }
    *(undefined1 *)(iRam082468c8 + iVar10) = uVar2;
    uVar13 = uRam082468cc;
code_r0x0824678e:
    func_0x082ee038(_DAT_082468bc,uVar13,2,iVar10,uVar14);
code_r0x08246748:
    uVar13 = func_0x08245d5c((uint)param_4 & 0xff,uVar18);
    func_0x08245db8(iVar10,uVar13);
  }
  return 0;
code_r0x082463b8:
  uVar18 = func_0x08241e60();
  iVar10 = func_0x0824787c();
  func_0x082ee038(uRam082466dc,uRam082466d8,2,uVar18,iVar10);
  if (3 < uVar18) {
    if (iVar10 == 0) {
      return 0;
    }
    if (uVar18 < 0x10) {
      return 0;
    }
  }
  func_0x081d0c30();
  return 1;
}


/* input 08246840 function entry 08245ffc (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08245ffc(undefined4 param_1,uint param_2,uint param_3,ushort *param_4)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined4 *puVar4;
  char *pcVar5;
  undefined1 *puVar6;
  char *pcVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  undefined1 *puVar11;
  int iVar12;
  undefined4 uVar13;
  uint uVar14;
  undefined4 uVar15;
  byte *pbVar16;
  int iVar17;
  uint uVar18;
  undefined4 uVar19;
  char *pcVar20;
  bool bVar21;
  uint in_fpscr;
  float extraout_s11;
  float extraout_s12;
  float fVar22;
  float fVar23;
  float extraout_s15;
  undefined4 uVar24;
  undefined1 uStack_44;
  undefined1 uStack_3e;
  undefined1 uStack_3d;
  uint uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined2 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  pcVar8 = _DAT_082468dc;
  pcVar7 = _DAT_082468d8;
  iVar10 = _DAT_082468d4;
  pcVar5 = pcRam0824636c;
  pcVar20 = pcRam08246310;
  if (param_2 < 4) {
    switch(param_2) {
    case 0:
      if (param_3 != 0) {
        return 1;
      }
      *pcRam08246310 = '\0';
      iVar10 = func_0x08240d3c();
      if (iVar10 == 1) {
        *pcVar20 = '\x01';
      }
      uVar13 = func_0x081d2660(uRam08246314,1);
      func_0x082ee038(uRam0824631c,uRam08246318,1,uVar13);
      func_0x082528d0(&uStack_3c,0,0x24);
      uStack_38 = uRam08246320;
      uStack_34 = 0;
      uStack_30 = 0;
      uStack_1c = 0;
      uStack_2c = uRam08246324;
      uStack_28 = 0x100;
      uStack_24 = 0xd;
      uStack_20 = uRam08246328;
      uStack_3c._0_1_ = 2;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam0824632c = uVar13;
      func_0x0824783c();
      uStack_3c._0_1_ = 3;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam08246330 = uVar13;
      func_0x0824783c();
      *puRam08246334 = 0xd;
      uStack_24 = 2;
      *puRam08246338 = 0xd;
      uStack_3c = CONCAT31(uStack_3c._1_3_,4);
      uStack_28 = 1;
      uStack_20 = uRam0824633c;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam08246340 = uVar13;
      func_0x0824783c();
      uVar13 = func_0x081d2660(uRam08246344,1);
      func_0x082ee038(uRam0824631c,uRam08246348,1,uVar13);
      pbVar16 = pbRam0824634c;
      uStack_3c = 1;
      iVar10 = func_0x081c62f8(0xf601,pbRam0824634c,&uStack_3c);
      if (iVar10 != 0) {
        *pbVar16 = 10;
      }
      func_0x082ee038(uRam0824631c,uRam08246350,0);
      return 1;
    case 1:
      if (param_3 == 0x4c) {
        bVar3 = (byte)*param_4;
        pbVar16 = pbRam0824634c;
        goto code_r0x08246252;
      }
      if (param_3 < 0x4d) {
        if (param_3 != 0x29) {
          if (param_3 == 0x40) {
            if (pcRam08246368[2] == '\0') {
              return 0;
            }
            uVar13 = *puRam08246340;
            aux_08247848(uVar13,0);
            aux_0824786e(uVar13);
            aux_08247842(uVar13);
            aux_08247848(uVar13,*puRam08246338,*puRam08246334);
            return 0;
          }
          if (param_3 != 0x13) {
            return 0;
          }
          uVar18 = func_0x08241e60();
          func_0x082ee038(uRam0824631c,uRam08246354,0);
          if (2 < uVar18) {
            return 0;
          }
          func_0x081d0c30();
          return 0;
        }
        func_0x082ee038(uRam0824631c,uRam08246364,0);
        aux_0824786e(*puRam0824632c);
        uVar13 = *puRam08246330;
        goto LAB_082461b0;
      }
      if (param_3 != 99) {
        if (param_3 == 0x94) {
          uVar18 = (uint)(param_4 != (ushort *)0x0);
          pcVar20 = pcRam08246368;
          for (iVar10 = 0; uVar13 = uRam08246378, iVar10 != 3; iVar10 = iVar10 + 1) {
            if (*pcVar20 != '\0') {
              func_0x08245e58(iVar10);
              if (param_4 == (ushort *)0x0) {
                aux_0824786e();
              }
              else {
                aux_08247842();
              }
            }
            pcVar20 = pcVar20 + 1;
          }
        }
        else {
          if (param_3 != 0x4d) {
            return 0;
          }
          uVar1 = *param_4;
          uVar13 = func_0x0821e5e0();
          puVar4 = puRam08246340;
          fVar22 = (float)VectorSignedToFloat((uint)(byte)uVar1,(byte)(in_fpscr >> 0x16) & 3);
          fVar23 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
          uVar18 = VectorFloatToUnsigned((fVar23 * fVar22) / fRam08246358 + fRam0824635c,3);
          uStack_44 = (undefined1)uVar18;
          uVar18 = uVar18 & 0xff;
          *puRam08246338 = uStack_44;
          *puRam08246334 = uStack_44;
          aux_08245e10(*puVar4,uVar18,uVar18,0);
          uVar13 = uRam08246360;
        }
        goto code_r0x0824626e;
      }
      bVar21 = param_4 != (ushort *)0x0;
      if (bVar21 == (bool)*pcRam0824636c) {
        return 0;
      }
      func_0x082ee038(uRam0824631c,uRam08246370,2,*pcRam0824636c,bVar21);
      *pcVar5 = bVar21;
      pcVar20 = pcRam08246368;
      for (iVar10 = 0; iVar10 != 3; iVar10 = iVar10 + 1) {
        if (*pcVar20 != '\0') {
          func_0x08245e58(iVar10);
          if (param_4 == (ushort *)0x0) {
            aux_0824786e();
          }
          else {
            aux_08247842();
          }
        }
        pcVar20 = pcVar20 + 1;
      }
      if (*pcRam08246374 == '\0') {
        return 0;
      }
      uVar13 = 0x28;
      uVar15 = 1;
      uVar19 = 4;
      uVar24 = 0;
      break;
    case 2:
      if (*pcRam08246310 != '\0') {
        return 0;
      }
      if (*pcRam08246374 == '\0') {
        return 0;
      }
      if (param_4 == (ushort *)0x0) {
        func_0x0823e980(&uStack_3d,&uStack_3c);
        uVar18 = func_0x08241d04(uStack_3d,uStack_3c & 0xff,0x10);
      }
      else {
        uVar18 = (uint)*param_4;
      }
      if ((uVar18 == 0x53) || (uVar18 == 0x55)) {
code_r0x0824637c:
        if ((uVar18 - 0x53 & 0xffff) < 9) {
          switch(uVar18 - 0x53) {
          case 0:
          case 2:
            goto code_r0x082463b8;
          default:
            return 0;
          case 7:
            func_0x081d0c7c();
            return 1;
          case 8:
            func_0x081d0cc8();
            return 1;
          }
        }
        return 0;
      }
      if (*pcRam0824636c == '\0') {
        return 0;
      }
      if (0xb < uVar18) goto code_r0x0824637c;
      if (uVar18 < 10) {
        return 0;
      }
      if ((((*pcRam08246368 == '\0') && (pcRam08246368[1] == '\0')) && (pcRam08246368[2] == '\0'))
         && (iVar10 = func_0x0823e328(), iVar10 == 0x18)) {
        return 0;
      }
      iVar10 = func_0x08245f50();
      if ((iVar10 == 0) && (uVar18 == 10)) {
        func_0x081d0b48(1);
      }
      else {
        iVar10 = func_0x08245f9c();
        if ((iVar10 == 0) && (uVar18 == 0xb)) {
          func_0x081d0bbc(1);
        }
      }
      uVar15 = 1;
      uVar24 = 400;
      uVar19 = 2;
      uVar13 = 0x97;
      bVar21 = false;
      break;
    case 3:
      if (param_4 == (ushort *)0x0) {
        return 0;
      }
      uVar1 = *param_4;
      func_0x0823e9a8(&uStack_3e,&uStack_3d,&uStack_3c,param_3);
      if (uVar1 == 0x210) {
        if (*pbRam082466e4 < uStack_3c) {
          return 0;
        }
        uStack_3c = *pbRam082466e4 - uStack_3c;
      }
      else {
        if (uVar1 < 0x211) {
          if (uVar1 == 10) {
            func_0x081d0b48(uStack_3c & 0xff);
            uVar13 = uRam082466e8;
            uVar18 = uStack_3c;
          }
          else {
            if (uVar1 != 0xb) {
              return 0;
            }
            func_0x081d0bbc(uStack_3c & 0xff);
            uVar13 = uRam082466e0;
            uVar18 = uStack_3c;
          }
code_r0x0824626e:
          func_0x082ee038(uRam0824631c,uVar13,1,uVar18);
          return 0;
        }
        if (uVar1 != 0x211) {
          return 0;
        }
        uStack_3c = *pbRam082466e4 + uStack_3c;
        if (0x14 < uStack_3c) {
          return 0;
        }
      }
      bVar3 = (byte)uStack_3c;
      pbVar16 = pbRam082466e4;
code_r0x08246252:
      *pbVar16 = bVar3;
      func_0x08245f08();
      return 0;
    default:
      return 0;
    }
    goto code_r0x0824622c;
  }
  if (param_2 == 0x20) {
    if (param_3 == 3) {
      return 0;
    }
    if (param_3 == 2) {
      func_0x082ee038(_DAT_082468bc,_DAT_082468e0,4,param_4 != (ushort *)0x0,*_DAT_082468dc,
                      *(undefined1 *)(_DAT_082468d4 + 2),*_DAT_082468d8);
      puVar4 = _DAT_082468e4;
      if (param_4 != (ushort *)0x0) {
        if (((*pcVar8 == '\0') && (*(char *)(iVar10 + 2) == '\0')) && (*pcVar7 != '\0')) {
          aux_08247842(*_DAT_082468e4);
          uVar19 = *puVar4;
          uVar13 = func_0x0824a7d4();
          func_0x08247862(uVar19,uVar13);
        }
        *(undefined1 *)(iVar10 + 2) = 1;
        return 0;
      }
      if (((*pcVar8 == '\0') && (*(char *)(iVar10 + 2) != '\0')) && (*pcVar7 != '\0')) {
        aux_0824786e(*_DAT_082468e4);
      }
      *(undefined1 *)(iVar10 + 2) = 0;
      return 0;
    }
    if (param_4 != (ushort *)0x0) {
      if (*(char *)(_DAT_082468d4 + param_3) != '\0') {
        return 0;
      }
      *(undefined1 *)(_DAT_082468d4 + param_3) = 1;
      if (*_DAT_082468d8 == '\0') {
        return 0;
      }
      func_0x08245e58(param_3);
      aux_08247842();
      return 0;
    }
    if (*(char *)(_DAT_082468d4 + param_3) == '\0') {
      return 0;
    }
    *(undefined1 *)(_DAT_082468d4 + param_3) = 0;
    if (*_DAT_082468d8 == '\0') {
      return 0;
    }
    uVar13 = func_0x08245e58(param_3);
LAB_082461b0:
    aux_0824786e(uVar13);
    return 0;
  }
  if (param_2 != 0x24) {
    return 0;
  }
  uVar2 = (undefined1)((uint)param_4 >> 0x10);
  switch(param_3) {
  case 0:
    func_0x08245d84(0);
  case 8:
    pcVar20 = pcRam082466ec;
    for (iVar10 = 0; iVar10 != 3; iVar10 = iVar10 + 1) {
      aux_082318d4(0x20,iVar10);
      if (*pcVar20 != '\0') {
        *pcVar20 = '\0';
        func_0x08245e58(iVar10);
        aux_0824786e();
      }
      pcVar20 = pcVar20 + 1;
    }
    if (param_3 == 8) {
      aux_082318d4(0x24,9);
code_r0x08246510:
      uVar24 = 100;
      uVar13 = 9;
code_r0x082467f4:
      bVar21 = false;
      uVar15 = 0x24;
code_r0x0824657e:
      uVar19 = 3;
code_r0x0824622c:
      aux_0823181c(0,uVar19,uVar15,uVar13,bVar21,0,0,uVar24);
    }
    break;
  case 1:
    func_0x08245d84(1);
    if (((uint)param_4 & 0xff) == 1) {
      uVar13 = 0;
      if (((uint)param_4 & 0xff00) != 0) {
        uVar13 = 1;
      }
    }
    else {
      uVar13 = 2;
    }
    aux_082318d4(0x20,uVar13);
    bVar21 = true;
    goto code_r0x0824657a;
  case 2:
    func_0x08245d84(1);
    if (((uint)param_4 & 0xff) == 1) {
      uVar13 = 0;
      if (((uint)param_4 & 0xff00) != 0) {
        uVar13 = 1;
      }
    }
    else {
      uVar13 = 2;
    }
    aux_082318d4(0x20,uVar13);
    bVar21 = false;
code_r0x0824657a:
    uVar24 = 100;
    uVar15 = 0x20;
    goto code_r0x0824657e;
  case 3:
    if (param_4 != (ushort *)0x0) {
      func_0x082ee038(uRam082466dc,uRam082466f0,4,(byte)*param_4,*(byte *)((int)param_4 + 1),
                      (byte)param_4[1],*(byte *)((int)param_4 + 3));
      if ((byte)*param_4 == 1) {
        func_0x0821e5ec();
        uVar13 = uRam082466f4;
        if (*(byte *)((int)param_4 + 1) != 1) {
          uVar13 = uRam082466f8;
        }
        func_0x082ee988(uVar13,param_4,0xc);
      }
      else {
        func_0x0821e5e0();
      }
      if ((byte)*param_4 == 1) {
        iVar10 = 0;
        if (*(byte *)((int)param_4 + 1) != 0) {
          iVar10 = 1;
        }
      }
      else {
        iVar10 = 2;
      }
      uVar13 = func_0x0821e5ec();
      fVar22 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
      if (iVar10 == 2) {
        uVar13 = func_0x0821e5e0();
        fVar22 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
      }
      fVar23 = (float)VectorSignedToFloat((uint)(byte)param_4[1],(byte)(in_fpscr >> 0x16) & 3);
      uVar18 = VectorFloatToUnsigned((fVar23 * fVar22) / fRam082466fc + fRam08246700,3);
      uVar13 = func_0x08245d5c((byte)*param_4,*(byte *)((int)param_4 + 1));
      uStack_44 = (undefined1)uVar18;
      fVar22 = (float)VectorSignedToFloat((uint)*(byte *)((int)param_4 + 3),
                                          (byte)(in_fpscr >> 0x16) & 3);
      uVar14 = VectorFloatToUnsigned((fVar22 * extraout_s15) / extraout_s11 + extraout_s12,3);
      aux_08245e10(uVar13,uVar18 & 0xff,uVar14 & 0xff,iVar10 != 2);
      puVar6 = puRam08246708;
      if ((byte)*param_4 != 1) {
        *puRam08246704 = uStack_44;
        *puVar6 = uStack_44;
        puVar11 = (undefined1 *)func_0x082ee408(1);
        *puVar11 = *puVar6;
        iVar10 = aux_0823181c(0,3,1,0xcc,puVar11,1,0,0);
        if (iVar10 != 0) {
          func_0x082ee4a8(puVar11);
        }
      }
    }
    break;
  case 4:
    uVar13 = func_0x08245d5c((uint)param_4 & 0xff,((uint)param_4 & 0xffff) >> 8);
    func_0x08247862(uVar13,((uint)param_4 & 0xffffff) >> 0x10);
    break;
  case 5:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    iVar12 = func_0x08240cd4(((uint)param_4 & 0xffffff) >> 0x10);
    iVar9 = iRam082468e8;
    iVar17 = *(int *)(iRam082468e8 + iVar10 * 4);
    if (iVar12 == iVar17) {
      return 0;
    }
    func_0x082ee038(_DAT_082468bc,uRam082468b8,3,iVar10,iVar12,iVar17);
    *(int *)(iVar9 + iVar10 * 4) = iVar12;
    goto code_r0x08246748;
  case 7:
    aux_082318d4(0x24,9);
    uVar13 = 9;
    uVar15 = 0x24;
    uVar19 = 3;
    uVar24 = 0;
    bVar21 = false;
    goto code_r0x0824622c;
  case 9:
    iVar10 = func_0x081cb370();
    func_0x082ee038(_DAT_082468bc,uRam082468d0,1,iVar10);
    if (iVar10 != 3) goto code_r0x08246510;
    uVar13 = 10;
    uVar24 = 0;
    goto code_r0x082467f4;
  case 10:
    func_0x08245d84(1);
    break;
  case 0xb:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    uVar14 = ((uint)param_4 & 0xffffff) >> 0x10;
    if (((uint)param_4 & 0xff0000) == 0) {
      return 0;
    }
    if (*(byte *)(iRam082468c0 + iVar10) == uVar14) {
      return 0;
    }
    *(undefined1 *)(iRam082468c0 + iVar10) = uVar2;
    uVar13 = uRam082468c4;
    goto code_r0x0824678e;
  case 0xc:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    uVar14 = ((uint)param_4 & 0xffffff) >> 0x10;
    if (((uint)param_4 & 0xff0000) == 0) {
      return 0;
    }
    if (*(byte *)(iRam082468c8 + iVar10) == uVar14) {
      return 0;
    }
    *(undefined1 *)(iRam082468c8 + iVar10) = uVar2;
    uVar13 = uRam082468cc;
code_r0x0824678e:
    func_0x082ee038(_DAT_082468bc,uVar13,2,iVar10,uVar14);
code_r0x08246748:
    uVar13 = func_0x08245d5c((uint)param_4 & 0xff,uVar18);
    func_0x08245db8(iVar10,uVar13);
  }
  return 0;
code_r0x082463b8:
  uVar18 = func_0x08241e60();
  iVar10 = func_0x0824787c();
  func_0x082ee038(uRam082466dc,uRam082466d8,2,uVar18,iVar10);
  if (3 < uVar18) {
    if (iVar10 == 0) {
      return 0;
    }
    if (uVar18 < 0x10) {
      return 0;
    }
  }
  func_0x081d0c30();
  return 1;
}


/* input 08246868 function entry 08245ffc (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08245ffc(undefined4 param_1,uint param_2,uint param_3,ushort *param_4)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined4 *puVar4;
  char *pcVar5;
  undefined1 *puVar6;
  char *pcVar7;
  char *pcVar8;
  int iVar9;
  int iVar10;
  undefined1 *puVar11;
  int iVar12;
  undefined4 uVar13;
  uint uVar14;
  undefined4 uVar15;
  byte *pbVar16;
  int iVar17;
  uint uVar18;
  undefined4 uVar19;
  char *pcVar20;
  bool bVar21;
  uint in_fpscr;
  float extraout_s11;
  float extraout_s12;
  float fVar22;
  float fVar23;
  float extraout_s15;
  undefined4 uVar24;
  undefined1 uStack_44;
  undefined1 uStack_3e;
  undefined1 uStack_3d;
  uint uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined2 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  pcVar8 = _DAT_082468dc;
  pcVar7 = _DAT_082468d8;
  iVar10 = _DAT_082468d4;
  pcVar5 = pcRam0824636c;
  pcVar20 = pcRam08246310;
  if (param_2 < 4) {
    switch(param_2) {
    case 0:
      if (param_3 != 0) {
        return 1;
      }
      *pcRam08246310 = '\0';
      iVar10 = func_0x08240d3c();
      if (iVar10 == 1) {
        *pcVar20 = '\x01';
      }
      uVar13 = func_0x081d2660(uRam08246314,1);
      func_0x082ee038(uRam0824631c,uRam08246318,1,uVar13);
      func_0x082528d0(&uStack_3c,0,0x24);
      uStack_38 = uRam08246320;
      uStack_34 = 0;
      uStack_30 = 0;
      uStack_1c = 0;
      uStack_2c = uRam08246324;
      uStack_28 = 0x100;
      uStack_24 = 0xd;
      uStack_20 = uRam08246328;
      uStack_3c._0_1_ = 2;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam0824632c = uVar13;
      func_0x0824783c();
      uStack_3c._0_1_ = 3;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam08246330 = uVar13;
      func_0x0824783c();
      *puRam08246334 = 0xd;
      uStack_24 = 2;
      *puRam08246338 = 0xd;
      uStack_3c = CONCAT31(uStack_3c._1_3_,4);
      uStack_28 = 1;
      uStack_20 = uRam0824633c;
      uVar13 = aux_08247800(&uStack_3c);
      *puRam08246340 = uVar13;
      func_0x0824783c();
      uVar13 = func_0x081d2660(uRam08246344,1);
      func_0x082ee038(uRam0824631c,uRam08246348,1,uVar13);
      pbVar16 = pbRam0824634c;
      uStack_3c = 1;
      iVar10 = func_0x081c62f8(0xf601,pbRam0824634c,&uStack_3c);
      if (iVar10 != 0) {
        *pbVar16 = 10;
      }
      func_0x082ee038(uRam0824631c,uRam08246350,0);
      return 1;
    case 1:
      if (param_3 == 0x4c) {
        bVar3 = (byte)*param_4;
        pbVar16 = pbRam0824634c;
        goto code_r0x08246252;
      }
      if (param_3 < 0x4d) {
        if (param_3 != 0x29) {
          if (param_3 == 0x40) {
            if (pcRam08246368[2] == '\0') {
              return 0;
            }
            uVar13 = *puRam08246340;
            aux_08247848(uVar13,0);
            aux_0824786e(uVar13);
            aux_08247842(uVar13);
            aux_08247848(uVar13,*puRam08246338,*puRam08246334);
            return 0;
          }
          if (param_3 != 0x13) {
            return 0;
          }
          uVar18 = func_0x08241e60();
          func_0x082ee038(uRam0824631c,uRam08246354,0);
          if (2 < uVar18) {
            return 0;
          }
          func_0x081d0c30();
          return 0;
        }
        func_0x082ee038(uRam0824631c,uRam08246364,0);
        aux_0824786e(*puRam0824632c);
        uVar13 = *puRam08246330;
        goto LAB_082461b0;
      }
      if (param_3 != 99) {
        if (param_3 == 0x94) {
          uVar18 = (uint)(param_4 != (ushort *)0x0);
          pcVar20 = pcRam08246368;
          for (iVar10 = 0; uVar13 = uRam08246378, iVar10 != 3; iVar10 = iVar10 + 1) {
            if (*pcVar20 != '\0') {
              func_0x08245e58(iVar10);
              if (param_4 == (ushort *)0x0) {
                aux_0824786e();
              }
              else {
                aux_08247842();
              }
            }
            pcVar20 = pcVar20 + 1;
          }
        }
        else {
          if (param_3 != 0x4d) {
            return 0;
          }
          uVar1 = *param_4;
          uVar13 = func_0x0821e5e0();
          puVar4 = puRam08246340;
          fVar22 = (float)VectorSignedToFloat((uint)(byte)uVar1,(byte)(in_fpscr >> 0x16) & 3);
          fVar23 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
          uVar18 = VectorFloatToUnsigned((fVar23 * fVar22) / fRam08246358 + fRam0824635c,3);
          uStack_44 = (undefined1)uVar18;
          uVar18 = uVar18 & 0xff;
          *puRam08246338 = uStack_44;
          *puRam08246334 = uStack_44;
          aux_08245e10(*puVar4,uVar18,uVar18,0);
          uVar13 = uRam08246360;
        }
        goto code_r0x0824626e;
      }
      bVar21 = param_4 != (ushort *)0x0;
      if (bVar21 == (bool)*pcRam0824636c) {
        return 0;
      }
      func_0x082ee038(uRam0824631c,uRam08246370,2,*pcRam0824636c,bVar21);
      *pcVar5 = bVar21;
      pcVar20 = pcRam08246368;
      for (iVar10 = 0; iVar10 != 3; iVar10 = iVar10 + 1) {
        if (*pcVar20 != '\0') {
          func_0x08245e58(iVar10);
          if (param_4 == (ushort *)0x0) {
            aux_0824786e();
          }
          else {
            aux_08247842();
          }
        }
        pcVar20 = pcVar20 + 1;
      }
      if (*pcRam08246374 == '\0') {
        return 0;
      }
      uVar13 = 0x28;
      uVar15 = 1;
      uVar19 = 4;
      uVar24 = 0;
      break;
    case 2:
      if (*pcRam08246310 != '\0') {
        return 0;
      }
      if (*pcRam08246374 == '\0') {
        return 0;
      }
      if (param_4 == (ushort *)0x0) {
        func_0x0823e980(&uStack_3d,&uStack_3c);
        uVar18 = func_0x08241d04(uStack_3d,uStack_3c & 0xff,0x10);
      }
      else {
        uVar18 = (uint)*param_4;
      }
      if ((uVar18 == 0x53) || (uVar18 == 0x55)) {
code_r0x0824637c:
        if ((uVar18 - 0x53 & 0xffff) < 9) {
          switch(uVar18 - 0x53) {
          case 0:
          case 2:
            goto code_r0x082463b8;
          default:
            return 0;
          case 7:
            func_0x081d0c7c();
            return 1;
          case 8:
            func_0x081d0cc8();
            return 1;
          }
        }
        return 0;
      }
      if (*pcRam0824636c == '\0') {
        return 0;
      }
      if (0xb < uVar18) goto code_r0x0824637c;
      if (uVar18 < 10) {
        return 0;
      }
      if ((((*pcRam08246368 == '\0') && (pcRam08246368[1] == '\0')) && (pcRam08246368[2] == '\0'))
         && (iVar10 = func_0x0823e328(), iVar10 == 0x18)) {
        return 0;
      }
      iVar10 = func_0x08245f50();
      if ((iVar10 == 0) && (uVar18 == 10)) {
        func_0x081d0b48(1);
      }
      else {
        iVar10 = func_0x08245f9c();
        if ((iVar10 == 0) && (uVar18 == 0xb)) {
          func_0x081d0bbc(1);
        }
      }
      uVar15 = 1;
      uVar24 = 400;
      uVar19 = 2;
      uVar13 = 0x97;
      bVar21 = false;
      break;
    case 3:
      if (param_4 == (ushort *)0x0) {
        return 0;
      }
      uVar1 = *param_4;
      func_0x0823e9a8(&uStack_3e,&uStack_3d,&uStack_3c,param_3);
      if (uVar1 == 0x210) {
        if (*pbRam082466e4 < uStack_3c) {
          return 0;
        }
        uStack_3c = *pbRam082466e4 - uStack_3c;
      }
      else {
        if (uVar1 < 0x211) {
          if (uVar1 == 10) {
            func_0x081d0b48(uStack_3c & 0xff);
            uVar13 = uRam082466e8;
            uVar18 = uStack_3c;
          }
          else {
            if (uVar1 != 0xb) {
              return 0;
            }
            func_0x081d0bbc(uStack_3c & 0xff);
            uVar13 = uRam082466e0;
            uVar18 = uStack_3c;
          }
code_r0x0824626e:
          func_0x082ee038(uRam0824631c,uVar13,1,uVar18);
          return 0;
        }
        if (uVar1 != 0x211) {
          return 0;
        }
        uStack_3c = *pbRam082466e4 + uStack_3c;
        if (0x14 < uStack_3c) {
          return 0;
        }
      }
      bVar3 = (byte)uStack_3c;
      pbVar16 = pbRam082466e4;
code_r0x08246252:
      *pbVar16 = bVar3;
      func_0x08245f08();
      return 0;
    default:
      return 0;
    }
    goto code_r0x0824622c;
  }
  if (param_2 == 0x20) {
    if (param_3 == 3) {
      return 0;
    }
    if (param_3 == 2) {
      func_0x082ee038(_DAT_082468bc,_DAT_082468e0,4,param_4 != (ushort *)0x0,*_DAT_082468dc,
                      *(undefined1 *)(_DAT_082468d4 + 2),*_DAT_082468d8);
      puVar4 = _DAT_082468e4;
      if (param_4 != (ushort *)0x0) {
        if (((*pcVar8 == '\0') && (*(char *)(iVar10 + 2) == '\0')) && (*pcVar7 != '\0')) {
          aux_08247842(*_DAT_082468e4);
          uVar19 = *puVar4;
          uVar13 = func_0x0824a7d4();
          func_0x08247862(uVar19,uVar13);
        }
        *(undefined1 *)(iVar10 + 2) = 1;
        return 0;
      }
      if (((*pcVar8 == '\0') && (*(char *)(iVar10 + 2) != '\0')) && (*pcVar7 != '\0')) {
        aux_0824786e(*_DAT_082468e4);
      }
      *(undefined1 *)(iVar10 + 2) = 0;
      return 0;
    }
    if (param_4 != (ushort *)0x0) {
      if (*(char *)(_DAT_082468d4 + param_3) != '\0') {
        return 0;
      }
      *(undefined1 *)(_DAT_082468d4 + param_3) = 1;
      if (*_DAT_082468d8 == '\0') {
        return 0;
      }
      func_0x08245e58(param_3);
      aux_08247842();
      return 0;
    }
    if (*(char *)(_DAT_082468d4 + param_3) == '\0') {
      return 0;
    }
    *(undefined1 *)(_DAT_082468d4 + param_3) = 0;
    if (*_DAT_082468d8 == '\0') {
      return 0;
    }
    uVar13 = func_0x08245e58(param_3);
LAB_082461b0:
    aux_0824786e(uVar13);
    return 0;
  }
  if (param_2 != 0x24) {
    return 0;
  }
  uVar2 = (undefined1)((uint)param_4 >> 0x10);
  switch(param_3) {
  case 0:
    func_0x08245d84(0);
  case 8:
    pcVar20 = pcRam082466ec;
    for (iVar10 = 0; iVar10 != 3; iVar10 = iVar10 + 1) {
      aux_082318d4(0x20,iVar10);
      if (*pcVar20 != '\0') {
        *pcVar20 = '\0';
        func_0x08245e58(iVar10);
        aux_0824786e();
      }
      pcVar20 = pcVar20 + 1;
    }
    if (param_3 == 8) {
      aux_082318d4(0x24,9);
code_r0x08246510:
      uVar24 = 100;
      uVar13 = 9;
code_r0x082467f4:
      bVar21 = false;
      uVar15 = 0x24;
code_r0x0824657e:
      uVar19 = 3;
code_r0x0824622c:
      aux_0823181c(0,uVar19,uVar15,uVar13,bVar21,0,0,uVar24);
    }
    break;
  case 1:
    func_0x08245d84(1);
    if (((uint)param_4 & 0xff) == 1) {
      uVar13 = 0;
      if (((uint)param_4 & 0xff00) != 0) {
        uVar13 = 1;
      }
    }
    else {
      uVar13 = 2;
    }
    aux_082318d4(0x20,uVar13);
    bVar21 = true;
    goto code_r0x0824657a;
  case 2:
    func_0x08245d84(1);
    if (((uint)param_4 & 0xff) == 1) {
      uVar13 = 0;
      if (((uint)param_4 & 0xff00) != 0) {
        uVar13 = 1;
      }
    }
    else {
      uVar13 = 2;
    }
    aux_082318d4(0x20,uVar13);
    bVar21 = false;
code_r0x0824657a:
    uVar24 = 100;
    uVar15 = 0x20;
    goto code_r0x0824657e;
  case 3:
    if (param_4 != (ushort *)0x0) {
      func_0x082ee038(uRam082466dc,uRam082466f0,4,(byte)*param_4,*(byte *)((int)param_4 + 1),
                      (byte)param_4[1],*(byte *)((int)param_4 + 3));
      if ((byte)*param_4 == 1) {
        func_0x0821e5ec();
        uVar13 = uRam082466f4;
        if (*(byte *)((int)param_4 + 1) != 1) {
          uVar13 = uRam082466f8;
        }
        func_0x082ee988(uVar13,param_4,0xc);
      }
      else {
        func_0x0821e5e0();
      }
      if ((byte)*param_4 == 1) {
        iVar10 = 0;
        if (*(byte *)((int)param_4 + 1) != 0) {
          iVar10 = 1;
        }
      }
      else {
        iVar10 = 2;
      }
      uVar13 = func_0x0821e5ec();
      fVar22 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
      if (iVar10 == 2) {
        uVar13 = func_0x0821e5e0();
        fVar22 = (float)VectorUnsignedToFloat(uVar13,(byte)(in_fpscr >> 0x16) & 3);
      }
      fVar23 = (float)VectorSignedToFloat((uint)(byte)param_4[1],(byte)(in_fpscr >> 0x16) & 3);
      uVar18 = VectorFloatToUnsigned((fVar23 * fVar22) / fRam082466fc + fRam08246700,3);
      uVar13 = func_0x08245d5c((byte)*param_4,*(byte *)((int)param_4 + 1));
      uStack_44 = (undefined1)uVar18;
      fVar22 = (float)VectorSignedToFloat((uint)*(byte *)((int)param_4 + 3),
                                          (byte)(in_fpscr >> 0x16) & 3);
      uVar14 = VectorFloatToUnsigned((fVar22 * extraout_s15) / extraout_s11 + extraout_s12,3);
      aux_08245e10(uVar13,uVar18 & 0xff,uVar14 & 0xff,iVar10 != 2);
      puVar6 = puRam08246708;
      if ((byte)*param_4 != 1) {
        *puRam08246704 = uStack_44;
        *puVar6 = uStack_44;
        puVar11 = (undefined1 *)func_0x082ee408(1);
        *puVar11 = *puVar6;
        iVar10 = aux_0823181c(0,3,1,0xcc,puVar11,1,0,0);
        if (iVar10 != 0) {
          func_0x082ee4a8(puVar11);
        }
      }
    }
    break;
  case 4:
    uVar13 = func_0x08245d5c((uint)param_4 & 0xff,((uint)param_4 & 0xffff) >> 8);
    func_0x08247862(uVar13,((uint)param_4 & 0xffffff) >> 0x10);
    break;
  case 5:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    iVar12 = func_0x08240cd4(((uint)param_4 & 0xffffff) >> 0x10);
    iVar9 = iRam082468e8;
    iVar17 = *(int *)(iRam082468e8 + iVar10 * 4);
    if (iVar12 == iVar17) {
      return 0;
    }
    func_0x082ee038(_DAT_082468bc,uRam082468b8,3,iVar10,iVar12,iVar17);
    *(int *)(iVar9 + iVar10 * 4) = iVar12;
    goto code_r0x08246748;
  case 7:
    aux_082318d4(0x24,9);
    uVar13 = 9;
    uVar15 = 0x24;
    uVar19 = 3;
    uVar24 = 0;
    bVar21 = false;
    goto code_r0x0824622c;
  case 9:
    iVar10 = func_0x081cb370();
    func_0x082ee038(_DAT_082468bc,uRam082468d0,1,iVar10);
    if (iVar10 != 3) goto code_r0x08246510;
    uVar13 = 10;
    uVar24 = 0;
    goto code_r0x082467f4;
  case 10:
    func_0x08245d84(1);
    break;
  case 0xb:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    uVar14 = ((uint)param_4 & 0xffffff) >> 0x10;
    if (((uint)param_4 & 0xff0000) == 0) {
      return 0;
    }
    if (*(byte *)(iRam082468c0 + iVar10) == uVar14) {
      return 0;
    }
    *(undefined1 *)(iRam082468c0 + iVar10) = uVar2;
    uVar13 = uRam082468c4;
    goto code_r0x0824678e;
  case 0xc:
    uVar18 = ((uint)param_4 & 0xffff) >> 8;
    if (((uint)param_4 & 0xff) == 1) {
      iVar10 = 0;
      if (uVar18 != 0) {
        iVar10 = 1;
      }
    }
    else {
      iVar10 = 2;
    }
    uVar14 = ((uint)param_4 & 0xffffff) >> 0x10;
    if (((uint)param_4 & 0xff0000) == 0) {
      return 0;
    }
    if (*(byte *)(iRam082468c8 + iVar10) == uVar14) {
      return 0;
    }
    *(undefined1 *)(iRam082468c8 + iVar10) = uVar2;
    uVar13 = uRam082468cc;
code_r0x0824678e:
    func_0x082ee038(_DAT_082468bc,uVar13,2,iVar10,uVar14);
code_r0x08246748:
    uVar13 = func_0x08245d5c((uint)param_4 & 0xff,uVar18);
    func_0x08245db8(iVar10,uVar13);
  }
  return 0;
code_r0x082463b8:
  uVar18 = func_0x08241e60();
  iVar10 = func_0x0824787c();
  func_0x082ee038(uRam082466dc,uRam082466d8,2,uVar18,iVar10);
  if (3 < uVar18) {
    if (iVar10 == 0) {
      return 0;
    }
    if (uVar18 < 0x10) {
      return 0;
    }
  }
  func_0x081d0c30();
  return 1;
}


/* input 08246a02 function entry 08246a00 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool aux_08246a00(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = *_DAT_08246a14;
  if (iVar1 != 0) {
    func_0x08247862(iVar1,param_1,param_3,_DAT_08246a14,param_4);
  }
  return iVar1 != 0;
}


/* input 08246a54 function entry 08246a18 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08246a18(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  uint in_fpscr;
  float fVar4;
  float fVar5;
  uint uVar6;
  undefined4 uVar7;
  
  puVar2 = _DAT_08246a80;
  puVar1 = _DAT_08246a7c;
  *_DAT_08246a7c = (char)param_1;
  *puVar2 = (char)param_1;
  uVar7 = param_1;
  uVar3 = func_0x0821e5e0();
  fVar5 = (float)VectorSignedToFloat(param_1,(byte)(in_fpscr >> 0x16) & 3);
  fVar4 = (float)VectorUnsignedToFloat(uVar3,(byte)(in_fpscr >> 0x16) & 3);
  uVar6 = VectorFloatToUnsigned((fVar5 * fVar4) / fRam08246a84 + fRam08246a88,3);
  aux_08245e10(*_DAT_08246a8c,uVar6 & 0xff,uVar6 & 0xff,0,uVar7,param_2,param_3);
  func_0x082ee038(_DAT_08246a94,_DAT_08246a90,3,*puVar2,*puVar1,param_1);
  return;
}


/* input 08246ab4 function entry 08246a98 (created) */

undefined1 aux_08246a98(undefined4 param_1,byte *param_2,undefined4 param_3)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  bool bVar6;
  uint in_fpscr;
  float fVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  
  switch(param_1) {
  case 0:
    aux_08247842(*puRam08246bd8);
    aux_08247842(*puRam08246bdc);
    *pcRam08246be0 = '\x01';
    return 1;
  case 1:
    aux_0824786e(*puRam08246bd8);
    aux_0824786e(*puRam08246bdc);
    *pcRam08246be0 = '\0';
    break;
  case 2:
    if (*pcRam08246be0 == '\0') {
      return 0;
    }
    func_0x082478c4(*puRam08246bd8);
    break;
  case 3:
    if (*pcRam08246be0 == '\0') {
      return 0;
    }
    func_0x082478d8(*puRam08246bdc);
    break;
  case 4:
    bVar1 = *param_2;
    sVar2 = func_0x0821e5e0();
    sVar3 = func_0x0821e5e0();
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar3) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar2) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    uVar5 = 0;
    uVar10 = (undefined1)uVar8;
    uVar11 = (undefined1)uVar9;
    puVar4 = puRam08246bdc;
    goto code_r0x08246b5a;
  case 5:
    bVar1 = *param_2;
    sVar2 = func_0x0821e5ec();
    sVar3 = func_0x0821e5ec();
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar3) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar2) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    uVar5 = 1;
    uVar10 = (undefined1)uVar8;
    uVar11 = (undefined1)uVar9;
    puVar4 = puRam08246bd8;
code_r0x08246b5a:
    aux_08245e10(*puVar4,uVar11,uVar10,uVar5);
    break;
  case 7:
    bVar6 = false;
    puVar4 = puRam08246bdc;
    if (*param_2 != 0) {
      bVar6 = true;
    }
    goto code_r0x08246bc4;
  case 8:
    bVar6 = *param_2 != 0;
    puVar4 = puRam08246bd8;
code_r0x08246bc4:
    func_0x08247862(*puVar4,bVar6,param_3,puVar4,param_1,param_2,param_3);
  }
  return 1;
}


/* input 08246ace function entry 08246a98 (created) */

undefined1 aux_08246a98(undefined4 param_1,byte *param_2,undefined4 param_3)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  bool bVar6;
  uint in_fpscr;
  float fVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  
  switch(param_1) {
  case 0:
    aux_08247842(*puRam08246bd8);
    aux_08247842(*puRam08246bdc);
    *pcRam08246be0 = '\x01';
    return 1;
  case 1:
    aux_0824786e(*puRam08246bd8);
    aux_0824786e(*puRam08246bdc);
    *pcRam08246be0 = '\0';
    break;
  case 2:
    if (*pcRam08246be0 == '\0') {
      return 0;
    }
    func_0x082478c4(*puRam08246bd8);
    break;
  case 3:
    if (*pcRam08246be0 == '\0') {
      return 0;
    }
    func_0x082478d8(*puRam08246bdc);
    break;
  case 4:
    bVar1 = *param_2;
    sVar2 = func_0x0821e5e0();
    sVar3 = func_0x0821e5e0();
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar3) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar2) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    uVar5 = 0;
    uVar10 = (undefined1)uVar8;
    uVar11 = (undefined1)uVar9;
    puVar4 = puRam08246bdc;
    goto code_r0x08246b5a;
  case 5:
    bVar1 = *param_2;
    sVar2 = func_0x0821e5ec();
    sVar3 = func_0x0821e5ec();
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar3) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar2) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    uVar5 = 1;
    uVar10 = (undefined1)uVar8;
    uVar11 = (undefined1)uVar9;
    puVar4 = puRam08246bd8;
code_r0x08246b5a:
    aux_08245e10(*puVar4,uVar11,uVar10,uVar5);
    break;
  case 7:
    bVar6 = false;
    puVar4 = puRam08246bdc;
    if (*param_2 != 0) {
      bVar6 = true;
    }
    goto code_r0x08246bc4;
  case 8:
    bVar6 = *param_2 != 0;
    puVar4 = puRam08246bd8;
code_r0x08246bc4:
    func_0x08247862(*puVar4,bVar6,param_3,puVar4,param_1,param_2,param_3);
  }
  return 1;
}


/* input 08246afa function entry 08246a98 (created) */

undefined1 aux_08246a98(undefined4 param_1,byte *param_2,undefined4 param_3)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  bool bVar6;
  uint in_fpscr;
  float fVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  
  switch(param_1) {
  case 0:
    aux_08247842(*puRam08246bd8);
    aux_08247842(*puRam08246bdc);
    *pcRam08246be0 = '\x01';
    return 1;
  case 1:
    aux_0824786e(*puRam08246bd8);
    aux_0824786e(*puRam08246bdc);
    *pcRam08246be0 = '\0';
    break;
  case 2:
    if (*pcRam08246be0 == '\0') {
      return 0;
    }
    func_0x082478c4(*puRam08246bd8);
    break;
  case 3:
    if (*pcRam08246be0 == '\0') {
      return 0;
    }
    func_0x082478d8(*puRam08246bdc);
    break;
  case 4:
    bVar1 = *param_2;
    sVar2 = func_0x0821e5e0();
    sVar3 = func_0x0821e5e0();
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar3) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar2) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    uVar5 = 0;
    uVar10 = (undefined1)uVar8;
    uVar11 = (undefined1)uVar9;
    puVar4 = puRam08246bdc;
    goto code_r0x08246b5a;
  case 5:
    bVar1 = *param_2;
    sVar2 = func_0x0821e5ec();
    sVar3 = func_0x0821e5ec();
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar3) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar2) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    uVar5 = 1;
    uVar10 = (undefined1)uVar8;
    uVar11 = (undefined1)uVar9;
    puVar4 = puRam08246bd8;
code_r0x08246b5a:
    aux_08245e10(*puVar4,uVar11,uVar10,uVar5);
    break;
  case 7:
    bVar6 = false;
    puVar4 = puRam08246bdc;
    if (*param_2 != 0) {
      bVar6 = true;
    }
    goto code_r0x08246bc4;
  case 8:
    bVar6 = *param_2 != 0;
    puVar4 = puRam08246bd8;
code_r0x08246bc4:
    func_0x08247862(*puVar4,bVar6,param_3,puVar4,param_1,param_2,param_3);
  }
  return 1;
}


/* input 08246b58 function entry 08246a98 (created) */

undefined1 aux_08246a98(undefined4 param_1,byte *param_2,undefined4 param_3)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  bool bVar6;
  uint in_fpscr;
  float fVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  
  switch(param_1) {
  case 0:
    aux_08247842(*puRam08246bd8);
    aux_08247842(*puRam08246bdc);
    *pcRam08246be0 = '\x01';
    return 1;
  case 1:
    aux_0824786e(*puRam08246bd8);
    aux_0824786e(*puRam08246bdc);
    *pcRam08246be0 = '\0';
    break;
  case 2:
    if (*pcRam08246be0 == '\0') {
      return 0;
    }
    func_0x082478c4(*puRam08246bd8);
    break;
  case 3:
    if (*pcRam08246be0 == '\0') {
      return 0;
    }
    func_0x082478d8(*puRam08246bdc);
    break;
  case 4:
    bVar1 = *param_2;
    sVar2 = func_0x0821e5e0();
    sVar3 = func_0x0821e5e0();
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar3) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar2) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    uVar5 = 0;
    uVar10 = (undefined1)uVar8;
    uVar11 = (undefined1)uVar9;
    puVar4 = puRam08246bdc;
    goto code_r0x08246b5a;
  case 5:
    bVar1 = *param_2;
    sVar2 = func_0x0821e5ec();
    sVar3 = func_0x0821e5ec();
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar3) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar2) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    uVar5 = 1;
    uVar10 = (undefined1)uVar8;
    uVar11 = (undefined1)uVar9;
    puVar4 = puRam08246bd8;
code_r0x08246b5a:
    aux_08245e10(*puVar4,uVar11,uVar10,uVar5);
    break;
  case 7:
    bVar6 = false;
    puVar4 = puRam08246bdc;
    if (*param_2 != 0) {
      bVar6 = true;
    }
    goto code_r0x08246bc4;
  case 8:
    bVar6 = *param_2 != 0;
    puVar4 = puRam08246bd8;
code_r0x08246bc4:
    func_0x08247862(*puVar4,bVar6,param_3,puVar4,param_1,param_2,param_3);
  }
  return 1;
}


/* input 08246bbc function entry 08246a98 (created) */

undefined1 aux_08246a98(undefined4 param_1,byte *param_2,undefined4 param_3)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  bool bVar6;
  uint in_fpscr;
  float fVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  
  switch(param_1) {
  case 0:
    aux_08247842(*puRam08246bd8);
    aux_08247842(*puRam08246bdc);
    *pcRam08246be0 = '\x01';
    return 1;
  case 1:
    aux_0824786e(*puRam08246bd8);
    aux_0824786e(*puRam08246bdc);
    *pcRam08246be0 = '\0';
    break;
  case 2:
    if (*pcRam08246be0 == '\0') {
      return 0;
    }
    func_0x082478c4(*puRam08246bd8);
    break;
  case 3:
    if (*pcRam08246be0 == '\0') {
      return 0;
    }
    func_0x082478d8(*puRam08246bdc);
    break;
  case 4:
    bVar1 = *param_2;
    sVar2 = func_0x0821e5e0();
    sVar3 = func_0x0821e5e0();
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar3) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar2) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    uVar5 = 0;
    uVar10 = (undefined1)uVar8;
    uVar11 = (undefined1)uVar9;
    puVar4 = puRam08246bdc;
    goto code_r0x08246b5a;
  case 5:
    bVar1 = *param_2;
    sVar2 = func_0x0821e5ec();
    sVar3 = func_0x0821e5ec();
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar3) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar8 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    fVar7 = (float)VectorSignedToFloat(((int)(short)(ushort)bVar1 * (int)sVar2) / 100,
                                       (byte)(in_fpscr >> 0x16) & 3);
    uVar9 = VectorFloatToUnsigned(fVar7 + 0.5,3);
    uVar5 = 1;
    uVar10 = (undefined1)uVar8;
    uVar11 = (undefined1)uVar9;
    puVar4 = puRam08246bd8;
code_r0x08246b5a:
    aux_08245e10(*puVar4,uVar11,uVar10,uVar5);
    break;
  case 7:
    bVar6 = false;
    puVar4 = puRam08246bdc;
    if (*param_2 != 0) {
      bVar6 = true;
    }
    goto code_r0x08246bc4;
  case 8:
    bVar6 = *param_2 != 0;
    puVar4 = puRam08246bd8;
code_r0x08246bc4:
    func_0x08247862(*puVar4,bVar6,param_3,puVar4,param_1,param_2,param_3);
  }
  return 1;
}


/* input 08246c66 function entry 08246c64 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08246c64(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  
  iVar3 = 0;
  iVar2 = _DAT_08246ca4;
  while( true ) {
    if (iVar3 == 6) {
      return;
    }
    piVar1 = (int *)(iVar2 + 0x40);
    iVar2 = iVar2 + 0x44;
    if (*piVar1 == param_1) break;
    iVar3 = iVar3 + 1;
  }
  puVar4 = (undefined1 *)(iVar3 * 0x44 + _DAT_08246ca4);
  if (puVar4 == (undefined1 *)0x0) {
    return;
  }
  func_0x08246c10(2,*puVar4,param_2,iVar3,param_1,param_2,param_3);
  func_0x082ee038(_DAT_08246cac,_DAT_08246ca8,2,*puVar4,param_2);
  return;
}


/* input 08246cea function entry 08246ce8 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08246ce8(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  undefined1 uVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  
  iVar4 = 0;
  iVar3 = _DAT_08246d2c;
  while( true ) {
    if (iVar4 == 6) {
      return;
    }
    piVar1 = (int *)(iVar3 + 0x38);
    iVar3 = iVar3 + 0x44;
    if (*piVar1 == param_1) break;
    iVar4 = iVar4 + 1;
  }
  puVar5 = (undefined1 *)(iVar4 * 0x44 + _DAT_08246d2c);
  if (puVar5 == (undefined1 *)0x0) {
    return;
  }
  func_0x082ee038(_DAT_08246d34,_DAT_08246d30,2,*puVar5,param_2,param_2,param_3);
  uVar2 = *puVar5;
  puVar5 = (undefined1 *)func_0x082ee408(8);
  if (puVar5 != (undefined1 *)0x0) {
    *puVar5 = uVar2;
    *(undefined4 *)(puVar5 + 4) = param_2;
    iVar3 = aux_0823181c(0,4,0x36,1,puVar5,8,0,0);
    if (iVar3 != 0) {
      func_0x082ee4a8(puVar5);
      func_0x082eeb08(_DAT_08246c60,_DAT_08246c5c,3,uVar2,param_2,iVar3);
    }
  }
  return;
}


/* input 08246ef2 function entry 08246e98 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08246e98(char *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 uStack_6c;
  undefined1 uStack_6a;
  undefined4 uStack_68;
  char *pcStack_64;
  undefined4 uStack_60;
  undefined1 auStack_5c [64];
  undefined4 uStack_1c;
  char *pcStack_18;
  undefined2 uStack_14;
  undefined1 uStack_12;
  undefined1 uStack_11;
  
  if (param_1 == (char *)0x0) {
    return;
  }
  if (*(int *)(param_1 + 4) == 0) {
    return;
  }
  func_0x082528d0(auStack_5c,0,0x4c);
  (**(code **)(param_1 + 4))(*param_1,auStack_5c);
  uStack_1c = _DAT_08247034;
  pcStack_18 = param_1;
  cVar2 = func_0x08227f60(auStack_5c);
  param_1[0x36] = cVar2;
  func_0x08246be4(param_1,1);
  iVar3 = *(int *)(param_1 + 0x38);
  if (((iVar3 == 0) || (*(char *)(iVar3 + 7) != (char)uStack_14)) && (param_1[0x15] == '\0')) {
    if (iVar3 != 0) {
      func_0x08219328();
      param_1[0x38] = '\0';
      param_1[0x39] = '\0';
      param_1[0x3a] = '\0';
      param_1[0x3b] = '\0';
    }
    if (*param_1 == '\x02') {
      iVar3 = *(int *)(_DAT_08247038 + 0x104);
LAB_08246ef8:
      if (iVar3 != 0) {
        *(int *)(param_1 + 0x38) = iVar3;
        goto LAB_08246efe;
      }
    }
    else if (*param_1 == '\x03') {
      iVar3 = *(int *)(_DAT_08247038 + 0xc0);
      goto LAB_08246ef8;
    }
    iVar3 = func_0x082192bc((char)uStack_14,*(undefined4 *)(param_1 + 0x1c));
    *(int *)(param_1 + 0x38) = iVar3;
    if (iVar3 != 0) {
      *(undefined4 *)(iVar3 + 0x10) = _DAT_08247048;
      *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xc) = uStack_14._1_1_;
      goto LAB_08246efe;
    }
    cVar1 = param_1[0x36];
    cVar2 = *param_1;
    uVar4 = _DAT_08247044;
LAB_08246f70:
    func_0x082eeb08(_DAT_08247040,uVar4,2,cVar2,(int)cVar1);
  }
  else {
LAB_08246efe:
    if ((*(int *)(param_1 + 0x3c) == 0) && (param_1[0x15] == '\x02')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x108);
LAB_08246f14:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x3c) = iVar3;
          goto LAB_08246f1a;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 0xc4);
        goto LAB_08246f14;
      }
      uStack_6c = uStack_14;
      uStack_6a = uStack_11;
      uStack_68 = *(undefined4 *)(param_1 + 0x1c);
      uStack_60 = _DAT_0824704c;
      pcStack_64 = param_1;
      iVar3 = func_0x08233544(&uStack_6c);
      *(int *)(param_1 + 0x3c) = iVar3;
      if (iVar3 == 0) {
        func_0x082eeb08(_DAT_08247040,_DAT_08247050,2,*param_1,(int)param_1[0x36]);
      }
    }
LAB_08246f1a:
    if ((*(int *)(param_1 + 0x40) == 0) && (param_1[0x15] == '\x01')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x10c);
LAB_08246f30:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x40) = iVar3;
          goto LAB_08246f36;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 200);
        goto LAB_08246f30;
      }
      iVar3 = func_0x082190d8(uStack_12);
      *(int *)(param_1 + 0x40) = iVar3;
      if (iVar3 == 0) {
        cVar1 = param_1[0x36];
        cVar2 = *param_1;
        uVar4 = _DAT_08247054;
        goto LAB_08246f70;
      }
      *(undefined1 *)(iVar3 + 8) = uStack_12;
      *(undefined1 *)(*(int *)(param_1 + 0x40) + 0x12) = uStack_14._1_1_;
      uVar4 = _DAT_08247058;
      iVar3 = *(int *)(param_1 + 0x40);
      *(undefined4 *)(iVar3 + 0x18) = 0;
      *(undefined4 *)(iVar3 + 0x1c) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x20) = uVar4;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x24) = _DAT_0824705c;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x28) = _DAT_08247060;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x2c) = _DAT_08247064;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x30) = _DAT_08247068;
      func_0x08219250(*(undefined4 *)(param_1 + 0x40),1);
    }
LAB_08246f36:
    func_0x082ee038(_DAT_08247040,_DAT_0824703c,2,*param_1,(int)param_1[0x36]);
  }
  return;
}


/* input 08246f0e function entry 08246e98 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08246e98(char *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 uStack_6c;
  undefined1 uStack_6a;
  undefined4 uStack_68;
  char *pcStack_64;
  undefined4 uStack_60;
  undefined1 auStack_5c [64];
  undefined4 uStack_1c;
  char *pcStack_18;
  undefined2 uStack_14;
  undefined1 uStack_12;
  undefined1 uStack_11;
  
  if (param_1 == (char *)0x0) {
    return;
  }
  if (*(int *)(param_1 + 4) == 0) {
    return;
  }
  func_0x082528d0(auStack_5c,0,0x4c);
  (**(code **)(param_1 + 4))(*param_1,auStack_5c);
  uStack_1c = _DAT_08247034;
  pcStack_18 = param_1;
  cVar2 = func_0x08227f60(auStack_5c);
  param_1[0x36] = cVar2;
  func_0x08246be4(param_1,1);
  iVar3 = *(int *)(param_1 + 0x38);
  if (((iVar3 == 0) || (*(char *)(iVar3 + 7) != (char)uStack_14)) && (param_1[0x15] == '\0')) {
    if (iVar3 != 0) {
      func_0x08219328();
      param_1[0x38] = '\0';
      param_1[0x39] = '\0';
      param_1[0x3a] = '\0';
      param_1[0x3b] = '\0';
    }
    if (*param_1 == '\x02') {
      iVar3 = *(int *)(_DAT_08247038 + 0x104);
LAB_08246ef8:
      if (iVar3 != 0) {
        *(int *)(param_1 + 0x38) = iVar3;
        goto LAB_08246efe;
      }
    }
    else if (*param_1 == '\x03') {
      iVar3 = *(int *)(_DAT_08247038 + 0xc0);
      goto LAB_08246ef8;
    }
    iVar3 = func_0x082192bc((char)uStack_14,*(undefined4 *)(param_1 + 0x1c));
    *(int *)(param_1 + 0x38) = iVar3;
    if (iVar3 != 0) {
      *(undefined4 *)(iVar3 + 0x10) = _DAT_08247048;
      *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xc) = uStack_14._1_1_;
      goto LAB_08246efe;
    }
    cVar1 = param_1[0x36];
    cVar2 = *param_1;
    uVar4 = _DAT_08247044;
LAB_08246f70:
    func_0x082eeb08(_DAT_08247040,uVar4,2,cVar2,(int)cVar1);
  }
  else {
LAB_08246efe:
    if ((*(int *)(param_1 + 0x3c) == 0) && (param_1[0x15] == '\x02')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x108);
LAB_08246f14:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x3c) = iVar3;
          goto LAB_08246f1a;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 0xc4);
        goto LAB_08246f14;
      }
      uStack_6c = uStack_14;
      uStack_6a = uStack_11;
      uStack_68 = *(undefined4 *)(param_1 + 0x1c);
      uStack_60 = _DAT_0824704c;
      pcStack_64 = param_1;
      iVar3 = func_0x08233544(&uStack_6c);
      *(int *)(param_1 + 0x3c) = iVar3;
      if (iVar3 == 0) {
        func_0x082eeb08(_DAT_08247040,_DAT_08247050,2,*param_1,(int)param_1[0x36]);
      }
    }
LAB_08246f1a:
    if ((*(int *)(param_1 + 0x40) == 0) && (param_1[0x15] == '\x01')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x10c);
LAB_08246f30:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x40) = iVar3;
          goto LAB_08246f36;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 200);
        goto LAB_08246f30;
      }
      iVar3 = func_0x082190d8(uStack_12);
      *(int *)(param_1 + 0x40) = iVar3;
      if (iVar3 == 0) {
        cVar1 = param_1[0x36];
        cVar2 = *param_1;
        uVar4 = _DAT_08247054;
        goto LAB_08246f70;
      }
      *(undefined1 *)(iVar3 + 8) = uStack_12;
      *(undefined1 *)(*(int *)(param_1 + 0x40) + 0x12) = uStack_14._1_1_;
      uVar4 = _DAT_08247058;
      iVar3 = *(int *)(param_1 + 0x40);
      *(undefined4 *)(iVar3 + 0x18) = 0;
      *(undefined4 *)(iVar3 + 0x1c) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x20) = uVar4;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x24) = _DAT_0824705c;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x28) = _DAT_08247060;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x2c) = _DAT_08247064;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x30) = _DAT_08247068;
      func_0x08219250(*(undefined4 *)(param_1 + 0x40),1);
    }
LAB_08246f36:
    func_0x082ee038(_DAT_08247040,_DAT_0824703c,2,*param_1,(int)param_1[0x36]);
  }
  return;
}


/* input 08246f2a function entry 08246e98 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08246e98(char *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 uStack_6c;
  undefined1 uStack_6a;
  undefined4 uStack_68;
  char *pcStack_64;
  undefined4 uStack_60;
  undefined1 auStack_5c [64];
  undefined4 uStack_1c;
  char *pcStack_18;
  undefined2 uStack_14;
  undefined1 uStack_12;
  undefined1 uStack_11;
  
  if (param_1 == (char *)0x0) {
    return;
  }
  if (*(int *)(param_1 + 4) == 0) {
    return;
  }
  func_0x082528d0(auStack_5c,0,0x4c);
  (**(code **)(param_1 + 4))(*param_1,auStack_5c);
  uStack_1c = _DAT_08247034;
  pcStack_18 = param_1;
  cVar2 = func_0x08227f60(auStack_5c);
  param_1[0x36] = cVar2;
  func_0x08246be4(param_1,1);
  iVar3 = *(int *)(param_1 + 0x38);
  if (((iVar3 == 0) || (*(char *)(iVar3 + 7) != (char)uStack_14)) && (param_1[0x15] == '\0')) {
    if (iVar3 != 0) {
      func_0x08219328();
      param_1[0x38] = '\0';
      param_1[0x39] = '\0';
      param_1[0x3a] = '\0';
      param_1[0x3b] = '\0';
    }
    if (*param_1 == '\x02') {
      iVar3 = *(int *)(_DAT_08247038 + 0x104);
LAB_08246ef8:
      if (iVar3 != 0) {
        *(int *)(param_1 + 0x38) = iVar3;
        goto LAB_08246efe;
      }
    }
    else if (*param_1 == '\x03') {
      iVar3 = *(int *)(_DAT_08247038 + 0xc0);
      goto LAB_08246ef8;
    }
    iVar3 = func_0x082192bc((char)uStack_14,*(undefined4 *)(param_1 + 0x1c));
    *(int *)(param_1 + 0x38) = iVar3;
    if (iVar3 != 0) {
      *(undefined4 *)(iVar3 + 0x10) = _DAT_08247048;
      *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xc) = uStack_14._1_1_;
      goto LAB_08246efe;
    }
    cVar1 = param_1[0x36];
    cVar2 = *param_1;
    uVar4 = _DAT_08247044;
LAB_08246f70:
    func_0x082eeb08(_DAT_08247040,uVar4,2,cVar2,(int)cVar1);
  }
  else {
LAB_08246efe:
    if ((*(int *)(param_1 + 0x3c) == 0) && (param_1[0x15] == '\x02')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x108);
LAB_08246f14:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x3c) = iVar3;
          goto LAB_08246f1a;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 0xc4);
        goto LAB_08246f14;
      }
      uStack_6c = uStack_14;
      uStack_6a = uStack_11;
      uStack_68 = *(undefined4 *)(param_1 + 0x1c);
      uStack_60 = _DAT_0824704c;
      pcStack_64 = param_1;
      iVar3 = func_0x08233544(&uStack_6c);
      *(int *)(param_1 + 0x3c) = iVar3;
      if (iVar3 == 0) {
        func_0x082eeb08(_DAT_08247040,_DAT_08247050,2,*param_1,(int)param_1[0x36]);
      }
    }
LAB_08246f1a:
    if ((*(int *)(param_1 + 0x40) == 0) && (param_1[0x15] == '\x01')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x10c);
LAB_08246f30:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x40) = iVar3;
          goto LAB_08246f36;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 200);
        goto LAB_08246f30;
      }
      iVar3 = func_0x082190d8(uStack_12);
      *(int *)(param_1 + 0x40) = iVar3;
      if (iVar3 == 0) {
        cVar1 = param_1[0x36];
        cVar2 = *param_1;
        uVar4 = _DAT_08247054;
        goto LAB_08246f70;
      }
      *(undefined1 *)(iVar3 + 8) = uStack_12;
      *(undefined1 *)(*(int *)(param_1 + 0x40) + 0x12) = uStack_14._1_1_;
      uVar4 = _DAT_08247058;
      iVar3 = *(int *)(param_1 + 0x40);
      *(undefined4 *)(iVar3 + 0x18) = 0;
      *(undefined4 *)(iVar3 + 0x1c) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x20) = uVar4;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x24) = _DAT_0824705c;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x28) = _DAT_08247060;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x2c) = _DAT_08247064;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x30) = _DAT_08247068;
      func_0x08219250(*(undefined4 *)(param_1 + 0x40),1);
    }
LAB_08246f36:
    func_0x082ee038(_DAT_08247040,_DAT_0824703c,2,*param_1,(int)param_1[0x36]);
  }
  return;
}


/* input 08246f4e function entry 08246e98 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08246e98(char *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 uStack_6c;
  undefined1 uStack_6a;
  undefined4 uStack_68;
  char *pcStack_64;
  undefined4 uStack_60;
  undefined1 auStack_5c [64];
  undefined4 uStack_1c;
  char *pcStack_18;
  undefined2 uStack_14;
  undefined1 uStack_12;
  undefined1 uStack_11;
  
  if (param_1 == (char *)0x0) {
    return;
  }
  if (*(int *)(param_1 + 4) == 0) {
    return;
  }
  func_0x082528d0(auStack_5c,0,0x4c);
  (**(code **)(param_1 + 4))(*param_1,auStack_5c);
  uStack_1c = _DAT_08247034;
  pcStack_18 = param_1;
  cVar2 = func_0x08227f60(auStack_5c);
  param_1[0x36] = cVar2;
  func_0x08246be4(param_1,1);
  iVar3 = *(int *)(param_1 + 0x38);
  if (((iVar3 == 0) || (*(char *)(iVar3 + 7) != (char)uStack_14)) && (param_1[0x15] == '\0')) {
    if (iVar3 != 0) {
      func_0x08219328();
      param_1[0x38] = '\0';
      param_1[0x39] = '\0';
      param_1[0x3a] = '\0';
      param_1[0x3b] = '\0';
    }
    if (*param_1 == '\x02') {
      iVar3 = *(int *)(_DAT_08247038 + 0x104);
LAB_08246ef8:
      if (iVar3 != 0) {
        *(int *)(param_1 + 0x38) = iVar3;
        goto LAB_08246efe;
      }
    }
    else if (*param_1 == '\x03') {
      iVar3 = *(int *)(_DAT_08247038 + 0xc0);
      goto LAB_08246ef8;
    }
    iVar3 = func_0x082192bc((char)uStack_14,*(undefined4 *)(param_1 + 0x1c));
    *(int *)(param_1 + 0x38) = iVar3;
    if (iVar3 != 0) {
      *(undefined4 *)(iVar3 + 0x10) = _DAT_08247048;
      *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xc) = uStack_14._1_1_;
      goto LAB_08246efe;
    }
    cVar1 = param_1[0x36];
    cVar2 = *param_1;
    uVar4 = _DAT_08247044;
LAB_08246f70:
    func_0x082eeb08(_DAT_08247040,uVar4,2,cVar2,(int)cVar1);
  }
  else {
LAB_08246efe:
    if ((*(int *)(param_1 + 0x3c) == 0) && (param_1[0x15] == '\x02')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x108);
LAB_08246f14:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x3c) = iVar3;
          goto LAB_08246f1a;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 0xc4);
        goto LAB_08246f14;
      }
      uStack_6c = uStack_14;
      uStack_6a = uStack_11;
      uStack_68 = *(undefined4 *)(param_1 + 0x1c);
      uStack_60 = _DAT_0824704c;
      pcStack_64 = param_1;
      iVar3 = func_0x08233544(&uStack_6c);
      *(int *)(param_1 + 0x3c) = iVar3;
      if (iVar3 == 0) {
        func_0x082eeb08(_DAT_08247040,_DAT_08247050,2,*param_1,(int)param_1[0x36]);
      }
    }
LAB_08246f1a:
    if ((*(int *)(param_1 + 0x40) == 0) && (param_1[0x15] == '\x01')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x10c);
LAB_08246f30:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x40) = iVar3;
          goto LAB_08246f36;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 200);
        goto LAB_08246f30;
      }
      iVar3 = func_0x082190d8(uStack_12);
      *(int *)(param_1 + 0x40) = iVar3;
      if (iVar3 == 0) {
        cVar1 = param_1[0x36];
        cVar2 = *param_1;
        uVar4 = _DAT_08247054;
        goto LAB_08246f70;
      }
      *(undefined1 *)(iVar3 + 8) = uStack_12;
      *(undefined1 *)(*(int *)(param_1 + 0x40) + 0x12) = uStack_14._1_1_;
      uVar4 = _DAT_08247058;
      iVar3 = *(int *)(param_1 + 0x40);
      *(undefined4 *)(iVar3 + 0x18) = 0;
      *(undefined4 *)(iVar3 + 0x1c) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x20) = uVar4;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x24) = _DAT_0824705c;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x28) = _DAT_08247060;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x2c) = _DAT_08247064;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x30) = _DAT_08247068;
      func_0x08219250(*(undefined4 *)(param_1 + 0x40),1);
    }
LAB_08246f36:
    func_0x082ee038(_DAT_08247040,_DAT_0824703c,2,*param_1,(int)param_1[0x36]);
  }
  return;
}


/* input 08246f8c function entry 08246e98 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08246e98(char *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 uStack_6c;
  undefined1 uStack_6a;
  undefined4 uStack_68;
  char *pcStack_64;
  undefined4 uStack_60;
  undefined1 auStack_5c [64];
  undefined4 uStack_1c;
  char *pcStack_18;
  undefined2 uStack_14;
  undefined1 uStack_12;
  undefined1 uStack_11;
  
  if (param_1 == (char *)0x0) {
    return;
  }
  if (*(int *)(param_1 + 4) == 0) {
    return;
  }
  func_0x082528d0(auStack_5c,0,0x4c);
  (**(code **)(param_1 + 4))(*param_1,auStack_5c);
  uStack_1c = _DAT_08247034;
  pcStack_18 = param_1;
  cVar2 = func_0x08227f60(auStack_5c);
  param_1[0x36] = cVar2;
  func_0x08246be4(param_1,1);
  iVar3 = *(int *)(param_1 + 0x38);
  if (((iVar3 == 0) || (*(char *)(iVar3 + 7) != (char)uStack_14)) && (param_1[0x15] == '\0')) {
    if (iVar3 != 0) {
      func_0x08219328();
      param_1[0x38] = '\0';
      param_1[0x39] = '\0';
      param_1[0x3a] = '\0';
      param_1[0x3b] = '\0';
    }
    if (*param_1 == '\x02') {
      iVar3 = *(int *)(_DAT_08247038 + 0x104);
LAB_08246ef8:
      if (iVar3 != 0) {
        *(int *)(param_1 + 0x38) = iVar3;
        goto LAB_08246efe;
      }
    }
    else if (*param_1 == '\x03') {
      iVar3 = *(int *)(_DAT_08247038 + 0xc0);
      goto LAB_08246ef8;
    }
    iVar3 = func_0x082192bc((char)uStack_14,*(undefined4 *)(param_1 + 0x1c));
    *(int *)(param_1 + 0x38) = iVar3;
    if (iVar3 != 0) {
      *(undefined4 *)(iVar3 + 0x10) = _DAT_08247048;
      *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xc) = uStack_14._1_1_;
      goto LAB_08246efe;
    }
    cVar1 = param_1[0x36];
    cVar2 = *param_1;
    uVar4 = _DAT_08247044;
LAB_08246f70:
    func_0x082eeb08(_DAT_08247040,uVar4,2,cVar2,(int)cVar1);
  }
  else {
LAB_08246efe:
    if ((*(int *)(param_1 + 0x3c) == 0) && (param_1[0x15] == '\x02')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x108);
LAB_08246f14:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x3c) = iVar3;
          goto LAB_08246f1a;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 0xc4);
        goto LAB_08246f14;
      }
      uStack_6c = uStack_14;
      uStack_6a = uStack_11;
      uStack_68 = *(undefined4 *)(param_1 + 0x1c);
      uStack_60 = _DAT_0824704c;
      pcStack_64 = param_1;
      iVar3 = func_0x08233544(&uStack_6c);
      *(int *)(param_1 + 0x3c) = iVar3;
      if (iVar3 == 0) {
        func_0x082eeb08(_DAT_08247040,_DAT_08247050,2,*param_1,(int)param_1[0x36]);
      }
    }
LAB_08246f1a:
    if ((*(int *)(param_1 + 0x40) == 0) && (param_1[0x15] == '\x01')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x10c);
LAB_08246f30:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x40) = iVar3;
          goto LAB_08246f36;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 200);
        goto LAB_08246f30;
      }
      iVar3 = func_0x082190d8(uStack_12);
      *(int *)(param_1 + 0x40) = iVar3;
      if (iVar3 == 0) {
        cVar1 = param_1[0x36];
        cVar2 = *param_1;
        uVar4 = _DAT_08247054;
        goto LAB_08246f70;
      }
      *(undefined1 *)(iVar3 + 8) = uStack_12;
      *(undefined1 *)(*(int *)(param_1 + 0x40) + 0x12) = uStack_14._1_1_;
      uVar4 = _DAT_08247058;
      iVar3 = *(int *)(param_1 + 0x40);
      *(undefined4 *)(iVar3 + 0x18) = 0;
      *(undefined4 *)(iVar3 + 0x1c) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x20) = uVar4;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x24) = _DAT_0824705c;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x28) = _DAT_08247060;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x2c) = _DAT_08247064;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x30) = _DAT_08247068;
      func_0x08219250(*(undefined4 *)(param_1 + 0x40),1);
    }
LAB_08246f36:
    func_0x082ee038(_DAT_08247040,_DAT_0824703c,2,*param_1,(int)param_1[0x36]);
  }
  return;
}


/* input 08246fd2 function entry 08246e98 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08246e98(char *param_1)

{
  char cVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 uStack_6c;
  undefined1 uStack_6a;
  undefined4 uStack_68;
  char *pcStack_64;
  undefined4 uStack_60;
  undefined1 auStack_5c [64];
  undefined4 uStack_1c;
  char *pcStack_18;
  undefined2 uStack_14;
  undefined1 uStack_12;
  undefined1 uStack_11;
  
  if (param_1 == (char *)0x0) {
    return;
  }
  if (*(int *)(param_1 + 4) == 0) {
    return;
  }
  func_0x082528d0(auStack_5c,0,0x4c);
  (**(code **)(param_1 + 4))(*param_1,auStack_5c);
  uStack_1c = _DAT_08247034;
  pcStack_18 = param_1;
  cVar2 = func_0x08227f60(auStack_5c);
  param_1[0x36] = cVar2;
  func_0x08246be4(param_1,1);
  iVar3 = *(int *)(param_1 + 0x38);
  if (((iVar3 == 0) || (*(char *)(iVar3 + 7) != (char)uStack_14)) && (param_1[0x15] == '\0')) {
    if (iVar3 != 0) {
      func_0x08219328();
      param_1[0x38] = '\0';
      param_1[0x39] = '\0';
      param_1[0x3a] = '\0';
      param_1[0x3b] = '\0';
    }
    if (*param_1 == '\x02') {
      iVar3 = *(int *)(_DAT_08247038 + 0x104);
LAB_08246ef8:
      if (iVar3 != 0) {
        *(int *)(param_1 + 0x38) = iVar3;
        goto LAB_08246efe;
      }
    }
    else if (*param_1 == '\x03') {
      iVar3 = *(int *)(_DAT_08247038 + 0xc0);
      goto LAB_08246ef8;
    }
    iVar3 = func_0x082192bc((char)uStack_14,*(undefined4 *)(param_1 + 0x1c));
    *(int *)(param_1 + 0x38) = iVar3;
    if (iVar3 != 0) {
      *(undefined4 *)(iVar3 + 0x10) = _DAT_08247048;
      *(undefined1 *)(*(int *)(param_1 + 0x38) + 0xc) = uStack_14._1_1_;
      goto LAB_08246efe;
    }
    cVar1 = param_1[0x36];
    cVar2 = *param_1;
    uVar4 = _DAT_08247044;
LAB_08246f70:
    func_0x082eeb08(_DAT_08247040,uVar4,2,cVar2,(int)cVar1);
  }
  else {
LAB_08246efe:
    if ((*(int *)(param_1 + 0x3c) == 0) && (param_1[0x15] == '\x02')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x108);
LAB_08246f14:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x3c) = iVar3;
          goto LAB_08246f1a;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 0xc4);
        goto LAB_08246f14;
      }
      uStack_6c = uStack_14;
      uStack_6a = uStack_11;
      uStack_68 = *(undefined4 *)(param_1 + 0x1c);
      uStack_60 = _DAT_0824704c;
      pcStack_64 = param_1;
      iVar3 = func_0x08233544(&uStack_6c);
      *(int *)(param_1 + 0x3c) = iVar3;
      if (iVar3 == 0) {
        func_0x082eeb08(_DAT_08247040,_DAT_08247050,2,*param_1,(int)param_1[0x36]);
      }
    }
LAB_08246f1a:
    if ((*(int *)(param_1 + 0x40) == 0) && (param_1[0x15] == '\x01')) {
      if (*param_1 == '\x02') {
        iVar3 = *(int *)(_DAT_08247038 + 0x10c);
LAB_08246f30:
        if (iVar3 != 0) {
          *(int *)(param_1 + 0x40) = iVar3;
          goto LAB_08246f36;
        }
      }
      else if (*param_1 == '\x03') {
        iVar3 = *(int *)(_DAT_08247038 + 200);
        goto LAB_08246f30;
      }
      iVar3 = func_0x082190d8(uStack_12);
      *(int *)(param_1 + 0x40) = iVar3;
      if (iVar3 == 0) {
        cVar1 = param_1[0x36];
        cVar2 = *param_1;
        uVar4 = _DAT_08247054;
        goto LAB_08246f70;
      }
      *(undefined1 *)(iVar3 + 8) = uStack_12;
      *(undefined1 *)(*(int *)(param_1 + 0x40) + 0x12) = uStack_14._1_1_;
      uVar4 = _DAT_08247058;
      iVar3 = *(int *)(param_1 + 0x40);
      *(undefined4 *)(iVar3 + 0x18) = 0;
      *(undefined4 *)(iVar3 + 0x1c) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x20) = uVar4;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x24) = _DAT_0824705c;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x28) = _DAT_08247060;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x2c) = _DAT_08247064;
      *(undefined4 *)(*(int *)(param_1 + 0x40) + 0x30) = _DAT_08247068;
      func_0x08219250(*(undefined4 *)(param_1 + 0x40),1);
    }
LAB_08246f36:
    func_0x082ee038(_DAT_08247040,_DAT_0824703c,2,*param_1,(int)param_1[0x36]);
  }
  return;
}


/* input 08247188 function entry 0824716c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0824716c(undefined4 param_1,int param_2,int param_3,byte *param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  byte bVar13;
  undefined1 *puVar14;
  bool bVar15;
  bool bVar16;
  
  uVar2 = uRam082477f8;
  uVar3 = uRam082474a4;
  iVar8 = _DAT_08247494;
  if (param_2 == 0) {
    if (param_3 != 0) {
      return 0;
    }
    func_0x082528d0(_DAT_08247494,0,0x198);
    func_0x082ee038(_DAT_08247498,_DAT_0824749c,0);
    return 1;
  }
  if (param_2 != 0x36) {
    return 0;
  }
  if (param_4 == (byte *)0x0) {
    return 0;
  }
  uVar12 = (uint)*param_4;
  iVar11 = _DAT_08247494 + uVar12 * 0x44;
  iVar9 = iVar11;
  switch(param_3) {
  case 0:
    bVar13 = param_4[4];
    if (bVar13 == 0) {
      func_0x08246d4c(iVar11);
      iVar9 = func_0x08241b4c();
      if ((*(char *)(iVar9 + 4) != '\0') && (iVar9 = func_0x0824a7d4(), iVar9 == 0)) {
        func_0x08221d28();
      }
      func_0x08246be4(iVar11,4);
      if (*(char *)(iVar8 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0);
      }
    }
    else if (bVar13 == 2) {
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0,1);
      }
      if ((*(byte *)(iVar8 + 0xac) == 6) || (*(char *)(iVar8 + 0xf0) == '\x06')) {
        bVar15 = true;
      }
      else {
        bVar15 = *(char *)(uVar12 * 0x44 + iVar8 + 0x24) == '\x06';
      }
      cVar1 = *(char *)(iVar8 + uVar12 * 0x44);
      if (*(char *)(iVar8 + uVar12 * 0x44 + 0x37) != '\0') {
        bVar15 = true;
      }
      if (cVar1 == '\x02') {
        if (*(byte *)(iVar8 + 0xf0) < 3) {
          bVar16 = true;
        }
        else {
          bVar16 = false;
        }
      }
      else {
        bVar16 = true;
        if (cVar1 == '\x03') {
          bVar16 = *(byte *)(iVar8 + 0xac) < 3;
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\0') {
        if (bVar16) {
          func_0x08219508(*(undefined4 *)(iVar9 + 0x38));
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x08219388(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x38));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\x01') {
        if (bVar16) {
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),3);
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),1);
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x082191a8(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x40));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if ((*(char *)(iVar9 + 0x15) == '\x02') &&
         (func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),5,1), bVar15)) {
        func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),2,0);
      }
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x15) == -1) {
        func_0x08246be4(iVar11,2);
      }
    }
    if ((bVar13 & 0xfd) != 0) {
      return 0;
    }
    goto code_r0x082471d4;
  case 1:
    bVar13 = param_4[4];
    if (bVar13 < 4) {
      switch(bVar13) {
      case 0:
        goto code_r0x08247368;
      case 1:
        iVar9 = _DAT_08247494 + uVar12 * 0x44;
        *(undefined1 *)(iVar9 + 0x37) = 1;
        func_0x08219388(*(undefined4 *)(iVar9 + 0x38));
        if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(iVar8 + 0xac) == '\x03') {
            *(undefined1 *)(iVar8 + 0xbf) = 1;
            goto code_r0x082473f8;
          }
          goto code_r0x08247400;
        }
        goto code_r0x08247410;
      case 2:
        goto code_r0x08247416;
      case 3:
        iVar7 = _DAT_08247494 + uVar12 * 0x44;
        if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
            *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
            func_0x08246be4(uVar3,6);
            func_0x082280c8((int)*(char *)(iVar8 + 0xbe));
          }
          iVar9 = iRam082474a8;
          if (*(char *)(iVar8 + 0xf0) != '\x04') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x103) = 1;
          func_0x08246be4(iVar9,6);
          func_0x082280c8((int)*(char *)(iVar8 + 0x102));
          return 0;
        }
        if (*(char *)(iVar7 + 0x24) == '\x05') {
          return 0;
        }
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) != '\x03') goto code_r0x08247700;
        bVar13 = *(byte *)(iVar7 + 0x35);
code_r0x082474c8:
        *(byte *)(iVar7 + 0x35) = bVar13 + 1;
        *(undefined1 *)(iVar7 + (uint)bVar13 + 0x25) = 2;
code_r0x082474d4:
        uVar3 = 6;
        goto code_r0x08247440;
      default:
        goto LAB_0824717a;
      }
    }
    if (bVar13 != 0x11) {
      return 0;
    }
code_r0x08247368:
    iVar9 = _DAT_08247494 + uVar12 * 0x44;
    if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
      if ((*(char *)(_DAT_08247494 + 0xac) == '\x03') || (*(char *)(_DAT_08247494 + 0xbf) != '\0'))
      {
        func_0x08246be4(uRam082474a4,3);
        func_0x0822803c((int)*(char *)(iVar8 + 0xbe));
        *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      }
      if ((*(char *)(iVar8 + 0xf0) != '\x03') && (*(char *)(iVar8 + 0x103) == '\0')) {
        return 0;
      }
      func_0x08246be4(iRam082474a8,3);
      func_0x0822803c((int)*(char *)(iVar8 + 0x102));
      *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      return 0;
    }
    *(undefined1 *)(iVar9 + 0x37) = 0;
    func_0x08246be4(iVar11,3);
    cVar1 = *(char *)(iVar9 + 0x36);
    break;
  case 2:
    switch(param_4[4]) {
    case 0:
      goto code_r0x08247368;
    case 1:
code_r0x08247416:
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (4 < *(byte *)(_DAT_08247494 + 0xac)) {
          func_0x08246be4(uRam082474a4,2);
        }
        if (*(byte *)(iVar8 + 0xf0) < 5) {
          return 0;
        }
        uVar3 = 2;
        iVar11 = iRam082474a8;
        goto code_r0x08247440;
      }
      break;
    case 2:
      *(undefined1 *)(_DAT_08247494 + uVar12 * 0x44 + 0x37) = 1;
      if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(iVar8 + 0xac) == '\x03') {
          *(undefined1 *)(iVar8 + 0xbf) = 1;
code_r0x082473f8:
          func_0x08246be4(iVar11,2);
        }
code_r0x08247400:
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          return 0;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      break;
    case 3:
      iVar7 = _DAT_08247494 + uVar12 * 0x44;
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
          *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
          func_0x08246be4(uVar2,6);
          func_0x08246e88(iVar11,2);
        }
        else if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          *(byte *)(iVar7 + 0x35) = bVar13 + 1;
          *(undefined1 *)((uint)bVar13 + iVar7 + 0x25) = 2;
          func_0x08246be4(iVar11,6);
        }
        iVar9 = iRam082477fc;
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          iVar8 = uVar12 * 0x44 + iVar8;
          if (*(char *)(iVar8 + 0x24) != '\x03') {
            return 0;
          }
          bVar13 = *(byte *)(iVar8 + 0x35);
code_r0x082476d0:
          *(byte *)(iVar8 + 0x35) = bVar13 + 1;
          *(undefined1 *)(iVar8 + (uint)bVar13 + 0x25) = 2;
          goto code_r0x082474d4;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      else {
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          goto code_r0x082474c8;
        }
      }
code_r0x08247700:
      func_0x08246be4(iVar9,6);
      uVar3 = 2;
      goto code_r0x082471d6;
    default:
      return 0;
    }
code_r0x08247410:
    uVar3 = 2;
code_r0x08247440:
    func_0x08246be4(iVar11,uVar3);
    return 0;
  case 3:
    iVar9 = uVar12 * 0x44 + _DAT_08247494;
    bVar13 = param_4[4];
    uVar10 = (uint)*(byte *)(iVar9 + 0x25);
    func_0x082ee038(uRam082477f0,uRam082477ec,4,bVar13,*(undefined1 *)(iVar9 + 0x24),
                    *(undefined1 *)(iVar9 + 0x35),uVar10);
    uVar6 = (uint)*(byte *)(iVar9 + 0x35);
    if ((uVar6 != 0) && (bVar13 < 4)) {
      if (0xf < uVar6) {
        return 0;
      }
      *(byte *)(iVar9 + 0x35) = *(byte *)(iVar9 + 0x35) + 1;
      *(byte *)(iVar9 + uVar6 + 0x25) = bVar13;
      return 0;
    }
    if (bVar13 == 7) {
      if (uVar6 == 0) {
        return 0;
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      bVar13 = *(byte *)(iVar9 + 0x25);
      *(char *)(iVar9 + 0x35) = (char)(uVar6 - 1);
      func_0x082ee038(uRam082477f0,uRam082477f4,3,bVar13,uVar6 - 1 & 0xff,bVar13,uVar10);
      bVar5 = *(byte *)(iVar9 + 0x35);
      puVar14 = (undefined1 *)(uVar12 * 0x44 + 0x25 + iVar8);
      for (uVar10 = 0; (uVar10 < bVar5 && (uVar10 != 0xf)); uVar10 = uVar10 + 1) {
        *puVar14 = puVar14[1];
        puVar14 = puVar14 + 1;
      }
    }
    switch(bVar13) {
    case 0:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar8 + 0x24) != '\0') goto code_r0x082475b6;
      aux_08246e98(iVar11);
      break;
    case 1:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(byte *)(iVar8 + 0x24) - 1 < 2) {
        func_0x0824706c(iVar11);
        return 0;
      }
      if (*(byte *)(iVar8 + 0x24) - 3 < 2) {
        return 0;
      }
      goto code_r0x082475b6;
    case 2:
      iVar8 = uVar12 * 0x44 + iVar8;
      if ((*(byte *)(iVar8 + 0x24) == 4) || (bVar5 = *(byte *)(iVar8 + 0x24) & 0xfb, bVar5 == 2)) {
        func_0x08247104(iVar11);
        return 0;
      }
      if (bVar5 == 1) {
        return 0;
      }
code_r0x082475b6:
      bVar5 = *(byte *)(iVar8 + 0x35);
      *(byte *)(iVar8 + 0x35) = bVar5 + 1;
      *(byte *)(iVar8 + (uint)bVar5 + 0x25) = bVar13;
      return 0;
    case 3:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (1 < *(byte *)(iVar8 + 0x24) - 1) goto code_r0x082475b6;
      func_0x0824714e(iVar11);
      break;
    case 4:
    case 5:
    case 6:
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x24) != '\x04') {
        return 0;
      }
      func_0x08246d4c(iVar11);
      return 0;
    default:
      return 0;
    }
code_r0x082471d4:
    uVar3 = 7;
code_r0x082471d6:
    func_0x08246e88(iVar11,uVar3);
    return 0;
  case 4:
    uVar10 = *(uint *)(param_4 + 4);
    if ((uVar10 & 0xff0000) == 0) {
      if ((uVar10 & 0xfc) == 0) {
        switch(uVar10 & 0xff) {
        case 0:
          goto code_r0x08247782;
        case 1:
          func_0x08246be4(iVar11,2);
          uVar3 = 2;
          goto code_r0x082477aa;
        case 2:
          goto code_r0x08247410;
        case 3:
          iVar8 = uVar12 * 0x44 + _DAT_08247494;
          if (*(char *)(iVar8 + 0x24) == '\x05') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x37) = 1;
          if (*(char *)(iVar8 + 0x24) == '\x03') {
            bVar13 = *(byte *)(iVar8 + 0x35);
            goto code_r0x082476d0;
          }
          goto code_r0x08247700;
        default:
          return 0;
        }
      }
      if ((uVar10 & 0xff) != 0x11) {
        return 0;
      }
code_r0x08247782:
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        uVar4 = 1;
        uVar3 = 4;
        uVar2 = *(undefined4 *)(iVar8 + 0x3c);
        goto code_r0x08247792;
      }
    }
    else {
      if ((uVar10 & 0xffffff) >> 0x10 != 1) {
        return 0;
      }
      if ((uVar10 & 0xff) != 0) {
        if ((uVar10 & 0xff) != 2) {
          return 0;
        }
        func_0x08246be4(iVar11,2);
        uVar3 = 1;
code_r0x082477aa:
        uVar4 = 0;
        uVar2 = *(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x3c);
code_r0x08247792:
        func_0x082335ac(uVar2,uVar3,uVar4);
        return 0;
      }
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      cVar1 = *(char *)(_DAT_08247494 + uVar12 * 0x44);
      if (cVar1 != '\0') {
        if (cVar1 != '\x01') {
          return 0;
        }
        uVar3 = 4;
        goto code_r0x08247440;
      }
    }
    cVar1 = *(char *)(iVar8 + 0x36);
    break;
  default:
    goto LAB_0824717a;
  }
  func_0x0822803c((int)cVar1);
LAB_0824717a:
  return 0;
}


/* input 082471a8 function entry 0824716c (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0824716c(undefined4 param_1,int param_2,int param_3,byte *param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  byte bVar13;
  undefined1 *puVar14;
  bool bVar15;
  bool bVar16;
  
  uVar2 = uRam082477f8;
  uVar3 = uRam082474a4;
  iVar8 = _DAT_08247494;
  if (param_2 == 0) {
    if (param_3 != 0) {
      return 0;
    }
    func_0x082528d0(_DAT_08247494,0,0x198);
    func_0x082ee038(_DAT_08247498,_DAT_0824749c,0);
    return 1;
  }
  if (param_2 != 0x36) {
    return 0;
  }
  if (param_4 == (byte *)0x0) {
    return 0;
  }
  uVar12 = (uint)*param_4;
  iVar11 = _DAT_08247494 + uVar12 * 0x44;
  iVar9 = iVar11;
  switch(param_3) {
  case 0:
    bVar13 = param_4[4];
    if (bVar13 == 0) {
      func_0x08246d4c(iVar11);
      iVar9 = func_0x08241b4c();
      if ((*(char *)(iVar9 + 4) != '\0') && (iVar9 = func_0x0824a7d4(), iVar9 == 0)) {
        func_0x08221d28();
      }
      func_0x08246be4(iVar11,4);
      if (*(char *)(iVar8 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0);
      }
    }
    else if (bVar13 == 2) {
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0,1);
      }
      if ((*(byte *)(iVar8 + 0xac) == 6) || (*(char *)(iVar8 + 0xf0) == '\x06')) {
        bVar15 = true;
      }
      else {
        bVar15 = *(char *)(uVar12 * 0x44 + iVar8 + 0x24) == '\x06';
      }
      cVar1 = *(char *)(iVar8 + uVar12 * 0x44);
      if (*(char *)(iVar8 + uVar12 * 0x44 + 0x37) != '\0') {
        bVar15 = true;
      }
      if (cVar1 == '\x02') {
        if (*(byte *)(iVar8 + 0xf0) < 3) {
          bVar16 = true;
        }
        else {
          bVar16 = false;
        }
      }
      else {
        bVar16 = true;
        if (cVar1 == '\x03') {
          bVar16 = *(byte *)(iVar8 + 0xac) < 3;
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\0') {
        if (bVar16) {
          func_0x08219508(*(undefined4 *)(iVar9 + 0x38));
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x08219388(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x38));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\x01') {
        if (bVar16) {
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),3);
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),1);
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x082191a8(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x40));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if ((*(char *)(iVar9 + 0x15) == '\x02') &&
         (func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),5,1), bVar15)) {
        func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),2,0);
      }
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x15) == -1) {
        func_0x08246be4(iVar11,2);
      }
    }
    if ((bVar13 & 0xfd) != 0) {
      return 0;
    }
    goto code_r0x082471d4;
  case 1:
    bVar13 = param_4[4];
    if (bVar13 < 4) {
      switch(bVar13) {
      case 0:
        goto code_r0x08247368;
      case 1:
        iVar9 = _DAT_08247494 + uVar12 * 0x44;
        *(undefined1 *)(iVar9 + 0x37) = 1;
        func_0x08219388(*(undefined4 *)(iVar9 + 0x38));
        if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(iVar8 + 0xac) == '\x03') {
            *(undefined1 *)(iVar8 + 0xbf) = 1;
            goto code_r0x082473f8;
          }
          goto code_r0x08247400;
        }
        goto code_r0x08247410;
      case 2:
        goto code_r0x08247416;
      case 3:
        iVar7 = _DAT_08247494 + uVar12 * 0x44;
        if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
            *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
            func_0x08246be4(uVar3,6);
            func_0x082280c8((int)*(char *)(iVar8 + 0xbe));
          }
          iVar9 = iRam082474a8;
          if (*(char *)(iVar8 + 0xf0) != '\x04') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x103) = 1;
          func_0x08246be4(iVar9,6);
          func_0x082280c8((int)*(char *)(iVar8 + 0x102));
          return 0;
        }
        if (*(char *)(iVar7 + 0x24) == '\x05') {
          return 0;
        }
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) != '\x03') goto code_r0x08247700;
        bVar13 = *(byte *)(iVar7 + 0x35);
code_r0x082474c8:
        *(byte *)(iVar7 + 0x35) = bVar13 + 1;
        *(undefined1 *)(iVar7 + (uint)bVar13 + 0x25) = 2;
code_r0x082474d4:
        uVar3 = 6;
        goto code_r0x08247440;
      default:
        goto LAB_0824717a;
      }
    }
    if (bVar13 != 0x11) {
      return 0;
    }
code_r0x08247368:
    iVar9 = _DAT_08247494 + uVar12 * 0x44;
    if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
      if ((*(char *)(_DAT_08247494 + 0xac) == '\x03') || (*(char *)(_DAT_08247494 + 0xbf) != '\0'))
      {
        func_0x08246be4(uRam082474a4,3);
        func_0x0822803c((int)*(char *)(iVar8 + 0xbe));
        *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      }
      if ((*(char *)(iVar8 + 0xf0) != '\x03') && (*(char *)(iVar8 + 0x103) == '\0')) {
        return 0;
      }
      func_0x08246be4(iRam082474a8,3);
      func_0x0822803c((int)*(char *)(iVar8 + 0x102));
      *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      return 0;
    }
    *(undefined1 *)(iVar9 + 0x37) = 0;
    func_0x08246be4(iVar11,3);
    cVar1 = *(char *)(iVar9 + 0x36);
    break;
  case 2:
    switch(param_4[4]) {
    case 0:
      goto code_r0x08247368;
    case 1:
code_r0x08247416:
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (4 < *(byte *)(_DAT_08247494 + 0xac)) {
          func_0x08246be4(uRam082474a4,2);
        }
        if (*(byte *)(iVar8 + 0xf0) < 5) {
          return 0;
        }
        uVar3 = 2;
        iVar11 = iRam082474a8;
        goto code_r0x08247440;
      }
      break;
    case 2:
      *(undefined1 *)(_DAT_08247494 + uVar12 * 0x44 + 0x37) = 1;
      if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(iVar8 + 0xac) == '\x03') {
          *(undefined1 *)(iVar8 + 0xbf) = 1;
code_r0x082473f8:
          func_0x08246be4(iVar11,2);
        }
code_r0x08247400:
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          return 0;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      break;
    case 3:
      iVar7 = _DAT_08247494 + uVar12 * 0x44;
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
          *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
          func_0x08246be4(uVar2,6);
          func_0x08246e88(iVar11,2);
        }
        else if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          *(byte *)(iVar7 + 0x35) = bVar13 + 1;
          *(undefined1 *)((uint)bVar13 + iVar7 + 0x25) = 2;
          func_0x08246be4(iVar11,6);
        }
        iVar9 = iRam082477fc;
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          iVar8 = uVar12 * 0x44 + iVar8;
          if (*(char *)(iVar8 + 0x24) != '\x03') {
            return 0;
          }
          bVar13 = *(byte *)(iVar8 + 0x35);
code_r0x082476d0:
          *(byte *)(iVar8 + 0x35) = bVar13 + 1;
          *(undefined1 *)(iVar8 + (uint)bVar13 + 0x25) = 2;
          goto code_r0x082474d4;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      else {
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          goto code_r0x082474c8;
        }
      }
code_r0x08247700:
      func_0x08246be4(iVar9,6);
      uVar3 = 2;
      goto code_r0x082471d6;
    default:
      return 0;
    }
code_r0x08247410:
    uVar3 = 2;
code_r0x08247440:
    func_0x08246be4(iVar11,uVar3);
    return 0;
  case 3:
    iVar9 = uVar12 * 0x44 + _DAT_08247494;
    bVar13 = param_4[4];
    uVar10 = (uint)*(byte *)(iVar9 + 0x25);
    func_0x082ee038(uRam082477f0,uRam082477ec,4,bVar13,*(undefined1 *)(iVar9 + 0x24),
                    *(undefined1 *)(iVar9 + 0x35),uVar10);
    uVar6 = (uint)*(byte *)(iVar9 + 0x35);
    if ((uVar6 != 0) && (bVar13 < 4)) {
      if (0xf < uVar6) {
        return 0;
      }
      *(byte *)(iVar9 + 0x35) = *(byte *)(iVar9 + 0x35) + 1;
      *(byte *)(iVar9 + uVar6 + 0x25) = bVar13;
      return 0;
    }
    if (bVar13 == 7) {
      if (uVar6 == 0) {
        return 0;
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      bVar13 = *(byte *)(iVar9 + 0x25);
      *(char *)(iVar9 + 0x35) = (char)(uVar6 - 1);
      func_0x082ee038(uRam082477f0,uRam082477f4,3,bVar13,uVar6 - 1 & 0xff,bVar13,uVar10);
      bVar5 = *(byte *)(iVar9 + 0x35);
      puVar14 = (undefined1 *)(uVar12 * 0x44 + 0x25 + iVar8);
      for (uVar10 = 0; (uVar10 < bVar5 && (uVar10 != 0xf)); uVar10 = uVar10 + 1) {
        *puVar14 = puVar14[1];
        puVar14 = puVar14 + 1;
      }
    }
    switch(bVar13) {
    case 0:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar8 + 0x24) != '\0') goto code_r0x082475b6;
      aux_08246e98(iVar11);
      break;
    case 1:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(byte *)(iVar8 + 0x24) - 1 < 2) {
        func_0x0824706c(iVar11);
        return 0;
      }
      if (*(byte *)(iVar8 + 0x24) - 3 < 2) {
        return 0;
      }
      goto code_r0x082475b6;
    case 2:
      iVar8 = uVar12 * 0x44 + iVar8;
      if ((*(byte *)(iVar8 + 0x24) == 4) || (bVar5 = *(byte *)(iVar8 + 0x24) & 0xfb, bVar5 == 2)) {
        func_0x08247104(iVar11);
        return 0;
      }
      if (bVar5 == 1) {
        return 0;
      }
code_r0x082475b6:
      bVar5 = *(byte *)(iVar8 + 0x35);
      *(byte *)(iVar8 + 0x35) = bVar5 + 1;
      *(byte *)(iVar8 + (uint)bVar5 + 0x25) = bVar13;
      return 0;
    case 3:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (1 < *(byte *)(iVar8 + 0x24) - 1) goto code_r0x082475b6;
      func_0x0824714e(iVar11);
      break;
    case 4:
    case 5:
    case 6:
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x24) != '\x04') {
        return 0;
      }
      func_0x08246d4c(iVar11);
      return 0;
    default:
      return 0;
    }
code_r0x082471d4:
    uVar3 = 7;
code_r0x082471d6:
    func_0x08246e88(iVar11,uVar3);
    return 0;
  case 4:
    uVar10 = *(uint *)(param_4 + 4);
    if ((uVar10 & 0xff0000) == 0) {
      if ((uVar10 & 0xfc) == 0) {
        switch(uVar10 & 0xff) {
        case 0:
          goto code_r0x08247782;
        case 1:
          func_0x08246be4(iVar11,2);
          uVar3 = 2;
          goto code_r0x082477aa;
        case 2:
          goto code_r0x08247410;
        case 3:
          iVar8 = uVar12 * 0x44 + _DAT_08247494;
          if (*(char *)(iVar8 + 0x24) == '\x05') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x37) = 1;
          if (*(char *)(iVar8 + 0x24) == '\x03') {
            bVar13 = *(byte *)(iVar8 + 0x35);
            goto code_r0x082476d0;
          }
          goto code_r0x08247700;
        default:
          return 0;
        }
      }
      if ((uVar10 & 0xff) != 0x11) {
        return 0;
      }
code_r0x08247782:
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        uVar4 = 1;
        uVar3 = 4;
        uVar2 = *(undefined4 *)(iVar8 + 0x3c);
        goto code_r0x08247792;
      }
    }
    else {
      if ((uVar10 & 0xffffff) >> 0x10 != 1) {
        return 0;
      }
      if ((uVar10 & 0xff) != 0) {
        if ((uVar10 & 0xff) != 2) {
          return 0;
        }
        func_0x08246be4(iVar11,2);
        uVar3 = 1;
code_r0x082477aa:
        uVar4 = 0;
        uVar2 = *(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x3c);
code_r0x08247792:
        func_0x082335ac(uVar2,uVar3,uVar4);
        return 0;
      }
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      cVar1 = *(char *)(_DAT_08247494 + uVar12 * 0x44);
      if (cVar1 != '\0') {
        if (cVar1 != '\x01') {
          return 0;
        }
        uVar3 = 4;
        goto code_r0x08247440;
      }
    }
    cVar1 = *(char *)(iVar8 + 0x36);
    break;
  default:
    goto LAB_0824717a;
  }
  func_0x0822803c((int)cVar1);
LAB_0824717a:
  return 0;
}


/* input 08247388 function entry 0824716c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0824716c(undefined4 param_1,int param_2,int param_3,byte *param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  byte bVar13;
  undefined1 *puVar14;
  bool bVar15;
  bool bVar16;
  
  uVar2 = uRam082477f8;
  uVar3 = uRam082474a4;
  iVar8 = _DAT_08247494;
  if (param_2 == 0) {
    if (param_3 != 0) {
      return 0;
    }
    func_0x082528d0(_DAT_08247494,0,0x198);
    func_0x082ee038(_DAT_08247498,_DAT_0824749c,0);
    return 1;
  }
  if (param_2 != 0x36) {
    return 0;
  }
  if (param_4 == (byte *)0x0) {
    return 0;
  }
  uVar12 = (uint)*param_4;
  iVar11 = _DAT_08247494 + uVar12 * 0x44;
  iVar9 = iVar11;
  switch(param_3) {
  case 0:
    bVar13 = param_4[4];
    if (bVar13 == 0) {
      func_0x08246d4c(iVar11);
      iVar9 = func_0x08241b4c();
      if ((*(char *)(iVar9 + 4) != '\0') && (iVar9 = func_0x0824a7d4(), iVar9 == 0)) {
        func_0x08221d28();
      }
      func_0x08246be4(iVar11,4);
      if (*(char *)(iVar8 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0);
      }
    }
    else if (bVar13 == 2) {
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0,1);
      }
      if ((*(byte *)(iVar8 + 0xac) == 6) || (*(char *)(iVar8 + 0xf0) == '\x06')) {
        bVar15 = true;
      }
      else {
        bVar15 = *(char *)(uVar12 * 0x44 + iVar8 + 0x24) == '\x06';
      }
      cVar1 = *(char *)(iVar8 + uVar12 * 0x44);
      if (*(char *)(iVar8 + uVar12 * 0x44 + 0x37) != '\0') {
        bVar15 = true;
      }
      if (cVar1 == '\x02') {
        if (*(byte *)(iVar8 + 0xf0) < 3) {
          bVar16 = true;
        }
        else {
          bVar16 = false;
        }
      }
      else {
        bVar16 = true;
        if (cVar1 == '\x03') {
          bVar16 = *(byte *)(iVar8 + 0xac) < 3;
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\0') {
        if (bVar16) {
          func_0x08219508(*(undefined4 *)(iVar9 + 0x38));
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x08219388(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x38));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\x01') {
        if (bVar16) {
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),3);
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),1);
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x082191a8(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x40));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if ((*(char *)(iVar9 + 0x15) == '\x02') &&
         (func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),5,1), bVar15)) {
        func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),2,0);
      }
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x15) == -1) {
        func_0x08246be4(iVar11,2);
      }
    }
    if ((bVar13 & 0xfd) != 0) {
      return 0;
    }
    goto code_r0x082471d4;
  case 1:
    bVar13 = param_4[4];
    if (bVar13 < 4) {
      switch(bVar13) {
      case 0:
        goto code_r0x08247368;
      case 1:
        iVar9 = _DAT_08247494 + uVar12 * 0x44;
        *(undefined1 *)(iVar9 + 0x37) = 1;
        func_0x08219388(*(undefined4 *)(iVar9 + 0x38));
        if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(iVar8 + 0xac) == '\x03') {
            *(undefined1 *)(iVar8 + 0xbf) = 1;
            goto code_r0x082473f8;
          }
          goto code_r0x08247400;
        }
        goto code_r0x08247410;
      case 2:
        goto code_r0x08247416;
      case 3:
        iVar7 = _DAT_08247494 + uVar12 * 0x44;
        if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
            *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
            func_0x08246be4(uVar3,6);
            func_0x082280c8((int)*(char *)(iVar8 + 0xbe));
          }
          iVar9 = iRam082474a8;
          if (*(char *)(iVar8 + 0xf0) != '\x04') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x103) = 1;
          func_0x08246be4(iVar9,6);
          func_0x082280c8((int)*(char *)(iVar8 + 0x102));
          return 0;
        }
        if (*(char *)(iVar7 + 0x24) == '\x05') {
          return 0;
        }
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) != '\x03') goto code_r0x08247700;
        bVar13 = *(byte *)(iVar7 + 0x35);
code_r0x082474c8:
        *(byte *)(iVar7 + 0x35) = bVar13 + 1;
        *(undefined1 *)(iVar7 + (uint)bVar13 + 0x25) = 2;
code_r0x082474d4:
        uVar3 = 6;
        goto code_r0x08247440;
      default:
        goto LAB_0824717a;
      }
    }
    if (bVar13 != 0x11) {
      return 0;
    }
code_r0x08247368:
    iVar9 = _DAT_08247494 + uVar12 * 0x44;
    if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
      if ((*(char *)(_DAT_08247494 + 0xac) == '\x03') || (*(char *)(_DAT_08247494 + 0xbf) != '\0'))
      {
        func_0x08246be4(uRam082474a4,3);
        func_0x0822803c((int)*(char *)(iVar8 + 0xbe));
        *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      }
      if ((*(char *)(iVar8 + 0xf0) != '\x03') && (*(char *)(iVar8 + 0x103) == '\0')) {
        return 0;
      }
      func_0x08246be4(iRam082474a8,3);
      func_0x0822803c((int)*(char *)(iVar8 + 0x102));
      *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      return 0;
    }
    *(undefined1 *)(iVar9 + 0x37) = 0;
    func_0x08246be4(iVar11,3);
    cVar1 = *(char *)(iVar9 + 0x36);
    break;
  case 2:
    switch(param_4[4]) {
    case 0:
      goto code_r0x08247368;
    case 1:
code_r0x08247416:
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (4 < *(byte *)(_DAT_08247494 + 0xac)) {
          func_0x08246be4(uRam082474a4,2);
        }
        if (*(byte *)(iVar8 + 0xf0) < 5) {
          return 0;
        }
        uVar3 = 2;
        iVar11 = iRam082474a8;
        goto code_r0x08247440;
      }
      break;
    case 2:
      *(undefined1 *)(_DAT_08247494 + uVar12 * 0x44 + 0x37) = 1;
      if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(iVar8 + 0xac) == '\x03') {
          *(undefined1 *)(iVar8 + 0xbf) = 1;
code_r0x082473f8:
          func_0x08246be4(iVar11,2);
        }
code_r0x08247400:
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          return 0;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      break;
    case 3:
      iVar7 = _DAT_08247494 + uVar12 * 0x44;
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
          *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
          func_0x08246be4(uVar2,6);
          func_0x08246e88(iVar11,2);
        }
        else if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          *(byte *)(iVar7 + 0x35) = bVar13 + 1;
          *(undefined1 *)((uint)bVar13 + iVar7 + 0x25) = 2;
          func_0x08246be4(iVar11,6);
        }
        iVar9 = iRam082477fc;
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          iVar8 = uVar12 * 0x44 + iVar8;
          if (*(char *)(iVar8 + 0x24) != '\x03') {
            return 0;
          }
          bVar13 = *(byte *)(iVar8 + 0x35);
code_r0x082476d0:
          *(byte *)(iVar8 + 0x35) = bVar13 + 1;
          *(undefined1 *)(iVar8 + (uint)bVar13 + 0x25) = 2;
          goto code_r0x082474d4;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      else {
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          goto code_r0x082474c8;
        }
      }
code_r0x08247700:
      func_0x08246be4(iVar9,6);
      uVar3 = 2;
      goto code_r0x082471d6;
    default:
      return 0;
    }
code_r0x08247410:
    uVar3 = 2;
code_r0x08247440:
    func_0x08246be4(iVar11,uVar3);
    return 0;
  case 3:
    iVar9 = uVar12 * 0x44 + _DAT_08247494;
    bVar13 = param_4[4];
    uVar10 = (uint)*(byte *)(iVar9 + 0x25);
    func_0x082ee038(uRam082477f0,uRam082477ec,4,bVar13,*(undefined1 *)(iVar9 + 0x24),
                    *(undefined1 *)(iVar9 + 0x35),uVar10);
    uVar6 = (uint)*(byte *)(iVar9 + 0x35);
    if ((uVar6 != 0) && (bVar13 < 4)) {
      if (0xf < uVar6) {
        return 0;
      }
      *(byte *)(iVar9 + 0x35) = *(byte *)(iVar9 + 0x35) + 1;
      *(byte *)(iVar9 + uVar6 + 0x25) = bVar13;
      return 0;
    }
    if (bVar13 == 7) {
      if (uVar6 == 0) {
        return 0;
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      bVar13 = *(byte *)(iVar9 + 0x25);
      *(char *)(iVar9 + 0x35) = (char)(uVar6 - 1);
      func_0x082ee038(uRam082477f0,uRam082477f4,3,bVar13,uVar6 - 1 & 0xff,bVar13,uVar10);
      bVar5 = *(byte *)(iVar9 + 0x35);
      puVar14 = (undefined1 *)(uVar12 * 0x44 + 0x25 + iVar8);
      for (uVar10 = 0; (uVar10 < bVar5 && (uVar10 != 0xf)); uVar10 = uVar10 + 1) {
        *puVar14 = puVar14[1];
        puVar14 = puVar14 + 1;
      }
    }
    switch(bVar13) {
    case 0:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar8 + 0x24) != '\0') goto code_r0x082475b6;
      aux_08246e98(iVar11);
      break;
    case 1:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(byte *)(iVar8 + 0x24) - 1 < 2) {
        func_0x0824706c(iVar11);
        return 0;
      }
      if (*(byte *)(iVar8 + 0x24) - 3 < 2) {
        return 0;
      }
      goto code_r0x082475b6;
    case 2:
      iVar8 = uVar12 * 0x44 + iVar8;
      if ((*(byte *)(iVar8 + 0x24) == 4) || (bVar5 = *(byte *)(iVar8 + 0x24) & 0xfb, bVar5 == 2)) {
        func_0x08247104(iVar11);
        return 0;
      }
      if (bVar5 == 1) {
        return 0;
      }
code_r0x082475b6:
      bVar5 = *(byte *)(iVar8 + 0x35);
      *(byte *)(iVar8 + 0x35) = bVar5 + 1;
      *(byte *)(iVar8 + (uint)bVar5 + 0x25) = bVar13;
      return 0;
    case 3:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (1 < *(byte *)(iVar8 + 0x24) - 1) goto code_r0x082475b6;
      func_0x0824714e(iVar11);
      break;
    case 4:
    case 5:
    case 6:
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x24) != '\x04') {
        return 0;
      }
      func_0x08246d4c(iVar11);
      return 0;
    default:
      return 0;
    }
code_r0x082471d4:
    uVar3 = 7;
code_r0x082471d6:
    func_0x08246e88(iVar11,uVar3);
    return 0;
  case 4:
    uVar10 = *(uint *)(param_4 + 4);
    if ((uVar10 & 0xff0000) == 0) {
      if ((uVar10 & 0xfc) == 0) {
        switch(uVar10 & 0xff) {
        case 0:
          goto code_r0x08247782;
        case 1:
          func_0x08246be4(iVar11,2);
          uVar3 = 2;
          goto code_r0x082477aa;
        case 2:
          goto code_r0x08247410;
        case 3:
          iVar8 = uVar12 * 0x44 + _DAT_08247494;
          if (*(char *)(iVar8 + 0x24) == '\x05') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x37) = 1;
          if (*(char *)(iVar8 + 0x24) == '\x03') {
            bVar13 = *(byte *)(iVar8 + 0x35);
            goto code_r0x082476d0;
          }
          goto code_r0x08247700;
        default:
          return 0;
        }
      }
      if ((uVar10 & 0xff) != 0x11) {
        return 0;
      }
code_r0x08247782:
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        uVar4 = 1;
        uVar3 = 4;
        uVar2 = *(undefined4 *)(iVar8 + 0x3c);
        goto code_r0x08247792;
      }
    }
    else {
      if ((uVar10 & 0xffffff) >> 0x10 != 1) {
        return 0;
      }
      if ((uVar10 & 0xff) != 0) {
        if ((uVar10 & 0xff) != 2) {
          return 0;
        }
        func_0x08246be4(iVar11,2);
        uVar3 = 1;
code_r0x082477aa:
        uVar4 = 0;
        uVar2 = *(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x3c);
code_r0x08247792:
        func_0x082335ac(uVar2,uVar3,uVar4);
        return 0;
      }
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      cVar1 = *(char *)(_DAT_08247494 + uVar12 * 0x44);
      if (cVar1 != '\0') {
        if (cVar1 != '\x01') {
          return 0;
        }
        uVar3 = 4;
        goto code_r0x08247440;
      }
    }
    cVar1 = *(char *)(iVar8 + 0x36);
    break;
  default:
    goto LAB_0824717a;
  }
  func_0x0822803c((int)cVar1);
LAB_0824717a:
  return 0;
}


/* input 082473b6 function entry 0824716c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0824716c(undefined4 param_1,int param_2,int param_3,byte *param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  byte bVar13;
  undefined1 *puVar14;
  bool bVar15;
  bool bVar16;
  
  uVar2 = uRam082477f8;
  uVar3 = uRam082474a4;
  iVar8 = _DAT_08247494;
  if (param_2 == 0) {
    if (param_3 != 0) {
      return 0;
    }
    func_0x082528d0(_DAT_08247494,0,0x198);
    func_0x082ee038(_DAT_08247498,_DAT_0824749c,0);
    return 1;
  }
  if (param_2 != 0x36) {
    return 0;
  }
  if (param_4 == (byte *)0x0) {
    return 0;
  }
  uVar12 = (uint)*param_4;
  iVar11 = _DAT_08247494 + uVar12 * 0x44;
  iVar9 = iVar11;
  switch(param_3) {
  case 0:
    bVar13 = param_4[4];
    if (bVar13 == 0) {
      func_0x08246d4c(iVar11);
      iVar9 = func_0x08241b4c();
      if ((*(char *)(iVar9 + 4) != '\0') && (iVar9 = func_0x0824a7d4(), iVar9 == 0)) {
        func_0x08221d28();
      }
      func_0x08246be4(iVar11,4);
      if (*(char *)(iVar8 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0);
      }
    }
    else if (bVar13 == 2) {
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0,1);
      }
      if ((*(byte *)(iVar8 + 0xac) == 6) || (*(char *)(iVar8 + 0xf0) == '\x06')) {
        bVar15 = true;
      }
      else {
        bVar15 = *(char *)(uVar12 * 0x44 + iVar8 + 0x24) == '\x06';
      }
      cVar1 = *(char *)(iVar8 + uVar12 * 0x44);
      if (*(char *)(iVar8 + uVar12 * 0x44 + 0x37) != '\0') {
        bVar15 = true;
      }
      if (cVar1 == '\x02') {
        if (*(byte *)(iVar8 + 0xf0) < 3) {
          bVar16 = true;
        }
        else {
          bVar16 = false;
        }
      }
      else {
        bVar16 = true;
        if (cVar1 == '\x03') {
          bVar16 = *(byte *)(iVar8 + 0xac) < 3;
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\0') {
        if (bVar16) {
          func_0x08219508(*(undefined4 *)(iVar9 + 0x38));
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x08219388(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x38));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\x01') {
        if (bVar16) {
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),3);
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),1);
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x082191a8(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x40));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if ((*(char *)(iVar9 + 0x15) == '\x02') &&
         (func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),5,1), bVar15)) {
        func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),2,0);
      }
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x15) == -1) {
        func_0x08246be4(iVar11,2);
      }
    }
    if ((bVar13 & 0xfd) != 0) {
      return 0;
    }
    goto code_r0x082471d4;
  case 1:
    bVar13 = param_4[4];
    if (bVar13 < 4) {
      switch(bVar13) {
      case 0:
        goto code_r0x08247368;
      case 1:
        iVar9 = _DAT_08247494 + uVar12 * 0x44;
        *(undefined1 *)(iVar9 + 0x37) = 1;
        func_0x08219388(*(undefined4 *)(iVar9 + 0x38));
        if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(iVar8 + 0xac) == '\x03') {
            *(undefined1 *)(iVar8 + 0xbf) = 1;
            goto code_r0x082473f8;
          }
          goto code_r0x08247400;
        }
        goto code_r0x08247410;
      case 2:
        goto code_r0x08247416;
      case 3:
        iVar7 = _DAT_08247494 + uVar12 * 0x44;
        if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
            *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
            func_0x08246be4(uVar3,6);
            func_0x082280c8((int)*(char *)(iVar8 + 0xbe));
          }
          iVar9 = iRam082474a8;
          if (*(char *)(iVar8 + 0xf0) != '\x04') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x103) = 1;
          func_0x08246be4(iVar9,6);
          func_0x082280c8((int)*(char *)(iVar8 + 0x102));
          return 0;
        }
        if (*(char *)(iVar7 + 0x24) == '\x05') {
          return 0;
        }
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) != '\x03') goto code_r0x08247700;
        bVar13 = *(byte *)(iVar7 + 0x35);
code_r0x082474c8:
        *(byte *)(iVar7 + 0x35) = bVar13 + 1;
        *(undefined1 *)(iVar7 + (uint)bVar13 + 0x25) = 2;
code_r0x082474d4:
        uVar3 = 6;
        goto code_r0x08247440;
      default:
        goto LAB_0824717a;
      }
    }
    if (bVar13 != 0x11) {
      return 0;
    }
code_r0x08247368:
    iVar9 = _DAT_08247494 + uVar12 * 0x44;
    if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
      if ((*(char *)(_DAT_08247494 + 0xac) == '\x03') || (*(char *)(_DAT_08247494 + 0xbf) != '\0'))
      {
        func_0x08246be4(uRam082474a4,3);
        func_0x0822803c((int)*(char *)(iVar8 + 0xbe));
        *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      }
      if ((*(char *)(iVar8 + 0xf0) != '\x03') && (*(char *)(iVar8 + 0x103) == '\0')) {
        return 0;
      }
      func_0x08246be4(iRam082474a8,3);
      func_0x0822803c((int)*(char *)(iVar8 + 0x102));
      *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      return 0;
    }
    *(undefined1 *)(iVar9 + 0x37) = 0;
    func_0x08246be4(iVar11,3);
    cVar1 = *(char *)(iVar9 + 0x36);
    break;
  case 2:
    switch(param_4[4]) {
    case 0:
      goto code_r0x08247368;
    case 1:
code_r0x08247416:
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (4 < *(byte *)(_DAT_08247494 + 0xac)) {
          func_0x08246be4(uRam082474a4,2);
        }
        if (*(byte *)(iVar8 + 0xf0) < 5) {
          return 0;
        }
        uVar3 = 2;
        iVar11 = iRam082474a8;
        goto code_r0x08247440;
      }
      break;
    case 2:
      *(undefined1 *)(_DAT_08247494 + uVar12 * 0x44 + 0x37) = 1;
      if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(iVar8 + 0xac) == '\x03') {
          *(undefined1 *)(iVar8 + 0xbf) = 1;
code_r0x082473f8:
          func_0x08246be4(iVar11,2);
        }
code_r0x08247400:
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          return 0;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      break;
    case 3:
      iVar7 = _DAT_08247494 + uVar12 * 0x44;
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
          *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
          func_0x08246be4(uVar2,6);
          func_0x08246e88(iVar11,2);
        }
        else if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          *(byte *)(iVar7 + 0x35) = bVar13 + 1;
          *(undefined1 *)((uint)bVar13 + iVar7 + 0x25) = 2;
          func_0x08246be4(iVar11,6);
        }
        iVar9 = iRam082477fc;
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          iVar8 = uVar12 * 0x44 + iVar8;
          if (*(char *)(iVar8 + 0x24) != '\x03') {
            return 0;
          }
          bVar13 = *(byte *)(iVar8 + 0x35);
code_r0x082476d0:
          *(byte *)(iVar8 + 0x35) = bVar13 + 1;
          *(undefined1 *)(iVar8 + (uint)bVar13 + 0x25) = 2;
          goto code_r0x082474d4;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      else {
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          goto code_r0x082474c8;
        }
      }
code_r0x08247700:
      func_0x08246be4(iVar9,6);
      uVar3 = 2;
      goto code_r0x082471d6;
    default:
      return 0;
    }
code_r0x08247410:
    uVar3 = 2;
code_r0x08247440:
    func_0x08246be4(iVar11,uVar3);
    return 0;
  case 3:
    iVar9 = uVar12 * 0x44 + _DAT_08247494;
    bVar13 = param_4[4];
    uVar10 = (uint)*(byte *)(iVar9 + 0x25);
    func_0x082ee038(uRam082477f0,uRam082477ec,4,bVar13,*(undefined1 *)(iVar9 + 0x24),
                    *(undefined1 *)(iVar9 + 0x35),uVar10);
    uVar6 = (uint)*(byte *)(iVar9 + 0x35);
    if ((uVar6 != 0) && (bVar13 < 4)) {
      if (0xf < uVar6) {
        return 0;
      }
      *(byte *)(iVar9 + 0x35) = *(byte *)(iVar9 + 0x35) + 1;
      *(byte *)(iVar9 + uVar6 + 0x25) = bVar13;
      return 0;
    }
    if (bVar13 == 7) {
      if (uVar6 == 0) {
        return 0;
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      bVar13 = *(byte *)(iVar9 + 0x25);
      *(char *)(iVar9 + 0x35) = (char)(uVar6 - 1);
      func_0x082ee038(uRam082477f0,uRam082477f4,3,bVar13,uVar6 - 1 & 0xff,bVar13,uVar10);
      bVar5 = *(byte *)(iVar9 + 0x35);
      puVar14 = (undefined1 *)(uVar12 * 0x44 + 0x25 + iVar8);
      for (uVar10 = 0; (uVar10 < bVar5 && (uVar10 != 0xf)); uVar10 = uVar10 + 1) {
        *puVar14 = puVar14[1];
        puVar14 = puVar14 + 1;
      }
    }
    switch(bVar13) {
    case 0:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar8 + 0x24) != '\0') goto code_r0x082475b6;
      aux_08246e98(iVar11);
      break;
    case 1:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(byte *)(iVar8 + 0x24) - 1 < 2) {
        func_0x0824706c(iVar11);
        return 0;
      }
      if (*(byte *)(iVar8 + 0x24) - 3 < 2) {
        return 0;
      }
      goto code_r0x082475b6;
    case 2:
      iVar8 = uVar12 * 0x44 + iVar8;
      if ((*(byte *)(iVar8 + 0x24) == 4) || (bVar5 = *(byte *)(iVar8 + 0x24) & 0xfb, bVar5 == 2)) {
        func_0x08247104(iVar11);
        return 0;
      }
      if (bVar5 == 1) {
        return 0;
      }
code_r0x082475b6:
      bVar5 = *(byte *)(iVar8 + 0x35);
      *(byte *)(iVar8 + 0x35) = bVar5 + 1;
      *(byte *)(iVar8 + (uint)bVar5 + 0x25) = bVar13;
      return 0;
    case 3:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (1 < *(byte *)(iVar8 + 0x24) - 1) goto code_r0x082475b6;
      func_0x0824714e(iVar11);
      break;
    case 4:
    case 5:
    case 6:
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x24) != '\x04') {
        return 0;
      }
      func_0x08246d4c(iVar11);
      return 0;
    default:
      return 0;
    }
code_r0x082471d4:
    uVar3 = 7;
code_r0x082471d6:
    func_0x08246e88(iVar11,uVar3);
    return 0;
  case 4:
    uVar10 = *(uint *)(param_4 + 4);
    if ((uVar10 & 0xff0000) == 0) {
      if ((uVar10 & 0xfc) == 0) {
        switch(uVar10 & 0xff) {
        case 0:
          goto code_r0x08247782;
        case 1:
          func_0x08246be4(iVar11,2);
          uVar3 = 2;
          goto code_r0x082477aa;
        case 2:
          goto code_r0x08247410;
        case 3:
          iVar8 = uVar12 * 0x44 + _DAT_08247494;
          if (*(char *)(iVar8 + 0x24) == '\x05') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x37) = 1;
          if (*(char *)(iVar8 + 0x24) == '\x03') {
            bVar13 = *(byte *)(iVar8 + 0x35);
            goto code_r0x082476d0;
          }
          goto code_r0x08247700;
        default:
          return 0;
        }
      }
      if ((uVar10 & 0xff) != 0x11) {
        return 0;
      }
code_r0x08247782:
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        uVar4 = 1;
        uVar3 = 4;
        uVar2 = *(undefined4 *)(iVar8 + 0x3c);
        goto code_r0x08247792;
      }
    }
    else {
      if ((uVar10 & 0xffffff) >> 0x10 != 1) {
        return 0;
      }
      if ((uVar10 & 0xff) != 0) {
        if ((uVar10 & 0xff) != 2) {
          return 0;
        }
        func_0x08246be4(iVar11,2);
        uVar3 = 1;
code_r0x082477aa:
        uVar4 = 0;
        uVar2 = *(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x3c);
code_r0x08247792:
        func_0x082335ac(uVar2,uVar3,uVar4);
        return 0;
      }
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      cVar1 = *(char *)(_DAT_08247494 + uVar12 * 0x44);
      if (cVar1 != '\0') {
        if (cVar1 != '\x01') {
          return 0;
        }
        uVar3 = 4;
        goto code_r0x08247440;
      }
    }
    cVar1 = *(char *)(iVar8 + 0x36);
    break;
  default:
    goto LAB_0824717a;
  }
  func_0x0822803c((int)cVar1);
LAB_0824717a:
  return 0;
}


/* input 0824742c function entry 0824716c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0824716c(undefined4 param_1,int param_2,int param_3,byte *param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  byte bVar13;
  undefined1 *puVar14;
  bool bVar15;
  bool bVar16;
  
  uVar2 = uRam082477f8;
  uVar3 = uRam082474a4;
  iVar8 = _DAT_08247494;
  if (param_2 == 0) {
    if (param_3 != 0) {
      return 0;
    }
    func_0x082528d0(_DAT_08247494,0,0x198);
    func_0x082ee038(_DAT_08247498,_DAT_0824749c,0);
    return 1;
  }
  if (param_2 != 0x36) {
    return 0;
  }
  if (param_4 == (byte *)0x0) {
    return 0;
  }
  uVar12 = (uint)*param_4;
  iVar11 = _DAT_08247494 + uVar12 * 0x44;
  iVar9 = iVar11;
  switch(param_3) {
  case 0:
    bVar13 = param_4[4];
    if (bVar13 == 0) {
      func_0x08246d4c(iVar11);
      iVar9 = func_0x08241b4c();
      if ((*(char *)(iVar9 + 4) != '\0') && (iVar9 = func_0x0824a7d4(), iVar9 == 0)) {
        func_0x08221d28();
      }
      func_0x08246be4(iVar11,4);
      if (*(char *)(iVar8 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0);
      }
    }
    else if (bVar13 == 2) {
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0,1);
      }
      if ((*(byte *)(iVar8 + 0xac) == 6) || (*(char *)(iVar8 + 0xf0) == '\x06')) {
        bVar15 = true;
      }
      else {
        bVar15 = *(char *)(uVar12 * 0x44 + iVar8 + 0x24) == '\x06';
      }
      cVar1 = *(char *)(iVar8 + uVar12 * 0x44);
      if (*(char *)(iVar8 + uVar12 * 0x44 + 0x37) != '\0') {
        bVar15 = true;
      }
      if (cVar1 == '\x02') {
        if (*(byte *)(iVar8 + 0xf0) < 3) {
          bVar16 = true;
        }
        else {
          bVar16 = false;
        }
      }
      else {
        bVar16 = true;
        if (cVar1 == '\x03') {
          bVar16 = *(byte *)(iVar8 + 0xac) < 3;
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\0') {
        if (bVar16) {
          func_0x08219508(*(undefined4 *)(iVar9 + 0x38));
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x08219388(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x38));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\x01') {
        if (bVar16) {
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),3);
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),1);
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x082191a8(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x40));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if ((*(char *)(iVar9 + 0x15) == '\x02') &&
         (func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),5,1), bVar15)) {
        func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),2,0);
      }
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x15) == -1) {
        func_0x08246be4(iVar11,2);
      }
    }
    if ((bVar13 & 0xfd) != 0) {
      return 0;
    }
    goto code_r0x082471d4;
  case 1:
    bVar13 = param_4[4];
    if (bVar13 < 4) {
      switch(bVar13) {
      case 0:
        goto code_r0x08247368;
      case 1:
        iVar9 = _DAT_08247494 + uVar12 * 0x44;
        *(undefined1 *)(iVar9 + 0x37) = 1;
        func_0x08219388(*(undefined4 *)(iVar9 + 0x38));
        if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(iVar8 + 0xac) == '\x03') {
            *(undefined1 *)(iVar8 + 0xbf) = 1;
            goto code_r0x082473f8;
          }
          goto code_r0x08247400;
        }
        goto code_r0x08247410;
      case 2:
        goto code_r0x08247416;
      case 3:
        iVar7 = _DAT_08247494 + uVar12 * 0x44;
        if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
            *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
            func_0x08246be4(uVar3,6);
            func_0x082280c8((int)*(char *)(iVar8 + 0xbe));
          }
          iVar9 = iRam082474a8;
          if (*(char *)(iVar8 + 0xf0) != '\x04') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x103) = 1;
          func_0x08246be4(iVar9,6);
          func_0x082280c8((int)*(char *)(iVar8 + 0x102));
          return 0;
        }
        if (*(char *)(iVar7 + 0x24) == '\x05') {
          return 0;
        }
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) != '\x03') goto code_r0x08247700;
        bVar13 = *(byte *)(iVar7 + 0x35);
code_r0x082474c8:
        *(byte *)(iVar7 + 0x35) = bVar13 + 1;
        *(undefined1 *)(iVar7 + (uint)bVar13 + 0x25) = 2;
code_r0x082474d4:
        uVar3 = 6;
        goto code_r0x08247440;
      default:
        goto LAB_0824717a;
      }
    }
    if (bVar13 != 0x11) {
      return 0;
    }
code_r0x08247368:
    iVar9 = _DAT_08247494 + uVar12 * 0x44;
    if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
      if ((*(char *)(_DAT_08247494 + 0xac) == '\x03') || (*(char *)(_DAT_08247494 + 0xbf) != '\0'))
      {
        func_0x08246be4(uRam082474a4,3);
        func_0x0822803c((int)*(char *)(iVar8 + 0xbe));
        *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      }
      if ((*(char *)(iVar8 + 0xf0) != '\x03') && (*(char *)(iVar8 + 0x103) == '\0')) {
        return 0;
      }
      func_0x08246be4(iRam082474a8,3);
      func_0x0822803c((int)*(char *)(iVar8 + 0x102));
      *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      return 0;
    }
    *(undefined1 *)(iVar9 + 0x37) = 0;
    func_0x08246be4(iVar11,3);
    cVar1 = *(char *)(iVar9 + 0x36);
    break;
  case 2:
    switch(param_4[4]) {
    case 0:
      goto code_r0x08247368;
    case 1:
code_r0x08247416:
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (4 < *(byte *)(_DAT_08247494 + 0xac)) {
          func_0x08246be4(uRam082474a4,2);
        }
        if (*(byte *)(iVar8 + 0xf0) < 5) {
          return 0;
        }
        uVar3 = 2;
        iVar11 = iRam082474a8;
        goto code_r0x08247440;
      }
      break;
    case 2:
      *(undefined1 *)(_DAT_08247494 + uVar12 * 0x44 + 0x37) = 1;
      if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(iVar8 + 0xac) == '\x03') {
          *(undefined1 *)(iVar8 + 0xbf) = 1;
code_r0x082473f8:
          func_0x08246be4(iVar11,2);
        }
code_r0x08247400:
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          return 0;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      break;
    case 3:
      iVar7 = _DAT_08247494 + uVar12 * 0x44;
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
          *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
          func_0x08246be4(uVar2,6);
          func_0x08246e88(iVar11,2);
        }
        else if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          *(byte *)(iVar7 + 0x35) = bVar13 + 1;
          *(undefined1 *)((uint)bVar13 + iVar7 + 0x25) = 2;
          func_0x08246be4(iVar11,6);
        }
        iVar9 = iRam082477fc;
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          iVar8 = uVar12 * 0x44 + iVar8;
          if (*(char *)(iVar8 + 0x24) != '\x03') {
            return 0;
          }
          bVar13 = *(byte *)(iVar8 + 0x35);
code_r0x082476d0:
          *(byte *)(iVar8 + 0x35) = bVar13 + 1;
          *(undefined1 *)(iVar8 + (uint)bVar13 + 0x25) = 2;
          goto code_r0x082474d4;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      else {
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          goto code_r0x082474c8;
        }
      }
code_r0x08247700:
      func_0x08246be4(iVar9,6);
      uVar3 = 2;
      goto code_r0x082471d6;
    default:
      return 0;
    }
code_r0x08247410:
    uVar3 = 2;
code_r0x08247440:
    func_0x08246be4(iVar11,uVar3);
    return 0;
  case 3:
    iVar9 = uVar12 * 0x44 + _DAT_08247494;
    bVar13 = param_4[4];
    uVar10 = (uint)*(byte *)(iVar9 + 0x25);
    func_0x082ee038(uRam082477f0,uRam082477ec,4,bVar13,*(undefined1 *)(iVar9 + 0x24),
                    *(undefined1 *)(iVar9 + 0x35),uVar10);
    uVar6 = (uint)*(byte *)(iVar9 + 0x35);
    if ((uVar6 != 0) && (bVar13 < 4)) {
      if (0xf < uVar6) {
        return 0;
      }
      *(byte *)(iVar9 + 0x35) = *(byte *)(iVar9 + 0x35) + 1;
      *(byte *)(iVar9 + uVar6 + 0x25) = bVar13;
      return 0;
    }
    if (bVar13 == 7) {
      if (uVar6 == 0) {
        return 0;
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      bVar13 = *(byte *)(iVar9 + 0x25);
      *(char *)(iVar9 + 0x35) = (char)(uVar6 - 1);
      func_0x082ee038(uRam082477f0,uRam082477f4,3,bVar13,uVar6 - 1 & 0xff,bVar13,uVar10);
      bVar5 = *(byte *)(iVar9 + 0x35);
      puVar14 = (undefined1 *)(uVar12 * 0x44 + 0x25 + iVar8);
      for (uVar10 = 0; (uVar10 < bVar5 && (uVar10 != 0xf)); uVar10 = uVar10 + 1) {
        *puVar14 = puVar14[1];
        puVar14 = puVar14 + 1;
      }
    }
    switch(bVar13) {
    case 0:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar8 + 0x24) != '\0') goto code_r0x082475b6;
      aux_08246e98(iVar11);
      break;
    case 1:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(byte *)(iVar8 + 0x24) - 1 < 2) {
        func_0x0824706c(iVar11);
        return 0;
      }
      if (*(byte *)(iVar8 + 0x24) - 3 < 2) {
        return 0;
      }
      goto code_r0x082475b6;
    case 2:
      iVar8 = uVar12 * 0x44 + iVar8;
      if ((*(byte *)(iVar8 + 0x24) == 4) || (bVar5 = *(byte *)(iVar8 + 0x24) & 0xfb, bVar5 == 2)) {
        func_0x08247104(iVar11);
        return 0;
      }
      if (bVar5 == 1) {
        return 0;
      }
code_r0x082475b6:
      bVar5 = *(byte *)(iVar8 + 0x35);
      *(byte *)(iVar8 + 0x35) = bVar5 + 1;
      *(byte *)(iVar8 + (uint)bVar5 + 0x25) = bVar13;
      return 0;
    case 3:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (1 < *(byte *)(iVar8 + 0x24) - 1) goto code_r0x082475b6;
      func_0x0824714e(iVar11);
      break;
    case 4:
    case 5:
    case 6:
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x24) != '\x04') {
        return 0;
      }
      func_0x08246d4c(iVar11);
      return 0;
    default:
      return 0;
    }
code_r0x082471d4:
    uVar3 = 7;
code_r0x082471d6:
    func_0x08246e88(iVar11,uVar3);
    return 0;
  case 4:
    uVar10 = *(uint *)(param_4 + 4);
    if ((uVar10 & 0xff0000) == 0) {
      if ((uVar10 & 0xfc) == 0) {
        switch(uVar10 & 0xff) {
        case 0:
          goto code_r0x08247782;
        case 1:
          func_0x08246be4(iVar11,2);
          uVar3 = 2;
          goto code_r0x082477aa;
        case 2:
          goto code_r0x08247410;
        case 3:
          iVar8 = uVar12 * 0x44 + _DAT_08247494;
          if (*(char *)(iVar8 + 0x24) == '\x05') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x37) = 1;
          if (*(char *)(iVar8 + 0x24) == '\x03') {
            bVar13 = *(byte *)(iVar8 + 0x35);
            goto code_r0x082476d0;
          }
          goto code_r0x08247700;
        default:
          return 0;
        }
      }
      if ((uVar10 & 0xff) != 0x11) {
        return 0;
      }
code_r0x08247782:
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        uVar4 = 1;
        uVar3 = 4;
        uVar2 = *(undefined4 *)(iVar8 + 0x3c);
        goto code_r0x08247792;
      }
    }
    else {
      if ((uVar10 & 0xffffff) >> 0x10 != 1) {
        return 0;
      }
      if ((uVar10 & 0xff) != 0) {
        if ((uVar10 & 0xff) != 2) {
          return 0;
        }
        func_0x08246be4(iVar11,2);
        uVar3 = 1;
code_r0x082477aa:
        uVar4 = 0;
        uVar2 = *(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x3c);
code_r0x08247792:
        func_0x082335ac(uVar2,uVar3,uVar4);
        return 0;
      }
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      cVar1 = *(char *)(_DAT_08247494 + uVar12 * 0x44);
      if (cVar1 != '\0') {
        if (cVar1 != '\x01') {
          return 0;
        }
        uVar3 = 4;
        goto code_r0x08247440;
      }
    }
    cVar1 = *(char *)(iVar8 + 0x36);
    break;
  default:
    goto LAB_0824717a;
  }
  func_0x0822803c((int)cVar1);
LAB_0824717a:
  return 0;
}


/* input 0824743e function entry 0824716c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0824716c(undefined4 param_1,int param_2,int param_3,byte *param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  byte bVar13;
  undefined1 *puVar14;
  bool bVar15;
  bool bVar16;
  
  uVar2 = uRam082477f8;
  uVar3 = uRam082474a4;
  iVar8 = _DAT_08247494;
  if (param_2 == 0) {
    if (param_3 != 0) {
      return 0;
    }
    func_0x082528d0(_DAT_08247494,0,0x198);
    func_0x082ee038(_DAT_08247498,_DAT_0824749c,0);
    return 1;
  }
  if (param_2 != 0x36) {
    return 0;
  }
  if (param_4 == (byte *)0x0) {
    return 0;
  }
  uVar12 = (uint)*param_4;
  iVar11 = _DAT_08247494 + uVar12 * 0x44;
  iVar9 = iVar11;
  switch(param_3) {
  case 0:
    bVar13 = param_4[4];
    if (bVar13 == 0) {
      func_0x08246d4c(iVar11);
      iVar9 = func_0x08241b4c();
      if ((*(char *)(iVar9 + 4) != '\0') && (iVar9 = func_0x0824a7d4(), iVar9 == 0)) {
        func_0x08221d28();
      }
      func_0x08246be4(iVar11,4);
      if (*(char *)(iVar8 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0);
      }
    }
    else if (bVar13 == 2) {
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0,1);
      }
      if ((*(byte *)(iVar8 + 0xac) == 6) || (*(char *)(iVar8 + 0xf0) == '\x06')) {
        bVar15 = true;
      }
      else {
        bVar15 = *(char *)(uVar12 * 0x44 + iVar8 + 0x24) == '\x06';
      }
      cVar1 = *(char *)(iVar8 + uVar12 * 0x44);
      if (*(char *)(iVar8 + uVar12 * 0x44 + 0x37) != '\0') {
        bVar15 = true;
      }
      if (cVar1 == '\x02') {
        if (*(byte *)(iVar8 + 0xf0) < 3) {
          bVar16 = true;
        }
        else {
          bVar16 = false;
        }
      }
      else {
        bVar16 = true;
        if (cVar1 == '\x03') {
          bVar16 = *(byte *)(iVar8 + 0xac) < 3;
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\0') {
        if (bVar16) {
          func_0x08219508(*(undefined4 *)(iVar9 + 0x38));
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x08219388(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x38));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\x01') {
        if (bVar16) {
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),3);
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),1);
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x082191a8(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x40));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if ((*(char *)(iVar9 + 0x15) == '\x02') &&
         (func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),5,1), bVar15)) {
        func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),2,0);
      }
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x15) == -1) {
        func_0x08246be4(iVar11,2);
      }
    }
    if ((bVar13 & 0xfd) != 0) {
      return 0;
    }
    goto code_r0x082471d4;
  case 1:
    bVar13 = param_4[4];
    if (bVar13 < 4) {
      switch(bVar13) {
      case 0:
        goto code_r0x08247368;
      case 1:
        iVar9 = _DAT_08247494 + uVar12 * 0x44;
        *(undefined1 *)(iVar9 + 0x37) = 1;
        func_0x08219388(*(undefined4 *)(iVar9 + 0x38));
        if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(iVar8 + 0xac) == '\x03') {
            *(undefined1 *)(iVar8 + 0xbf) = 1;
            goto code_r0x082473f8;
          }
          goto code_r0x08247400;
        }
        goto code_r0x08247410;
      case 2:
        goto code_r0x08247416;
      case 3:
        iVar7 = _DAT_08247494 + uVar12 * 0x44;
        if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
            *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
            func_0x08246be4(uVar3,6);
            func_0x082280c8((int)*(char *)(iVar8 + 0xbe));
          }
          iVar9 = iRam082474a8;
          if (*(char *)(iVar8 + 0xf0) != '\x04') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x103) = 1;
          func_0x08246be4(iVar9,6);
          func_0x082280c8((int)*(char *)(iVar8 + 0x102));
          return 0;
        }
        if (*(char *)(iVar7 + 0x24) == '\x05') {
          return 0;
        }
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) != '\x03') goto code_r0x08247700;
        bVar13 = *(byte *)(iVar7 + 0x35);
code_r0x082474c8:
        *(byte *)(iVar7 + 0x35) = bVar13 + 1;
        *(undefined1 *)(iVar7 + (uint)bVar13 + 0x25) = 2;
code_r0x082474d4:
        uVar3 = 6;
        goto code_r0x08247440;
      default:
        goto LAB_0824717a;
      }
    }
    if (bVar13 != 0x11) {
      return 0;
    }
code_r0x08247368:
    iVar9 = _DAT_08247494 + uVar12 * 0x44;
    if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
      if ((*(char *)(_DAT_08247494 + 0xac) == '\x03') || (*(char *)(_DAT_08247494 + 0xbf) != '\0'))
      {
        func_0x08246be4(uRam082474a4,3);
        func_0x0822803c((int)*(char *)(iVar8 + 0xbe));
        *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      }
      if ((*(char *)(iVar8 + 0xf0) != '\x03') && (*(char *)(iVar8 + 0x103) == '\0')) {
        return 0;
      }
      func_0x08246be4(iRam082474a8,3);
      func_0x0822803c((int)*(char *)(iVar8 + 0x102));
      *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      return 0;
    }
    *(undefined1 *)(iVar9 + 0x37) = 0;
    func_0x08246be4(iVar11,3);
    cVar1 = *(char *)(iVar9 + 0x36);
    break;
  case 2:
    switch(param_4[4]) {
    case 0:
      goto code_r0x08247368;
    case 1:
code_r0x08247416:
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (4 < *(byte *)(_DAT_08247494 + 0xac)) {
          func_0x08246be4(uRam082474a4,2);
        }
        if (*(byte *)(iVar8 + 0xf0) < 5) {
          return 0;
        }
        uVar3 = 2;
        iVar11 = iRam082474a8;
        goto code_r0x08247440;
      }
      break;
    case 2:
      *(undefined1 *)(_DAT_08247494 + uVar12 * 0x44 + 0x37) = 1;
      if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(iVar8 + 0xac) == '\x03') {
          *(undefined1 *)(iVar8 + 0xbf) = 1;
code_r0x082473f8:
          func_0x08246be4(iVar11,2);
        }
code_r0x08247400:
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          return 0;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      break;
    case 3:
      iVar7 = _DAT_08247494 + uVar12 * 0x44;
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
          *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
          func_0x08246be4(uVar2,6);
          func_0x08246e88(iVar11,2);
        }
        else if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          *(byte *)(iVar7 + 0x35) = bVar13 + 1;
          *(undefined1 *)((uint)bVar13 + iVar7 + 0x25) = 2;
          func_0x08246be4(iVar11,6);
        }
        iVar9 = iRam082477fc;
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          iVar8 = uVar12 * 0x44 + iVar8;
          if (*(char *)(iVar8 + 0x24) != '\x03') {
            return 0;
          }
          bVar13 = *(byte *)(iVar8 + 0x35);
code_r0x082476d0:
          *(byte *)(iVar8 + 0x35) = bVar13 + 1;
          *(undefined1 *)(iVar8 + (uint)bVar13 + 0x25) = 2;
          goto code_r0x082474d4;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      else {
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          goto code_r0x082474c8;
        }
      }
code_r0x08247700:
      func_0x08246be4(iVar9,6);
      uVar3 = 2;
      goto code_r0x082471d6;
    default:
      return 0;
    }
code_r0x08247410:
    uVar3 = 2;
code_r0x08247440:
    func_0x08246be4(iVar11,uVar3);
    return 0;
  case 3:
    iVar9 = uVar12 * 0x44 + _DAT_08247494;
    bVar13 = param_4[4];
    uVar10 = (uint)*(byte *)(iVar9 + 0x25);
    func_0x082ee038(uRam082477f0,uRam082477ec,4,bVar13,*(undefined1 *)(iVar9 + 0x24),
                    *(undefined1 *)(iVar9 + 0x35),uVar10);
    uVar6 = (uint)*(byte *)(iVar9 + 0x35);
    if ((uVar6 != 0) && (bVar13 < 4)) {
      if (0xf < uVar6) {
        return 0;
      }
      *(byte *)(iVar9 + 0x35) = *(byte *)(iVar9 + 0x35) + 1;
      *(byte *)(iVar9 + uVar6 + 0x25) = bVar13;
      return 0;
    }
    if (bVar13 == 7) {
      if (uVar6 == 0) {
        return 0;
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      bVar13 = *(byte *)(iVar9 + 0x25);
      *(char *)(iVar9 + 0x35) = (char)(uVar6 - 1);
      func_0x082ee038(uRam082477f0,uRam082477f4,3,bVar13,uVar6 - 1 & 0xff,bVar13,uVar10);
      bVar5 = *(byte *)(iVar9 + 0x35);
      puVar14 = (undefined1 *)(uVar12 * 0x44 + 0x25 + iVar8);
      for (uVar10 = 0; (uVar10 < bVar5 && (uVar10 != 0xf)); uVar10 = uVar10 + 1) {
        *puVar14 = puVar14[1];
        puVar14 = puVar14 + 1;
      }
    }
    switch(bVar13) {
    case 0:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar8 + 0x24) != '\0') goto code_r0x082475b6;
      aux_08246e98(iVar11);
      break;
    case 1:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(byte *)(iVar8 + 0x24) - 1 < 2) {
        func_0x0824706c(iVar11);
        return 0;
      }
      if (*(byte *)(iVar8 + 0x24) - 3 < 2) {
        return 0;
      }
      goto code_r0x082475b6;
    case 2:
      iVar8 = uVar12 * 0x44 + iVar8;
      if ((*(byte *)(iVar8 + 0x24) == 4) || (bVar5 = *(byte *)(iVar8 + 0x24) & 0xfb, bVar5 == 2)) {
        func_0x08247104(iVar11);
        return 0;
      }
      if (bVar5 == 1) {
        return 0;
      }
code_r0x082475b6:
      bVar5 = *(byte *)(iVar8 + 0x35);
      *(byte *)(iVar8 + 0x35) = bVar5 + 1;
      *(byte *)(iVar8 + (uint)bVar5 + 0x25) = bVar13;
      return 0;
    case 3:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (1 < *(byte *)(iVar8 + 0x24) - 1) goto code_r0x082475b6;
      func_0x0824714e(iVar11);
      break;
    case 4:
    case 5:
    case 6:
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x24) != '\x04') {
        return 0;
      }
      func_0x08246d4c(iVar11);
      return 0;
    default:
      return 0;
    }
code_r0x082471d4:
    uVar3 = 7;
code_r0x082471d6:
    func_0x08246e88(iVar11,uVar3);
    return 0;
  case 4:
    uVar10 = *(uint *)(param_4 + 4);
    if ((uVar10 & 0xff0000) == 0) {
      if ((uVar10 & 0xfc) == 0) {
        switch(uVar10 & 0xff) {
        case 0:
          goto code_r0x08247782;
        case 1:
          func_0x08246be4(iVar11,2);
          uVar3 = 2;
          goto code_r0x082477aa;
        case 2:
          goto code_r0x08247410;
        case 3:
          iVar8 = uVar12 * 0x44 + _DAT_08247494;
          if (*(char *)(iVar8 + 0x24) == '\x05') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x37) = 1;
          if (*(char *)(iVar8 + 0x24) == '\x03') {
            bVar13 = *(byte *)(iVar8 + 0x35);
            goto code_r0x082476d0;
          }
          goto code_r0x08247700;
        default:
          return 0;
        }
      }
      if ((uVar10 & 0xff) != 0x11) {
        return 0;
      }
code_r0x08247782:
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        uVar4 = 1;
        uVar3 = 4;
        uVar2 = *(undefined4 *)(iVar8 + 0x3c);
        goto code_r0x08247792;
      }
    }
    else {
      if ((uVar10 & 0xffffff) >> 0x10 != 1) {
        return 0;
      }
      if ((uVar10 & 0xff) != 0) {
        if ((uVar10 & 0xff) != 2) {
          return 0;
        }
        func_0x08246be4(iVar11,2);
        uVar3 = 1;
code_r0x082477aa:
        uVar4 = 0;
        uVar2 = *(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x3c);
code_r0x08247792:
        func_0x082335ac(uVar2,uVar3,uVar4);
        return 0;
      }
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      cVar1 = *(char *)(_DAT_08247494 + uVar12 * 0x44);
      if (cVar1 != '\0') {
        if (cVar1 != '\x01') {
          return 0;
        }
        uVar3 = 4;
        goto code_r0x08247440;
      }
    }
    cVar1 = *(char *)(iVar8 + 0x36);
    break;
  default:
    goto LAB_0824717a;
  }
  func_0x0822803c((int)cVar1);
LAB_0824717a:
  return 0;
}


/* input 0824745e function entry 0824716c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0824716c(undefined4 param_1,int param_2,int param_3,byte *param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  byte bVar13;
  undefined1 *puVar14;
  bool bVar15;
  bool bVar16;
  
  uVar2 = uRam082477f8;
  uVar3 = uRam082474a4;
  iVar8 = _DAT_08247494;
  if (param_2 == 0) {
    if (param_3 != 0) {
      return 0;
    }
    func_0x082528d0(_DAT_08247494,0,0x198);
    func_0x082ee038(_DAT_08247498,_DAT_0824749c,0);
    return 1;
  }
  if (param_2 != 0x36) {
    return 0;
  }
  if (param_4 == (byte *)0x0) {
    return 0;
  }
  uVar12 = (uint)*param_4;
  iVar11 = _DAT_08247494 + uVar12 * 0x44;
  iVar9 = iVar11;
  switch(param_3) {
  case 0:
    bVar13 = param_4[4];
    if (bVar13 == 0) {
      func_0x08246d4c(iVar11);
      iVar9 = func_0x08241b4c();
      if ((*(char *)(iVar9 + 4) != '\0') && (iVar9 = func_0x0824a7d4(), iVar9 == 0)) {
        func_0x08221d28();
      }
      func_0x08246be4(iVar11,4);
      if (*(char *)(iVar8 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0);
      }
    }
    else if (bVar13 == 2) {
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0,1);
      }
      if ((*(byte *)(iVar8 + 0xac) == 6) || (*(char *)(iVar8 + 0xf0) == '\x06')) {
        bVar15 = true;
      }
      else {
        bVar15 = *(char *)(uVar12 * 0x44 + iVar8 + 0x24) == '\x06';
      }
      cVar1 = *(char *)(iVar8 + uVar12 * 0x44);
      if (*(char *)(iVar8 + uVar12 * 0x44 + 0x37) != '\0') {
        bVar15 = true;
      }
      if (cVar1 == '\x02') {
        if (*(byte *)(iVar8 + 0xf0) < 3) {
          bVar16 = true;
        }
        else {
          bVar16 = false;
        }
      }
      else {
        bVar16 = true;
        if (cVar1 == '\x03') {
          bVar16 = *(byte *)(iVar8 + 0xac) < 3;
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\0') {
        if (bVar16) {
          func_0x08219508(*(undefined4 *)(iVar9 + 0x38));
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x08219388(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x38));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\x01') {
        if (bVar16) {
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),3);
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),1);
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x082191a8(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x40));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if ((*(char *)(iVar9 + 0x15) == '\x02') &&
         (func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),5,1), bVar15)) {
        func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),2,0);
      }
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x15) == -1) {
        func_0x08246be4(iVar11,2);
      }
    }
    if ((bVar13 & 0xfd) != 0) {
      return 0;
    }
    goto code_r0x082471d4;
  case 1:
    bVar13 = param_4[4];
    if (bVar13 < 4) {
      switch(bVar13) {
      case 0:
        goto code_r0x08247368;
      case 1:
        iVar9 = _DAT_08247494 + uVar12 * 0x44;
        *(undefined1 *)(iVar9 + 0x37) = 1;
        func_0x08219388(*(undefined4 *)(iVar9 + 0x38));
        if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(iVar8 + 0xac) == '\x03') {
            *(undefined1 *)(iVar8 + 0xbf) = 1;
            goto code_r0x082473f8;
          }
          goto code_r0x08247400;
        }
        goto code_r0x08247410;
      case 2:
        goto code_r0x08247416;
      case 3:
        iVar7 = _DAT_08247494 + uVar12 * 0x44;
        if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
            *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
            func_0x08246be4(uVar3,6);
            func_0x082280c8((int)*(char *)(iVar8 + 0xbe));
          }
          iVar9 = iRam082474a8;
          if (*(char *)(iVar8 + 0xf0) != '\x04') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x103) = 1;
          func_0x08246be4(iVar9,6);
          func_0x082280c8((int)*(char *)(iVar8 + 0x102));
          return 0;
        }
        if (*(char *)(iVar7 + 0x24) == '\x05') {
          return 0;
        }
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) != '\x03') goto code_r0x08247700;
        bVar13 = *(byte *)(iVar7 + 0x35);
code_r0x082474c8:
        *(byte *)(iVar7 + 0x35) = bVar13 + 1;
        *(undefined1 *)(iVar7 + (uint)bVar13 + 0x25) = 2;
code_r0x082474d4:
        uVar3 = 6;
        goto code_r0x08247440;
      default:
        goto LAB_0824717a;
      }
    }
    if (bVar13 != 0x11) {
      return 0;
    }
code_r0x08247368:
    iVar9 = _DAT_08247494 + uVar12 * 0x44;
    if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
      if ((*(char *)(_DAT_08247494 + 0xac) == '\x03') || (*(char *)(_DAT_08247494 + 0xbf) != '\0'))
      {
        func_0x08246be4(uRam082474a4,3);
        func_0x0822803c((int)*(char *)(iVar8 + 0xbe));
        *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      }
      if ((*(char *)(iVar8 + 0xf0) != '\x03') && (*(char *)(iVar8 + 0x103) == '\0')) {
        return 0;
      }
      func_0x08246be4(iRam082474a8,3);
      func_0x0822803c((int)*(char *)(iVar8 + 0x102));
      *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      return 0;
    }
    *(undefined1 *)(iVar9 + 0x37) = 0;
    func_0x08246be4(iVar11,3);
    cVar1 = *(char *)(iVar9 + 0x36);
    break;
  case 2:
    switch(param_4[4]) {
    case 0:
      goto code_r0x08247368;
    case 1:
code_r0x08247416:
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (4 < *(byte *)(_DAT_08247494 + 0xac)) {
          func_0x08246be4(uRam082474a4,2);
        }
        if (*(byte *)(iVar8 + 0xf0) < 5) {
          return 0;
        }
        uVar3 = 2;
        iVar11 = iRam082474a8;
        goto code_r0x08247440;
      }
      break;
    case 2:
      *(undefined1 *)(_DAT_08247494 + uVar12 * 0x44 + 0x37) = 1;
      if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(iVar8 + 0xac) == '\x03') {
          *(undefined1 *)(iVar8 + 0xbf) = 1;
code_r0x082473f8:
          func_0x08246be4(iVar11,2);
        }
code_r0x08247400:
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          return 0;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      break;
    case 3:
      iVar7 = _DAT_08247494 + uVar12 * 0x44;
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
          *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
          func_0x08246be4(uVar2,6);
          func_0x08246e88(iVar11,2);
        }
        else if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          *(byte *)(iVar7 + 0x35) = bVar13 + 1;
          *(undefined1 *)((uint)bVar13 + iVar7 + 0x25) = 2;
          func_0x08246be4(iVar11,6);
        }
        iVar9 = iRam082477fc;
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          iVar8 = uVar12 * 0x44 + iVar8;
          if (*(char *)(iVar8 + 0x24) != '\x03') {
            return 0;
          }
          bVar13 = *(byte *)(iVar8 + 0x35);
code_r0x082476d0:
          *(byte *)(iVar8 + 0x35) = bVar13 + 1;
          *(undefined1 *)(iVar8 + (uint)bVar13 + 0x25) = 2;
          goto code_r0x082474d4;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      else {
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          goto code_r0x082474c8;
        }
      }
code_r0x08247700:
      func_0x08246be4(iVar9,6);
      uVar3 = 2;
      goto code_r0x082471d6;
    default:
      return 0;
    }
code_r0x08247410:
    uVar3 = 2;
code_r0x08247440:
    func_0x08246be4(iVar11,uVar3);
    return 0;
  case 3:
    iVar9 = uVar12 * 0x44 + _DAT_08247494;
    bVar13 = param_4[4];
    uVar10 = (uint)*(byte *)(iVar9 + 0x25);
    func_0x082ee038(uRam082477f0,uRam082477ec,4,bVar13,*(undefined1 *)(iVar9 + 0x24),
                    *(undefined1 *)(iVar9 + 0x35),uVar10);
    uVar6 = (uint)*(byte *)(iVar9 + 0x35);
    if ((uVar6 != 0) && (bVar13 < 4)) {
      if (0xf < uVar6) {
        return 0;
      }
      *(byte *)(iVar9 + 0x35) = *(byte *)(iVar9 + 0x35) + 1;
      *(byte *)(iVar9 + uVar6 + 0x25) = bVar13;
      return 0;
    }
    if (bVar13 == 7) {
      if (uVar6 == 0) {
        return 0;
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      bVar13 = *(byte *)(iVar9 + 0x25);
      *(char *)(iVar9 + 0x35) = (char)(uVar6 - 1);
      func_0x082ee038(uRam082477f0,uRam082477f4,3,bVar13,uVar6 - 1 & 0xff,bVar13,uVar10);
      bVar5 = *(byte *)(iVar9 + 0x35);
      puVar14 = (undefined1 *)(uVar12 * 0x44 + 0x25 + iVar8);
      for (uVar10 = 0; (uVar10 < bVar5 && (uVar10 != 0xf)); uVar10 = uVar10 + 1) {
        *puVar14 = puVar14[1];
        puVar14 = puVar14 + 1;
      }
    }
    switch(bVar13) {
    case 0:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar8 + 0x24) != '\0') goto code_r0x082475b6;
      aux_08246e98(iVar11);
      break;
    case 1:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(byte *)(iVar8 + 0x24) - 1 < 2) {
        func_0x0824706c(iVar11);
        return 0;
      }
      if (*(byte *)(iVar8 + 0x24) - 3 < 2) {
        return 0;
      }
      goto code_r0x082475b6;
    case 2:
      iVar8 = uVar12 * 0x44 + iVar8;
      if ((*(byte *)(iVar8 + 0x24) == 4) || (bVar5 = *(byte *)(iVar8 + 0x24) & 0xfb, bVar5 == 2)) {
        func_0x08247104(iVar11);
        return 0;
      }
      if (bVar5 == 1) {
        return 0;
      }
code_r0x082475b6:
      bVar5 = *(byte *)(iVar8 + 0x35);
      *(byte *)(iVar8 + 0x35) = bVar5 + 1;
      *(byte *)(iVar8 + (uint)bVar5 + 0x25) = bVar13;
      return 0;
    case 3:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (1 < *(byte *)(iVar8 + 0x24) - 1) goto code_r0x082475b6;
      func_0x0824714e(iVar11);
      break;
    case 4:
    case 5:
    case 6:
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x24) != '\x04') {
        return 0;
      }
      func_0x08246d4c(iVar11);
      return 0;
    default:
      return 0;
    }
code_r0x082471d4:
    uVar3 = 7;
code_r0x082471d6:
    func_0x08246e88(iVar11,uVar3);
    return 0;
  case 4:
    uVar10 = *(uint *)(param_4 + 4);
    if ((uVar10 & 0xff0000) == 0) {
      if ((uVar10 & 0xfc) == 0) {
        switch(uVar10 & 0xff) {
        case 0:
          goto code_r0x08247782;
        case 1:
          func_0x08246be4(iVar11,2);
          uVar3 = 2;
          goto code_r0x082477aa;
        case 2:
          goto code_r0x08247410;
        case 3:
          iVar8 = uVar12 * 0x44 + _DAT_08247494;
          if (*(char *)(iVar8 + 0x24) == '\x05') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x37) = 1;
          if (*(char *)(iVar8 + 0x24) == '\x03') {
            bVar13 = *(byte *)(iVar8 + 0x35);
            goto code_r0x082476d0;
          }
          goto code_r0x08247700;
        default:
          return 0;
        }
      }
      if ((uVar10 & 0xff) != 0x11) {
        return 0;
      }
code_r0x08247782:
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        uVar4 = 1;
        uVar3 = 4;
        uVar2 = *(undefined4 *)(iVar8 + 0x3c);
        goto code_r0x08247792;
      }
    }
    else {
      if ((uVar10 & 0xffffff) >> 0x10 != 1) {
        return 0;
      }
      if ((uVar10 & 0xff) != 0) {
        if ((uVar10 & 0xff) != 2) {
          return 0;
        }
        func_0x08246be4(iVar11,2);
        uVar3 = 1;
code_r0x082477aa:
        uVar4 = 0;
        uVar2 = *(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x3c);
code_r0x08247792:
        func_0x082335ac(uVar2,uVar3,uVar4);
        return 0;
      }
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      cVar1 = *(char *)(_DAT_08247494 + uVar12 * 0x44);
      if (cVar1 != '\0') {
        if (cVar1 != '\x01') {
          return 0;
        }
        uVar3 = 4;
        goto code_r0x08247440;
      }
    }
    cVar1 = *(char *)(iVar8 + 0x36);
    break;
  default:
    goto LAB_0824717a;
  }
  func_0x0822803c((int)cVar1);
LAB_0824717a:
  return 0;
}


/* input 08247480 function entry 0824716c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0824716c(undefined4 param_1,int param_2,int param_3,byte *param_4)

{
  char cVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  byte bVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  byte bVar13;
  undefined1 *puVar14;
  bool bVar15;
  bool bVar16;
  
  uVar2 = uRam082477f8;
  uVar3 = uRam082474a4;
  iVar8 = _DAT_08247494;
  if (param_2 == 0) {
    if (param_3 != 0) {
      return 0;
    }
    func_0x082528d0(_DAT_08247494,0,0x198);
    func_0x082ee038(_DAT_08247498,_DAT_0824749c,0);
    return 1;
  }
  if (param_2 != 0x36) {
    return 0;
  }
  if (param_4 == (byte *)0x0) {
    return 0;
  }
  uVar12 = (uint)*param_4;
  iVar11 = _DAT_08247494 + uVar12 * 0x44;
  iVar9 = iVar11;
  switch(param_3) {
  case 0:
    bVar13 = param_4[4];
    if (bVar13 == 0) {
      func_0x08246d4c(iVar11);
      iVar9 = func_0x08241b4c();
      if ((*(char *)(iVar9 + 4) != '\0') && (iVar9 = func_0x0824a7d4(), iVar9 == 0)) {
        func_0x08221d28();
      }
      func_0x08246be4(iVar11,4);
      if (*(char *)(iVar8 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0);
      }
    }
    else if (bVar13 == 2) {
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        func_0x081aa700(*puRam082474a0,1);
      }
      if ((*(byte *)(iVar8 + 0xac) == 6) || (*(char *)(iVar8 + 0xf0) == '\x06')) {
        bVar15 = true;
      }
      else {
        bVar15 = *(char *)(uVar12 * 0x44 + iVar8 + 0x24) == '\x06';
      }
      cVar1 = *(char *)(iVar8 + uVar12 * 0x44);
      if (*(char *)(iVar8 + uVar12 * 0x44 + 0x37) != '\0') {
        bVar15 = true;
      }
      if (cVar1 == '\x02') {
        if (*(byte *)(iVar8 + 0xf0) < 3) {
          bVar16 = true;
        }
        else {
          bVar16 = false;
        }
      }
      else {
        bVar16 = true;
        if (cVar1 == '\x03') {
          bVar16 = *(byte *)(iVar8 + 0xac) < 3;
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\0') {
        if (bVar16) {
          func_0x08219508(*(undefined4 *)(iVar9 + 0x38));
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x08219388(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x38));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar9 + 0x15) == '\x01') {
        if (bVar16) {
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),3);
          func_0x08219250(*(undefined4 *)(iVar9 + 0x40),1);
        }
        else {
          func_0x08246be4(iVar11,2);
        }
        if (bVar15) {
          func_0x082191a8(*(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x40));
        }
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      if ((*(char *)(iVar9 + 0x15) == '\x02') &&
         (func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),5,1), bVar15)) {
        func_0x082335ac(*(undefined4 *)(iVar9 + 0x3c),2,0);
      }
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x15) == -1) {
        func_0x08246be4(iVar11,2);
      }
    }
    if ((bVar13 & 0xfd) != 0) {
      return 0;
    }
    goto code_r0x082471d4;
  case 1:
    bVar13 = param_4[4];
    if (bVar13 < 4) {
      switch(bVar13) {
      case 0:
        goto code_r0x08247368;
      case 1:
        iVar9 = _DAT_08247494 + uVar12 * 0x44;
        *(undefined1 *)(iVar9 + 0x37) = 1;
        func_0x08219388(*(undefined4 *)(iVar9 + 0x38));
        if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(iVar8 + 0xac) == '\x03') {
            *(undefined1 *)(iVar8 + 0xbf) = 1;
            goto code_r0x082473f8;
          }
          goto code_r0x08247400;
        }
        goto code_r0x08247410;
      case 2:
        goto code_r0x08247416;
      case 3:
        iVar7 = _DAT_08247494 + uVar12 * 0x44;
        if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
          if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
            *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
            func_0x08246be4(uVar3,6);
            func_0x082280c8((int)*(char *)(iVar8 + 0xbe));
          }
          iVar9 = iRam082474a8;
          if (*(char *)(iVar8 + 0xf0) != '\x04') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x103) = 1;
          func_0x08246be4(iVar9,6);
          func_0x082280c8((int)*(char *)(iVar8 + 0x102));
          return 0;
        }
        if (*(char *)(iVar7 + 0x24) == '\x05') {
          return 0;
        }
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) != '\x03') goto code_r0x08247700;
        bVar13 = *(byte *)(iVar7 + 0x35);
code_r0x082474c8:
        *(byte *)(iVar7 + 0x35) = bVar13 + 1;
        *(undefined1 *)(iVar7 + (uint)bVar13 + 0x25) = 2;
code_r0x082474d4:
        uVar3 = 6;
        goto code_r0x08247440;
      default:
        goto LAB_0824717a;
      }
    }
    if (bVar13 != 0x11) {
      return 0;
    }
code_r0x08247368:
    iVar9 = _DAT_08247494 + uVar12 * 0x44;
    if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
      if ((*(char *)(_DAT_08247494 + 0xac) == '\x03') || (*(char *)(_DAT_08247494 + 0xbf) != '\0'))
      {
        func_0x08246be4(uRam082474a4,3);
        func_0x0822803c((int)*(char *)(iVar8 + 0xbe));
        *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      }
      if ((*(char *)(iVar8 + 0xf0) != '\x03') && (*(char *)(iVar8 + 0x103) == '\0')) {
        return 0;
      }
      func_0x08246be4(iRam082474a8,3);
      func_0x0822803c((int)*(char *)(iVar8 + 0x102));
      *(undefined1 *)(uVar12 * 0x44 + iVar8 + 0x37) = 0;
      return 0;
    }
    *(undefined1 *)(iVar9 + 0x37) = 0;
    func_0x08246be4(iVar11,3);
    cVar1 = *(char *)(iVar9 + 0x36);
    break;
  case 2:
    switch(param_4[4]) {
    case 0:
      goto code_r0x08247368;
    case 1:
code_r0x08247416:
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (4 < *(byte *)(_DAT_08247494 + 0xac)) {
          func_0x08246be4(uRam082474a4,2);
        }
        if (*(byte *)(iVar8 + 0xf0) < 5) {
          return 0;
        }
        uVar3 = 2;
        iVar11 = iRam082474a8;
        goto code_r0x08247440;
      }
      break;
    case 2:
      *(undefined1 *)(_DAT_08247494 + uVar12 * 0x44 + 0x37) = 1;
      if (*(byte *)(iVar8 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(iVar8 + 0xac) == '\x03') {
          *(undefined1 *)(iVar8 + 0xbf) = 1;
code_r0x082473f8:
          func_0x08246be4(iVar11,2);
        }
code_r0x08247400:
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          return 0;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      break;
    case 3:
      iVar7 = _DAT_08247494 + uVar12 * 0x44;
      if (*(byte *)(_DAT_08247494 + uVar12 * 0x44) - 2 < 2) {
        if (*(char *)(_DAT_08247494 + 0xac) == '\x04') {
          *(undefined1 *)(_DAT_08247494 + 0xbf) = 1;
          func_0x08246be4(uVar2,6);
          func_0x08246e88(iVar11,2);
        }
        else if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          *(byte *)(iVar7 + 0x35) = bVar13 + 1;
          *(undefined1 *)((uint)bVar13 + iVar7 + 0x25) = 2;
          func_0x08246be4(iVar11,6);
        }
        iVar9 = iRam082477fc;
        if (*(char *)(iVar8 + 0xf0) != '\x04') {
          iVar8 = uVar12 * 0x44 + iVar8;
          if (*(char *)(iVar8 + 0x24) != '\x03') {
            return 0;
          }
          bVar13 = *(byte *)(iVar8 + 0x35);
code_r0x082476d0:
          *(byte *)(iVar8 + 0x35) = bVar13 + 1;
          *(undefined1 *)(iVar8 + (uint)bVar13 + 0x25) = 2;
          goto code_r0x082474d4;
        }
        *(undefined1 *)(iVar8 + 0x103) = 1;
      }
      else {
        *(undefined1 *)(iVar7 + 0x37) = 1;
        if (*(char *)(iVar7 + 0x24) == '\x03') {
          bVar13 = *(byte *)(iVar7 + 0x35);
          goto code_r0x082474c8;
        }
      }
code_r0x08247700:
      func_0x08246be4(iVar9,6);
      uVar3 = 2;
      goto code_r0x082471d6;
    default:
      return 0;
    }
code_r0x08247410:
    uVar3 = 2;
code_r0x08247440:
    func_0x08246be4(iVar11,uVar3);
    return 0;
  case 3:
    iVar9 = uVar12 * 0x44 + _DAT_08247494;
    bVar13 = param_4[4];
    uVar10 = (uint)*(byte *)(iVar9 + 0x25);
    func_0x082ee038(uRam082477f0,uRam082477ec,4,bVar13,*(undefined1 *)(iVar9 + 0x24),
                    *(undefined1 *)(iVar9 + 0x35),uVar10);
    uVar6 = (uint)*(byte *)(iVar9 + 0x35);
    if ((uVar6 != 0) && (bVar13 < 4)) {
      if (0xf < uVar6) {
        return 0;
      }
      *(byte *)(iVar9 + 0x35) = *(byte *)(iVar9 + 0x35) + 1;
      *(byte *)(iVar9 + uVar6 + 0x25) = bVar13;
      return 0;
    }
    if (bVar13 == 7) {
      if (uVar6 == 0) {
        return 0;
      }
      iVar9 = uVar12 * 0x44 + iVar8;
      bVar13 = *(byte *)(iVar9 + 0x25);
      *(char *)(iVar9 + 0x35) = (char)(uVar6 - 1);
      func_0x082ee038(uRam082477f0,uRam082477f4,3,bVar13,uVar6 - 1 & 0xff,bVar13,uVar10);
      bVar5 = *(byte *)(iVar9 + 0x35);
      puVar14 = (undefined1 *)(uVar12 * 0x44 + 0x25 + iVar8);
      for (uVar10 = 0; (uVar10 < bVar5 && (uVar10 != 0xf)); uVar10 = uVar10 + 1) {
        *puVar14 = puVar14[1];
        puVar14 = puVar14 + 1;
      }
    }
    switch(bVar13) {
    case 0:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(char *)(iVar8 + 0x24) != '\0') goto code_r0x082475b6;
      aux_08246e98(iVar11);
      break;
    case 1:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (*(byte *)(iVar8 + 0x24) - 1 < 2) {
        func_0x0824706c(iVar11);
        return 0;
      }
      if (*(byte *)(iVar8 + 0x24) - 3 < 2) {
        return 0;
      }
      goto code_r0x082475b6;
    case 2:
      iVar8 = uVar12 * 0x44 + iVar8;
      if ((*(byte *)(iVar8 + 0x24) == 4) || (bVar5 = *(byte *)(iVar8 + 0x24) & 0xfb, bVar5 == 2)) {
        func_0x08247104(iVar11);
        return 0;
      }
      if (bVar5 == 1) {
        return 0;
      }
code_r0x082475b6:
      bVar5 = *(byte *)(iVar8 + 0x35);
      *(byte *)(iVar8 + 0x35) = bVar5 + 1;
      *(byte *)(iVar8 + (uint)bVar5 + 0x25) = bVar13;
      return 0;
    case 3:
      iVar8 = uVar12 * 0x44 + iVar8;
      if (1 < *(byte *)(iVar8 + 0x24) - 1) goto code_r0x082475b6;
      func_0x0824714e(iVar11);
      break;
    case 4:
    case 5:
    case 6:
      if (*(char *)(uVar12 * 0x44 + iVar8 + 0x24) != '\x04') {
        return 0;
      }
      func_0x08246d4c(iVar11);
      return 0;
    default:
      return 0;
    }
code_r0x082471d4:
    uVar3 = 7;
code_r0x082471d6:
    func_0x08246e88(iVar11,uVar3);
    return 0;
  case 4:
    uVar10 = *(uint *)(param_4 + 4);
    if ((uVar10 & 0xff0000) == 0) {
      if ((uVar10 & 0xfc) == 0) {
        switch(uVar10 & 0xff) {
        case 0:
          goto code_r0x08247782;
        case 1:
          func_0x08246be4(iVar11,2);
          uVar3 = 2;
          goto code_r0x082477aa;
        case 2:
          goto code_r0x08247410;
        case 3:
          iVar8 = uVar12 * 0x44 + _DAT_08247494;
          if (*(char *)(iVar8 + 0x24) == '\x05') {
            return 0;
          }
          *(undefined1 *)(iVar8 + 0x37) = 1;
          if (*(char *)(iVar8 + 0x24) == '\x03') {
            bVar13 = *(byte *)(iVar8 + 0x35);
            goto code_r0x082476d0;
          }
          goto code_r0x08247700;
        default:
          return 0;
        }
      }
      if ((uVar10 & 0xff) != 0x11) {
        return 0;
      }
code_r0x08247782:
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      if (*(char *)(_DAT_08247494 + uVar12 * 0x44) == '\0') {
        uVar4 = 1;
        uVar3 = 4;
        uVar2 = *(undefined4 *)(iVar8 + 0x3c);
        goto code_r0x08247792;
      }
    }
    else {
      if ((uVar10 & 0xffffff) >> 0x10 != 1) {
        return 0;
      }
      if ((uVar10 & 0xff) != 0) {
        if ((uVar10 & 0xff) != 2) {
          return 0;
        }
        func_0x08246be4(iVar11,2);
        uVar3 = 1;
code_r0x082477aa:
        uVar4 = 0;
        uVar2 = *(undefined4 *)(uVar12 * 0x44 + iVar8 + 0x3c);
code_r0x08247792:
        func_0x082335ac(uVar2,uVar3,uVar4);
        return 0;
      }
      iVar8 = _DAT_08247494 + uVar12 * 0x44;
      cVar1 = *(char *)(_DAT_08247494 + uVar12 * 0x44);
      if (cVar1 != '\0') {
        if (cVar1 != '\x01') {
          return 0;
        }
        uVar3 = 4;
        goto code_r0x08247440;
      }
    }
    cVar1 = *(char *)(iVar8 + 0x36);
    break;
  default:
    goto LAB_0824717a;
  }
  func_0x0822803c((int)cVar1);
LAB_0824717a:
  return 0;
}


/* input 082476e2 : no PUSH {..,LR} found within 0x400 bytes */

/* input 082476fa : no PUSH {..,LR} found within 0x400 bytes */

/* input 0824780e function entry 08247800 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_08247800(byte *param_1)

{
  int iVar1;
  
  iVar1 = _DAT_08247838;
  if ((param_1 == (byte *)0x0) || (5 < *param_1)) {
    iVar1 = 0;
  }
  else {
    func_0x082528d0((uint)*param_1 * 0x44 + _DAT_08247838,0,0x44);
    func_0x082ee988((uint)*param_1 * 0x44 + iVar1,param_1,0x24);
    iVar1 = (uint)*param_1 * 0x44 + iVar1;
  }
  return iVar1;
}


/* input 0824787e function entry 08247800 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_08247800(byte *param_1)

{
  int iVar1;
  
  iVar1 = _DAT_08247838;
  if ((param_1 == (byte *)0x0) || (5 < *param_1)) {
    iVar1 = 0;
  }
  else {
    func_0x082528d0((uint)*param_1 * 0x44 + _DAT_08247838,0,0x44);
    func_0x082ee988((uint)*param_1 * 0x44 + iVar1,param_1,0x24);
    iVar1 = (uint)*param_1 * 0x44 + iVar1;
  }
  return iVar1;
}

