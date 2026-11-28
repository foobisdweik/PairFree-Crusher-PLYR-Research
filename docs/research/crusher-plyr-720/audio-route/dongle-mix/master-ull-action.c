/* Functions containing given addresses. */

/* input 081e3dd0 function entry 081e3dd0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081e3dd0(undefined4 param_1,char *param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  char *pcVar2;
  undefined4 uVar3;
  
  pcVar2 = _DAT_081e3f34;
  func_0x082ee038(_DAT_081e3f3c,_DAT_081e3f38,2,param_1,*_DAT_081e3f34,param_2,param_3,param_4);
  if (param_2 == (char *)0x0) {
    func_0x0825442c(_DAT_081e3f40 + 0x55,_DAT_081e3f40,0x68d);
  }
  func_0x0826f134();
  uVar3 = uRam081e3f48;
  switch(param_1) {
  case 0:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x081e9cd0();
    }
    else {
      uVar3 = func_0x081e86d4(param_2);
    }
    break;
  case 1:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x081e9dc8();
    }
    else {
      uVar3 = func_0x081e8730(param_2);
    }
    break;
  case 2:
    uVar3 = func_0x081e3cbc(param_2);
    break;
  case 3:
    uVar3 = 1;
    cVar1 = *pcVar2;
    goto code_r0x081e3e76;
  case 4:
    uVar3 = 0;
    cVar1 = *pcVar2;
code_r0x081e3e76:
    if (cVar1 == '\x02') {
      uVar3 = func_0x081ea03c();
    }
    else {
      uVar3 = func_0x081e8840(param_2,uVar3);
    }
    break;
  case 5:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x081ea0b4(param_2);
    }
    break;
  default:
    goto LAB_081e3ee2;
  case 8:
    uVar3 = func_0x081e2b60(param_2,0xffff);
    break;
  case 9:
    uVar3 = func_0x081e2b80(param_2);
    break;
  case 10:
    uVar3 = func_0x081eba00(param_2);
    break;
  case 0xb:
    uVar3 = func_0x081eb888(*param_2);
    break;
  case 0xc:
    func_0x081ebaec(param_2);
    goto LAB_081e3ee2;
  case 0xd:
    uVar3 = func_0x081e2bf8(*param_2);
    break;
  case 0xf:
    func_0x082ee038(_DAT_081e3f3c,uRam081e3f44,0);
    uVar3 = uRam081e3f48;
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x081e9b94(param_2);
    }
    break;
  case 0x11:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x081ea16c(param_2);
    }
    break;
  case 0x12:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x081ea1c0(param_2);
    }
    break;
  case 0x13:
    func_0x081e65e8(*param_2);
LAB_081e3ee2:
    uVar3 = 0;
    break;
  case 0x14:
    uVar3 = func_0x081e3d54(0xffff,*param_2);
    break;
  case 0x15:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x081ead48(0xffff);
    }
    else {
      uVar3 = func_0x081e8168(*param_2);
    }
    break;
  case 0x16:
    uVar3 = func_0x081e3db8(*param_2);
    break;
  case 0x17:
    uVar3 = func_0x081e4fcc(*param_2 != '\0');
  }
  func_0x0826f150();
  return uVar3;
}


/* input 0823870a : no PUSH {..,LR} found within 0x400 bytes */

/* input 08238c0e function entry 08238a48 (created) */

undefined4 aux_08238a48(int *param_1,undefined4 param_2,uint param_3,ushort *param_4)

{
  char *pcVar1;
  undefined1 *puVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  char cVar7;
  uint uVar8;
  undefined1 uVar9;
  byte bVar10;
  char cVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  bool bVar15;
  undefined1 uStack_97;
  undefined1 uStack_96;
  undefined1 uStack_95;
  undefined4 uStack_94;
  uint uStack_90;
  undefined4 uStack_8c;
  uint auStack_88 [2];
  undefined4 uStack_80;
  uint uStack_7c;
  uint uStack_78;
  uint uStack_74;
  uint uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  uint uStack_64;
  uint uStack_60;
  
  iVar13 = iRam082393a8;
  iVar4 = iRam0823909c;
  iVar5 = iRam08238d60;
  switch(param_2) {
  case 0:
    if (param_3 == 0) {
      func_0x082528d0(iRam08238d60,0,0xe);
      *param_1 = iVar5;
      uStack_90 = 6;
      iVar4 = func_0x081c62f8(0xf318,&uStack_7c,&uStack_90);
      if (iVar4 == 0) {
        func_0x082ee988(iVar5,&uStack_7c,6);
      }
      uStack_90 = 4;
      iVar4 = func_0x081c62f8(0xf30a,&uStack_94,&uStack_90);
      uVar6 = uRam08238d68;
      pcVar1 = pcRam08238d64;
      if (iVar4 == 0) {
        *(undefined1 *)(iVar5 + 6) = (undefined1)uStack_94;
        *(bool *)uVar6 = uStack_94._1_1_ != '\0';
        *(bool *)uRam08238d6c = uStack_94._2_1_ != '\0';
        *pcVar1 = uStack_94._3_1_ != '\0';
      }
      uStack_90 = 1;
      iVar4 = func_0x081c62f8(0xf601,uRam08238d70,&uStack_90);
      if (iVar4 != 0) {
        *(undefined1 *)(iVar5 + 7) = 10;
      }
      puVar2 = puRam08238d74;
      uStack_90 = 1;
      iVar5 = func_0x081c62f8(0xf348,puRam08238d74,&uStack_90);
      if (iVar5 != 0) {
        *puVar2 = 0;
      }
      func_0x081def98(2);
      func_0x082ee038(uRam08238d7c,uRam08238d78,2,*pcVar1,*puVar2);
      func_0x08248544(1);
      func_0x081def30(1,uRam08238d80);
      func_0x081df748();
      puVar2 = puRam08238d84;
      cVar7 = *pcVar1;
      if (cVar7 != '\0') {
        uVar9 = 5;
      }
      else {
        uVar9 = 1;
      }
      *puRam08238d84 = uVar9;
      if (cVar7 != '\0') {
        uVar9 = 2;
      }
      else {
        uVar9 = 1;
      }
      puVar2[1] = uVar9;
      func_0x08237e78(puVar2 + 2);
      func_0x08237a54(1,puVar2 + 0x12,0);
      func_0x081e2d3c(puVar2);
      uStack_8c = 0;
      auStack_88[0] = 4;
      iVar5 = func_0x081c62f8(0xf347,&uStack_8c,auStack_88);
      if (iVar5 == 0) {
        func_0x082ee038(uRam08238d7c,uRam08238d94,4,uStack_8c._1_1_,uStack_8c & 0xff,
                        uStack_8c >> 0x10 & 0xff,uStack_8c >> 0x18);
        uStack_6c = CONCAT31(uStack_6c._1_3_,uStack_8c._1_1_);
        uStack_6c = CONCAT22(10,(undefined2)uStack_6c);
        uVar14 = uStack_8c >> 0x10 & 0xff;
        uVar12 = (uVar14 << 1) / 100;
        uStack_68 = CONCAT22((short)uVar12,(short)((uVar14 * 6) / 100));
        uStack_64 = CONCAT31(uStack_64._1_3_,(char)uVar12);
        uStack_64 = (uint)CONCAT12(uStack_8c._3_1_,(undefined2)uStack_64);
        func_0x081e4af4(&uStack_6c);
        aux_081e3dd0(0x14,&uStack_8c,1);
      }
      else {
        func_0x082eeb08(uRam08238d7c,uRam08238d88,0);
      }
      func_0x08237ee8();
      func_0x08243748();
      uVar6 = func_0x081d2660(uRam08238d8c,1);
      func_0x082ee038(uRam08238d7c,uRam08238d90,1,uVar6);
      return 1;
    }
    return 0;
  case 1:
    if (param_3 == 0x5e) {
      func_0x08248526(0);
      return 0;
    }
    if (param_3 < 0x5f) {
      if (param_3 == 0x41) {
        uStack_94 = 2;
        uStack_90 = 2;
        uStack_96 = 0;
        uStack_95 = 0;
        func_0x08238974(auStack_88,&uStack_94,&uStack_96);
        func_0x082387c8(&uStack_7c,&uStack_90,&uStack_95);
        func_0x082ee038(uRam08238d7c,uRam08238da0,4,uStack_90 != 0,uStack_95,uStack_94 != 0,
                        uStack_96);
        if (*pcRam08238da4 != '\0') {
          return 0;
        }
        if (uStack_90 != 0 || uStack_94 != 0) {
          return 0;
        }
        uStack_8c = 2;
        func_0x08215d98(&uStack_6c,&uStack_8c);
        iVar5 = iRam08238d60;
        for (uVar14 = 0; uVar14 < uStack_8c; uVar14 = uVar14 + 1) {
          iVar13 = (int)&uStack_6c + uVar14 * 0x25;
          iVar4 = func_0x082ea724(iVar13,iVar5,6);
          if (iVar4 != 0) goto code_r0x08238d3e;
        }
        iVar13 = 0;
code_r0x08238d3e:
        func_0x08237e1c(iVar13);
        return 0;
      }
      if (param_3 < 0x42) {
        if (param_3 != 0x40) {
          return 0;
        }
        func_0x082ee038(uRam08238d7c,uRam08238d98,0);
        iVar5 = func_0x081e65a4(0);
        if (iVar5 != 0) {
          uStack_6c = CONCAT22(uStack_6c._2_2_,2);
          func_0x081def40(1,&uStack_6c);
          *(undefined1 *)(iRam08238d60 + 0xd) = 1;
          func_0x08243718();
          return 0;
        }
        func_0x08243718();
        return 0;
      }
      if (param_3 == 0x4c) {
        uStack_68 = CONCAT22(uStack_68._2_2_,0x101);
        uStack_6c = CONCAT13(uStack_6c._3_1_,0x102);
        if ((byte)*param_4 == *(byte *)(iRam0823909c + 7)) {
          return 0;
        }
        func_0x081c6324(0xf601,param_4,1);
        bVar10 = (byte)*param_4;
        if (bVar10 < 0xb) {
          cVar7 = 'd';
        }
        else {
          cVar7 = ('\x14' - bVar10) * '\n';
        }
        if (bVar10 < 10) {
          cVar11 = bVar10 * '\n';
        }
        else {
          cVar11 = 'd';
        }
        uStack_68._0_3_ = CONCAT12(cVar7,(undefined2)uStack_68);
        uStack_6c = CONCAT13(cVar11,(undefined3)uStack_6c);
        iVar5 = func_0x081def40(9,&uStack_6c,7);
        if (iVar5 != 0) {
          return 0;
        }
        *(byte *)(iVar4 + 7) = (byte)*param_4;
        return 0;
      }
      bVar15 = param_3 == 0x4d;
    }
    else {
      if (param_3 == 0x94) {
        if (param_4 == (ushort *)0x0) {
          func_0x082ee038(uRam082390a4,uRam082390a8,1,0);
          iVar5 = func_0x081e6e74(0);
          if (iVar5 != 0) {
            uStack_6c._0_2_ = 1;
            func_0x081def40(1,&uStack_6c,2);
            uStack_6c = CONCAT22(uStack_6c._2_2_,0x101);
            func_0x081def40(1,&uStack_6c,2);
          }
          iVar5 = func_0x081e6e74(1);
          if (iVar5 == 0) {
            return 0;
          }
          uVar6 = 1;
          uStack_6c = CONCAT22(uStack_6c._2_2_,2);
        }
        else {
          func_0x082ee038(uRam082390a4,uRam082390a0,1,1);
          uStack_6c._0_2_ = 1;
          func_0x081def40(0,&uStack_6c,2);
          uStack_6c._0_2_ = 0x101;
          func_0x081def40(0,&uStack_6c,2);
          uVar6 = 0;
          uStack_6c = CONCAT22(uStack_6c._2_2_,2);
        }
        goto code_r0x08238e64;
      }
      if (param_3 < 0x95) {
        if (param_3 != 0x6f) {
          return 0;
        }
        func_0x08237ee8();
        return 0;
      }
      if (param_3 == 0xbd) {
        uStack_6c = CONCAT31(uStack_6c._1_3_,(byte)*param_4);
        func_0x082ee038(uRam082390a4,uRam082390ac,1);
        *(undefined1 *)(iRam0823909c + 8) = (undefined1)uStack_6c;
        func_0x0823e550(1,0xbe,&uStack_6c,1,0);
        return 1;
      }
      bVar15 = param_3 == 0xcc;
    }
    if (bVar15) {
      auStack_88[0] = CONCAT22(auStack_88[0]._2_2_,2);
      uStack_6c = 0;
      uStack_68 = 0;
      iVar5 = func_0x081def70(auStack_88[0],&uStack_6c);
      if ((iVar5 == 0) && (uStack_6c._3_1_ != '\0')) {
        uStack_78 = CONCAT31(uStack_78._1_3_,(byte)*param_4);
        uStack_7c = uRam08238d9c;
        func_0x081def40(2,&uStack_7c,5);
      }
      *(byte *)(iRam08238d60 + 8) = (byte)*param_4;
    }
    break;
  case 2:
    func_0x0823e980(&uStack_97,&uStack_96);
    if (param_4 == (ushort *)0x0) {
      uVar14 = func_0x08241e24(uStack_97,uStack_96);
    }
    else {
      uVar14 = (uint)*param_4;
    }
    iVar5 = iRam0823909c;
    if (uVar14 == 0x9a) {
      return 1;
    }
    if (0x9a < uVar14) {
      if (uVar14 != 0x9b) {
        return 0;
      }
      func_0x082ee038(uRam082390a4,uRam082390b0,1,*(undefined1 *)(iRam0823909c + 6));
      uStack_94 = 2;
      uVar14 = func_0x082173e8();
      if (uVar14 == 2) {
        *(bool *)(iVar5 + 6) = *(char *)(iVar5 + 6) == '\0';
        func_0x082387c8(auStack_88,&uStack_94,&uStack_95);
        pcVar1 = pcRam082390b4;
        if (*(char *)(iVar5 + 6) == '\x01') {
          func_0x08250654(1,3);
          cVar7 = *pcRam082390b8;
          if (cVar7 != '\0') {
            func_0x08279800(1);
          }
          else {
            func_0x08279800();
          }
          func_0x0827cc72(cVar7 == '\0');
          if (uStack_94 == 0) {
            if (*pcVar1 == '\0') {
              uStack_90 = 2;
              func_0x08238888(&uStack_7c,&uStack_90,&uStack_95);
              if (*pcVar1 == '\0') {
                func_0x08248544(1);
                func_0x08237f3c(1,0,0);
              }
              if (uStack_90 == 0) {
                uStack_8c = 2;
                func_0x08215d98(&uStack_6c,&uStack_8c);
                iVar5 = iRam0823909c;
                for (uVar14 = 0; uVar14 < uStack_8c; uVar14 = uVar14 + 1) {
                  iVar13 = (int)&uStack_6c + uVar14 * 0x25;
                  iVar4 = func_0x082ea724(iVar13,iVar5,6);
                  if (iVar4 != 0) {
                    func_0x08237e1c(iVar13);
                    break;
                  }
                }
              }
            }
          }
          else if ((*pcVar1 == '\0') && (uStack_94 < 2)) {
            func_0x08248544(1);
            func_0x08237f3c(1,0,0);
          }
        }
        else {
          func_0x08250654(1,0);
          uVar12 = 0;
          cVar7 = *pcVar1;
          *(undefined1 *)(iVar5 + 6) = 0;
          uStack_64 = 0xffffffff;
          if (cVar7 == '\0') {
            if (uStack_94 != 0) {
              func_0x08237f3c(1,0);
              func_0x08237fb4();
            }
          }
          else {
            uStack_94 = uVar14;
            func_0x08238888(auStack_88,&uStack_94,0);
            for (; uVar12 < uStack_94; uVar12 = uVar12 + 1) {
              func_0x082ee988(&uStack_6c,(int)auStack_88 + uVar12 * 6,6);
              func_0x081fde04(&uStack_6c);
            }
          }
        }
        func_0x0825068c();
        func_0x08237d6c();
      }
      func_0x082528d0(&uStack_68,0,0x10);
      uStack_6c = 0xd;
      func_0x082439a4(&uStack_6c,0);
      return 0;
    }
    if (uVar14 != 0x3e) {
      if (uVar14 != 0x99) {
        return 0;
      }
      func_0x08237fb4();
      func_0x08248526(1);
      func_0x08237f3c(1,1);
      return 0;
    }
    bVar10 = *(byte *)(iRam0823909c + 0xb) ^ 1;
    *(byte *)(iRam0823909c + 0xb) = bVar10;
    if (bVar10 == 0) {
      uVar6 = 4;
    }
    else {
      uVar6 = 3;
    }
    uStack_6c = CONCAT22(uStack_6c._2_2_,2);
code_r0x08238e64:
    func_0x081def40(uVar6,&uStack_6c);
    break;
  case 3:
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    uVar14 = (uint)*param_4;
    func_0x0823e9a8(&uStack_90,&uStack_8c,&uStack_7c,param_3);
    iVar5 = iRam082393a8;
    if (1 < uVar14 - 0x210) {
      return 0;
    }
    uVar12 = auStack_88[0] >> 8;
    auStack_88[0] = auStack_88[0] & 0xffffff00;
    uStack_6c._2_2_ = (ushort)(uStack_6c >> 0x10) & 0xff00;
    uStack_6c = CONCAT22(uStack_6c._2_2_,0x102);
    uStack_68 = CONCAT22(uStack_68._2_2_,0x101);
    uVar8 = (uint)*(byte *)(iRam082393a8 + 7);
    if (uVar14 == 0x211) {
      uStack_7c = uStack_7c + uVar8;
      if (0x13 < uStack_7c) {
        uStack_7c = 0x14;
      }
code_r0x0823910a:
      auStack_88[0] = CONCAT31((int3)uVar12,(char)uStack_7c);
    }
    else if (uStack_7c < uVar8) {
      uStack_7c = uVar8 - uStack_7c;
      goto code_r0x0823910a;
    }
    func_0x081c6324(0xf601,auStack_88,1);
    func_0x08238a30(auStack_88[0] & 0xff);
    pbVar3 = pbRam082393ac;
    if (*pbRam082393ac == 0xff) {
      *pbRam082393ac = (byte)auStack_88[0];
    }
    if ((uint)*pbVar3 != (auStack_88[0] & 0xff)) {
      *pbVar3 = (byte)auStack_88[0];
      func_0x08240234();
    }
    iVar4 = func_0x0823567c();
    uVar12 = auStack_88[0] & 0xff;
    if (iVar4 != 1) {
      if (*(byte *)(iVar5 + 7) != uVar12) {
        if (uVar12 < 0xb) {
          cVar7 = 'd';
        }
        else {
          cVar7 = ('\x14' - (byte)auStack_88[0]) * '\n';
        }
        if (uVar12 < 10) {
          cVar11 = (byte)auStack_88[0] * '\n';
        }
        else {
          cVar11 = 'd';
        }
        uStack_68._0_3_ = CONCAT12(cVar7,(undefined2)uStack_68);
        uStack_6c = CONCAT13(cVar11,(undefined3)uStack_6c);
        iVar4 = func_0x081def40(9,&uStack_6c,7);
        if (iVar4 == 0) {
          *(byte *)(iVar5 + 7) = (byte)auStack_88[0];
        }
      }
      return 1;
    }
    *(byte *)(iVar5 + 7) = (byte)auStack_88[0];
    func_0x0824348e(2,uVar14);
    break;
  case 7:
    if (*param_1 == 0) {
      return 0;
    }
    if (param_3 != uRam082393b0) {
      return 0;
    }
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    if ((byte)param_4[3] < 4) {
      if (*(byte *)((int)param_4 + 7) < 4) {
code_r0x0823925e:
        if ((param_4[3] == 1) && (*(int *)(param_4 + 8) != 2)) goto code_r0x0823926a;
      }
      else {
        uStack_7c = 2;
        aux_082318d4(1,0x41);
        if ((*(char *)(iVar13 + 6) == '\0') || (*pcRam082393b4 == '\0')) {
          func_0x082ee038(uRam082393bc,uRam082393b8,2,*(char *)(iVar13 + 6),*pcRam082393b4);
        }
        else {
          func_0x08238888(&uStack_6c,&uStack_7c,0);
          if ((*(char *)(iVar13 + 6) == '\0') && (*pcRam082393c0 != '\0')) {
            func_0x08237fb4();
          }
          func_0x08250654(0);
          if ((*(char *)(iVar13 + 6) == '\0') || (func_0x08250654(0), *pcRam082393c4 == '\0')) {
            uVar6 = 0;
          }
          else {
            uVar6 = 2;
          }
          func_0x08250654(1,uVar6);
        }
      }
    }
    else {
      if (3 < *(byte *)((int)param_4 + 7)) goto code_r0x0823925e;
code_r0x0823926a:
      if (*(char *)(iRam082393a8 + 6) == '\x01') {
        func_0x08250654(1,3);
        func_0x0825068c();
        iVar5 = func_0x08234b5c();
        if ((*(char *)(iVar5 + 2) == -1) &&
           (iVar5 = func_0x08234b5c(), *(char *)(iVar5 + 1) == '\x05')) {
          if (*pcRam082393c0 == '\0') goto code_r0x08239296;
          if (*pcRam082393c4 == '\0') {
            uStack_74 = 0x50;
            func_0x082ee988(&uStack_7c,&uStack_6c,6);
            func_0x081fde04(&uStack_7c);
            func_0x082ee988(&uStack_7c,(int)&uStack_68 + 2,6);
            func_0x081fde04(&uStack_7c);
          }
        }
        else {
          iVar5 = func_0x08234b5c();
          uVar9 = *(undefined1 *)(iVar5 + 2);
          iVar5 = func_0x08234b5c();
          func_0x082ee038(uRam082393bc,uRam082393c8,4,uVar9,*(undefined1 *)(iVar5 + 1),
                          *(undefined1 *)(iVar13 + 9),*(undefined1 *)(iVar13 + 10));
        }
      }
      else if (*pcRam082393c0 == '\0') {
code_r0x08239296:
        func_0x08248544(1);
        func_0x08237f3c(1,0);
      }
    }
    if ((((int)((*(uint *)(param_4 + 6) & ~*(uint *)(param_4 + 4)) << 0x1e) < 0) &&
        (*(char *)(iRam082393a8 + 6) == '\0')) && (*pcRam082393c0 == '\0')) {
      func_0x08237e1c(param_4);
      return 0;
    }
    break;
  case 8:
    func_0x0823f338(param_3,&uStack_8c,auStack_88);
    if ((uStack_8c & 0xff) == 3) {
      uStack_7c = auStack_88[0] & 0xff;
      if (uStack_7c != 0) {
        return 0;
      }
      uStack_78 = uStack_7c;
      uStack_74 = uStack_7c;
      uStack_70 = uStack_7c;
      uStack_6c = uStack_7c;
      uStack_68 = uStack_7c;
      uStack_64 = uStack_7c;
      uStack_60 = uStack_7c;
      func_0x08237e78(&uStack_7c);
      iVar5 = func_0x082495bc();
      if (iVar5 != 0) {
        return 0;
      }
      iVar5 = func_0x082ea724(&uStack_7c,&uStack_6c,0x10);
      if (iVar5 == 0) {
        return 0;
      }
      func_0x082ee038(uRam082393bc,uRam082393cc,0);
      return 0;
    }
    if ((uStack_8c & 0xff) != 7) {
      return 0;
    }
    if (*(char *)(iRam082393a8 + 6) == '\x01') {
      iVar5 = func_0x08237d24();
      if (iVar5 == 0) {
        uVar6 = 3;
        goto code_r0x08239330;
      }
    }
    else {
      uVar6 = 0;
code_r0x08239330:
      func_0x08250654(1,uVar6);
    }
    func_0x0825068c();
    break;
  case 10:
    switch(param_3) {
    case 0xd:
      *puRam08239618 = 1;
      break;
    case 0xe:
      *puRam08239618 = 0;
      break;
    case 0xf:
      func_0x08248544(0);
      if (*(int *)param_4 != 0) {
        func_0x082eeb08(uRam08239620,uRam0823961c,1,*(int *)param_4);
        return 0;
      }
      func_0x08248526(0);
      aux_082318d4(1,0x5e);
      uStack_90 = 2;
      uStack_8c = 2;
      *puRam08239624 = 1;
      func_0x08236238(0,0);
      func_0x08238974(&uStack_6c,&uStack_8c,0);
      iVar5 = iRam08239628;
      func_0x082387c8(&uStack_7c,&uStack_90,0);
      if ((*(char *)(iVar5 + 6) == '\x01') && (*pcRam0823962c == '\0')) {
        func_0x08279800();
        func_0x0827cc72(1);
      }
      pcVar1 = pcRam08239630;
      if ((*(char *)(iVar5 + 6) == '\0') || (*pcRam08239630 == '\0')) {
        func_0x08250654(0);
        func_0x08250654(1,0);
        func_0x0825068c();
        func_0x082ee038(uRam08239620,uRam08239634,2,*(undefined1 *)(iVar5 + 6),*pcVar1);
      }
      else {
        iVar4 = 0;
        func_0x082387c8(&uStack_7c,&uStack_90,0);
        pcVar1 = pcRam0823962c;
        for (uVar14 = 0; uVar14 < uStack_90; uVar14 = uVar14 + 1) {
          iVar13 = (int)&uStack_7c + uVar14 * 6;
          if ((*(char *)(iVar5 + 6) == '\0') || (uVar14 != 0)) {
            uStack_80 = 0xffffffff;
          }
          else {
            uStack_80 = 0xfffffefd;
            iVar4 = iVar13;
            if (*pcVar1 != '\0') {
              uStack_80 = 0xfffffead;
            }
          }
          func_0x082ee988(auStack_88,iVar13,6);
          func_0x081fde04(auStack_88);
        }
        if (*(char *)(iVar5 + 6) == '\0') {
code_r0x082394ce:
          uVar6 = 0;
        }
        else if (iVar4 == 0) {
          uVar6 = 3;
        }
        else {
          if (*pcRam0823962c == '\0') goto code_r0x082394ce;
          uVar6 = 2;
        }
        func_0x08250654(1,uVar6);
        func_0x0825068c();
        aux_082318d4(1,0x41);
      }
      uVar6 = 1;
code_r0x0823947a:
      func_0x08243da8(uVar6);
      aux_0823181c(0,4,1,0xf,0,0,0,0);
      aux_0823181c(0,4,1,0x10,0,0,0,0);
      return 0;
    case 0x10:
      func_0x082453d0();
      auStack_88[0] = 2;
      *puRam08239624 = 0;
      func_0x08236238(0,0);
      if (*pcRam08239638 != '\0') {
        *pcRam08239638 = '\0';
      }
      pcVar1 = pcRam0823962c;
      if (*pcRam0823962c == '\0') {
        func_0x08279800(1);
        func_0x0827cc72(0);
      }
      uStack_74 = 0;
      if (*pcVar1 == '\0') {
        uStack_74 = 0x10;
      }
      if (((uStack_74 != 0) && (iVar5 = func_0x08234b5c(), *(char *)(iVar5 + 2) == -1)) &&
         (iVar5 = func_0x08234b5c(), *(char *)(iVar5 + 1) == '\x05')) {
        func_0x08238888(&uStack_6c,auStack_88,0);
        for (uVar14 = 0; uVar14 < auStack_88[0]; uVar14 = uVar14 + 1) {
          func_0x082ee988(&uStack_7c,(int)&uStack_6c + uVar14 * 6,6);
          func_0x081fe2fc(&uStack_7c);
        }
      }
      uVar6 = 0;
      goto code_r0x0823947a;
    case 0x11:
    case 0x12:
      aux_0823181c(0,4,1,0xf,0,0,0,0);
      iVar5 = iRam08239628;
      if ((((param_3 == 0x12) && (param_4 != (ushort *)0x0)) && ((byte)*param_4 == 1)) &&
         (*(char *)(iRam08239628 + 0xd) != '\0')) {
        uStack_6c = CONCAT22(uStack_6c._2_2_,2);
        func_0x081def40(0,&uStack_6c);
        *(undefined1 *)(iVar5 + 0xd) = 0;
      }
    }
    break;
  case 0xb:
    if (param_3 == 0x15) {
      func_0x081fe268(0);
    }
    else if (param_3 == 0x19) {
      func_0x0823b0e0(1);
    }
  }
  return 0;
}


/* input 08238aea function entry 08238a48 (created) */

undefined4 aux_08238a48(int *param_1,undefined4 param_2,uint param_3,ushort *param_4)

{
  char *pcVar1;
  undefined1 *puVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  char cVar7;
  uint uVar8;
  undefined1 uVar9;
  byte bVar10;
  char cVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  bool bVar15;
  undefined1 uStack_97;
  undefined1 uStack_96;
  undefined1 uStack_95;
  undefined4 uStack_94;
  uint uStack_90;
  undefined4 uStack_8c;
  uint auStack_88 [2];
  undefined4 uStack_80;
  uint uStack_7c;
  uint uStack_78;
  uint uStack_74;
  uint uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  uint uStack_64;
  uint uStack_60;
  
  iVar13 = iRam082393a8;
  iVar4 = iRam0823909c;
  iVar5 = iRam08238d60;
  switch(param_2) {
  case 0:
    if (param_3 == 0) {
      func_0x082528d0(iRam08238d60,0,0xe);
      *param_1 = iVar5;
      uStack_90 = 6;
      iVar4 = func_0x081c62f8(0xf318,&uStack_7c,&uStack_90);
      if (iVar4 == 0) {
        func_0x082ee988(iVar5,&uStack_7c,6);
      }
      uStack_90 = 4;
      iVar4 = func_0x081c62f8(0xf30a,&uStack_94,&uStack_90);
      uVar6 = uRam08238d68;
      pcVar1 = pcRam08238d64;
      if (iVar4 == 0) {
        *(undefined1 *)(iVar5 + 6) = (undefined1)uStack_94;
        *(bool *)uVar6 = uStack_94._1_1_ != '\0';
        *(bool *)uRam08238d6c = uStack_94._2_1_ != '\0';
        *pcVar1 = uStack_94._3_1_ != '\0';
      }
      uStack_90 = 1;
      iVar4 = func_0x081c62f8(0xf601,uRam08238d70,&uStack_90);
      if (iVar4 != 0) {
        *(undefined1 *)(iVar5 + 7) = 10;
      }
      puVar2 = puRam08238d74;
      uStack_90 = 1;
      iVar5 = func_0x081c62f8(0xf348,puRam08238d74,&uStack_90);
      if (iVar5 != 0) {
        *puVar2 = 0;
      }
      func_0x081def98(2);
      func_0x082ee038(uRam08238d7c,uRam08238d78,2,*pcVar1,*puVar2);
      func_0x08248544(1);
      func_0x081def30(1,uRam08238d80);
      func_0x081df748();
      puVar2 = puRam08238d84;
      cVar7 = *pcVar1;
      if (cVar7 != '\0') {
        uVar9 = 5;
      }
      else {
        uVar9 = 1;
      }
      *puRam08238d84 = uVar9;
      if (cVar7 != '\0') {
        uVar9 = 2;
      }
      else {
        uVar9 = 1;
      }
      puVar2[1] = uVar9;
      func_0x08237e78(puVar2 + 2);
      func_0x08237a54(1,puVar2 + 0x12,0);
      func_0x081e2d3c(puVar2);
      uStack_8c = 0;
      auStack_88[0] = 4;
      iVar5 = func_0x081c62f8(0xf347,&uStack_8c,auStack_88);
      if (iVar5 == 0) {
        func_0x082ee038(uRam08238d7c,uRam08238d94,4,uStack_8c._1_1_,uStack_8c & 0xff,
                        uStack_8c >> 0x10 & 0xff,uStack_8c >> 0x18);
        uStack_6c = CONCAT31(uStack_6c._1_3_,uStack_8c._1_1_);
        uStack_6c = CONCAT22(10,(undefined2)uStack_6c);
        uVar14 = uStack_8c >> 0x10 & 0xff;
        uVar12 = (uVar14 << 1) / 100;
        uStack_68 = CONCAT22((short)uVar12,(short)((uVar14 * 6) / 100));
        uStack_64 = CONCAT31(uStack_64._1_3_,(char)uVar12);
        uStack_64 = (uint)CONCAT12(uStack_8c._3_1_,(undefined2)uStack_64);
        func_0x081e4af4(&uStack_6c);
        aux_081e3dd0(0x14,&uStack_8c,1);
      }
      else {
        func_0x082eeb08(uRam08238d7c,uRam08238d88,0);
      }
      func_0x08237ee8();
      func_0x08243748();
      uVar6 = func_0x081d2660(uRam08238d8c,1);
      func_0x082ee038(uRam08238d7c,uRam08238d90,1,uVar6);
      return 1;
    }
    return 0;
  case 1:
    if (param_3 == 0x5e) {
      func_0x08248526(0);
      return 0;
    }
    if (param_3 < 0x5f) {
      if (param_3 == 0x41) {
        uStack_94 = 2;
        uStack_90 = 2;
        uStack_96 = 0;
        uStack_95 = 0;
        func_0x08238974(auStack_88,&uStack_94,&uStack_96);
        func_0x082387c8(&uStack_7c,&uStack_90,&uStack_95);
        func_0x082ee038(uRam08238d7c,uRam08238da0,4,uStack_90 != 0,uStack_95,uStack_94 != 0,
                        uStack_96);
        if (*pcRam08238da4 != '\0') {
          return 0;
        }
        if (uStack_90 != 0 || uStack_94 != 0) {
          return 0;
        }
        uStack_8c = 2;
        func_0x08215d98(&uStack_6c,&uStack_8c);
        iVar5 = iRam08238d60;
        for (uVar14 = 0; uVar14 < uStack_8c; uVar14 = uVar14 + 1) {
          iVar13 = (int)&uStack_6c + uVar14 * 0x25;
          iVar4 = func_0x082ea724(iVar13,iVar5,6);
          if (iVar4 != 0) goto code_r0x08238d3e;
        }
        iVar13 = 0;
code_r0x08238d3e:
        func_0x08237e1c(iVar13);
        return 0;
      }
      if (param_3 < 0x42) {
        if (param_3 != 0x40) {
          return 0;
        }
        func_0x082ee038(uRam08238d7c,uRam08238d98,0);
        iVar5 = func_0x081e65a4(0);
        if (iVar5 != 0) {
          uStack_6c = CONCAT22(uStack_6c._2_2_,2);
          func_0x081def40(1,&uStack_6c);
          *(undefined1 *)(iRam08238d60 + 0xd) = 1;
          func_0x08243718();
          return 0;
        }
        func_0x08243718();
        return 0;
      }
      if (param_3 == 0x4c) {
        uStack_68 = CONCAT22(uStack_68._2_2_,0x101);
        uStack_6c = CONCAT13(uStack_6c._3_1_,0x102);
        if ((byte)*param_4 == *(byte *)(iRam0823909c + 7)) {
          return 0;
        }
        func_0x081c6324(0xf601,param_4,1);
        bVar10 = (byte)*param_4;
        if (bVar10 < 0xb) {
          cVar7 = 'd';
        }
        else {
          cVar7 = ('\x14' - bVar10) * '\n';
        }
        if (bVar10 < 10) {
          cVar11 = bVar10 * '\n';
        }
        else {
          cVar11 = 'd';
        }
        uStack_68._0_3_ = CONCAT12(cVar7,(undefined2)uStack_68);
        uStack_6c = CONCAT13(cVar11,(undefined3)uStack_6c);
        iVar5 = func_0x081def40(9,&uStack_6c,7);
        if (iVar5 != 0) {
          return 0;
        }
        *(byte *)(iVar4 + 7) = (byte)*param_4;
        return 0;
      }
      bVar15 = param_3 == 0x4d;
    }
    else {
      if (param_3 == 0x94) {
        if (param_4 == (ushort *)0x0) {
          func_0x082ee038(uRam082390a4,uRam082390a8,1,0);
          iVar5 = func_0x081e6e74(0);
          if (iVar5 != 0) {
            uStack_6c._0_2_ = 1;
            func_0x081def40(1,&uStack_6c,2);
            uStack_6c = CONCAT22(uStack_6c._2_2_,0x101);
            func_0x081def40(1,&uStack_6c,2);
          }
          iVar5 = func_0x081e6e74(1);
          if (iVar5 == 0) {
            return 0;
          }
          uVar6 = 1;
          uStack_6c = CONCAT22(uStack_6c._2_2_,2);
        }
        else {
          func_0x082ee038(uRam082390a4,uRam082390a0,1,1);
          uStack_6c._0_2_ = 1;
          func_0x081def40(0,&uStack_6c,2);
          uStack_6c._0_2_ = 0x101;
          func_0x081def40(0,&uStack_6c,2);
          uVar6 = 0;
          uStack_6c = CONCAT22(uStack_6c._2_2_,2);
        }
        goto code_r0x08238e64;
      }
      if (param_3 < 0x95) {
        if (param_3 != 0x6f) {
          return 0;
        }
        func_0x08237ee8();
        return 0;
      }
      if (param_3 == 0xbd) {
        uStack_6c = CONCAT31(uStack_6c._1_3_,(byte)*param_4);
        func_0x082ee038(uRam082390a4,uRam082390ac,1);
        *(undefined1 *)(iRam0823909c + 8) = (undefined1)uStack_6c;
        func_0x0823e550(1,0xbe,&uStack_6c,1,0);
        return 1;
      }
      bVar15 = param_3 == 0xcc;
    }
    if (bVar15) {
      auStack_88[0] = CONCAT22(auStack_88[0]._2_2_,2);
      uStack_6c = 0;
      uStack_68 = 0;
      iVar5 = func_0x081def70(auStack_88[0],&uStack_6c);
      if ((iVar5 == 0) && (uStack_6c._3_1_ != '\0')) {
        uStack_78 = CONCAT31(uStack_78._1_3_,(byte)*param_4);
        uStack_7c = uRam08238d9c;
        func_0x081def40(2,&uStack_7c,5);
      }
      *(byte *)(iRam08238d60 + 8) = (byte)*param_4;
    }
    break;
  case 2:
    func_0x0823e980(&uStack_97,&uStack_96);
    if (param_4 == (ushort *)0x0) {
      uVar14 = func_0x08241e24(uStack_97,uStack_96);
    }
    else {
      uVar14 = (uint)*param_4;
    }
    iVar5 = iRam0823909c;
    if (uVar14 == 0x9a) {
      return 1;
    }
    if (0x9a < uVar14) {
      if (uVar14 != 0x9b) {
        return 0;
      }
      func_0x082ee038(uRam082390a4,uRam082390b0,1,*(undefined1 *)(iRam0823909c + 6));
      uStack_94 = 2;
      uVar14 = func_0x082173e8();
      if (uVar14 == 2) {
        *(bool *)(iVar5 + 6) = *(char *)(iVar5 + 6) == '\0';
        func_0x082387c8(auStack_88,&uStack_94,&uStack_95);
        pcVar1 = pcRam082390b4;
        if (*(char *)(iVar5 + 6) == '\x01') {
          func_0x08250654(1,3);
          cVar7 = *pcRam082390b8;
          if (cVar7 != '\0') {
            func_0x08279800(1);
          }
          else {
            func_0x08279800();
          }
          func_0x0827cc72(cVar7 == '\0');
          if (uStack_94 == 0) {
            if (*pcVar1 == '\0') {
              uStack_90 = 2;
              func_0x08238888(&uStack_7c,&uStack_90,&uStack_95);
              if (*pcVar1 == '\0') {
                func_0x08248544(1);
                func_0x08237f3c(1,0,0);
              }
              if (uStack_90 == 0) {
                uStack_8c = 2;
                func_0x08215d98(&uStack_6c,&uStack_8c);
                iVar5 = iRam0823909c;
                for (uVar14 = 0; uVar14 < uStack_8c; uVar14 = uVar14 + 1) {
                  iVar13 = (int)&uStack_6c + uVar14 * 0x25;
                  iVar4 = func_0x082ea724(iVar13,iVar5,6);
                  if (iVar4 != 0) {
                    func_0x08237e1c(iVar13);
                    break;
                  }
                }
              }
            }
          }
          else if ((*pcVar1 == '\0') && (uStack_94 < 2)) {
            func_0x08248544(1);
            func_0x08237f3c(1,0,0);
          }
        }
        else {
          func_0x08250654(1,0);
          uVar12 = 0;
          cVar7 = *pcVar1;
          *(undefined1 *)(iVar5 + 6) = 0;
          uStack_64 = 0xffffffff;
          if (cVar7 == '\0') {
            if (uStack_94 != 0) {
              func_0x08237f3c(1,0);
              func_0x08237fb4();
            }
          }
          else {
            uStack_94 = uVar14;
            func_0x08238888(auStack_88,&uStack_94,0);
            for (; uVar12 < uStack_94; uVar12 = uVar12 + 1) {
              func_0x082ee988(&uStack_6c,(int)auStack_88 + uVar12 * 6,6);
              func_0x081fde04(&uStack_6c);
            }
          }
        }
        func_0x0825068c();
        func_0x08237d6c();
      }
      func_0x082528d0(&uStack_68,0,0x10);
      uStack_6c = 0xd;
      func_0x082439a4(&uStack_6c,0);
      return 0;
    }
    if (uVar14 != 0x3e) {
      if (uVar14 != 0x99) {
        return 0;
      }
      func_0x08237fb4();
      func_0x08248526(1);
      func_0x08237f3c(1,1);
      return 0;
    }
    bVar10 = *(byte *)(iRam0823909c + 0xb) ^ 1;
    *(byte *)(iRam0823909c + 0xb) = bVar10;
    if (bVar10 == 0) {
      uVar6 = 4;
    }
    else {
      uVar6 = 3;
    }
    uStack_6c = CONCAT22(uStack_6c._2_2_,2);
code_r0x08238e64:
    func_0x081def40(uVar6,&uStack_6c);
    break;
  case 3:
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    uVar14 = (uint)*param_4;
    func_0x0823e9a8(&uStack_90,&uStack_8c,&uStack_7c,param_3);
    iVar5 = iRam082393a8;
    if (1 < uVar14 - 0x210) {
      return 0;
    }
    uVar12 = auStack_88[0] >> 8;
    auStack_88[0] = auStack_88[0] & 0xffffff00;
    uStack_6c._2_2_ = (ushort)(uStack_6c >> 0x10) & 0xff00;
    uStack_6c = CONCAT22(uStack_6c._2_2_,0x102);
    uStack_68 = CONCAT22(uStack_68._2_2_,0x101);
    uVar8 = (uint)*(byte *)(iRam082393a8 + 7);
    if (uVar14 == 0x211) {
      uStack_7c = uStack_7c + uVar8;
      if (0x13 < uStack_7c) {
        uStack_7c = 0x14;
      }
code_r0x0823910a:
      auStack_88[0] = CONCAT31((int3)uVar12,(char)uStack_7c);
    }
    else if (uStack_7c < uVar8) {
      uStack_7c = uVar8 - uStack_7c;
      goto code_r0x0823910a;
    }
    func_0x081c6324(0xf601,auStack_88,1);
    func_0x08238a30(auStack_88[0] & 0xff);
    pbVar3 = pbRam082393ac;
    if (*pbRam082393ac == 0xff) {
      *pbRam082393ac = (byte)auStack_88[0];
    }
    if ((uint)*pbVar3 != (auStack_88[0] & 0xff)) {
      *pbVar3 = (byte)auStack_88[0];
      func_0x08240234();
    }
    iVar4 = func_0x0823567c();
    uVar12 = auStack_88[0] & 0xff;
    if (iVar4 != 1) {
      if (*(byte *)(iVar5 + 7) != uVar12) {
        if (uVar12 < 0xb) {
          cVar7 = 'd';
        }
        else {
          cVar7 = ('\x14' - (byte)auStack_88[0]) * '\n';
        }
        if (uVar12 < 10) {
          cVar11 = (byte)auStack_88[0] * '\n';
        }
        else {
          cVar11 = 'd';
        }
        uStack_68._0_3_ = CONCAT12(cVar7,(undefined2)uStack_68);
        uStack_6c = CONCAT13(cVar11,(undefined3)uStack_6c);
        iVar4 = func_0x081def40(9,&uStack_6c,7);
        if (iVar4 == 0) {
          *(byte *)(iVar5 + 7) = (byte)auStack_88[0];
        }
      }
      return 1;
    }
    *(byte *)(iVar5 + 7) = (byte)auStack_88[0];
    func_0x0824348e(2,uVar14);
    break;
  case 7:
    if (*param_1 == 0) {
      return 0;
    }
    if (param_3 != uRam082393b0) {
      return 0;
    }
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    if ((byte)param_4[3] < 4) {
      if (*(byte *)((int)param_4 + 7) < 4) {
code_r0x0823925e:
        if ((param_4[3] == 1) && (*(int *)(param_4 + 8) != 2)) goto code_r0x0823926a;
      }
      else {
        uStack_7c = 2;
        aux_082318d4(1,0x41);
        if ((*(char *)(iVar13 + 6) == '\0') || (*pcRam082393b4 == '\0')) {
          func_0x082ee038(uRam082393bc,uRam082393b8,2,*(char *)(iVar13 + 6),*pcRam082393b4);
        }
        else {
          func_0x08238888(&uStack_6c,&uStack_7c,0);
          if ((*(char *)(iVar13 + 6) == '\0') && (*pcRam082393c0 != '\0')) {
            func_0x08237fb4();
          }
          func_0x08250654(0);
          if ((*(char *)(iVar13 + 6) == '\0') || (func_0x08250654(0), *pcRam082393c4 == '\0')) {
            uVar6 = 0;
          }
          else {
            uVar6 = 2;
          }
          func_0x08250654(1,uVar6);
        }
      }
    }
    else {
      if (3 < *(byte *)((int)param_4 + 7)) goto code_r0x0823925e;
code_r0x0823926a:
      if (*(char *)(iRam082393a8 + 6) == '\x01') {
        func_0x08250654(1,3);
        func_0x0825068c();
        iVar5 = func_0x08234b5c();
        if ((*(char *)(iVar5 + 2) == -1) &&
           (iVar5 = func_0x08234b5c(), *(char *)(iVar5 + 1) == '\x05')) {
          if (*pcRam082393c0 == '\0') goto code_r0x08239296;
          if (*pcRam082393c4 == '\0') {
            uStack_74 = 0x50;
            func_0x082ee988(&uStack_7c,&uStack_6c,6);
            func_0x081fde04(&uStack_7c);
            func_0x082ee988(&uStack_7c,(int)&uStack_68 + 2,6);
            func_0x081fde04(&uStack_7c);
          }
        }
        else {
          iVar5 = func_0x08234b5c();
          uVar9 = *(undefined1 *)(iVar5 + 2);
          iVar5 = func_0x08234b5c();
          func_0x082ee038(uRam082393bc,uRam082393c8,4,uVar9,*(undefined1 *)(iVar5 + 1),
                          *(undefined1 *)(iVar13 + 9),*(undefined1 *)(iVar13 + 10));
        }
      }
      else if (*pcRam082393c0 == '\0') {
code_r0x08239296:
        func_0x08248544(1);
        func_0x08237f3c(1,0);
      }
    }
    if ((((int)((*(uint *)(param_4 + 6) & ~*(uint *)(param_4 + 4)) << 0x1e) < 0) &&
        (*(char *)(iRam082393a8 + 6) == '\0')) && (*pcRam082393c0 == '\0')) {
      func_0x08237e1c(param_4);
      return 0;
    }
    break;
  case 8:
    func_0x0823f338(param_3,&uStack_8c,auStack_88);
    if ((uStack_8c & 0xff) == 3) {
      uStack_7c = auStack_88[0] & 0xff;
      if (uStack_7c != 0) {
        return 0;
      }
      uStack_78 = uStack_7c;
      uStack_74 = uStack_7c;
      uStack_70 = uStack_7c;
      uStack_6c = uStack_7c;
      uStack_68 = uStack_7c;
      uStack_64 = uStack_7c;
      uStack_60 = uStack_7c;
      func_0x08237e78(&uStack_7c);
      iVar5 = func_0x082495bc();
      if (iVar5 != 0) {
        return 0;
      }
      iVar5 = func_0x082ea724(&uStack_7c,&uStack_6c,0x10);
      if (iVar5 == 0) {
        return 0;
      }
      func_0x082ee038(uRam082393bc,uRam082393cc,0);
      return 0;
    }
    if ((uStack_8c & 0xff) != 7) {
      return 0;
    }
    if (*(char *)(iRam082393a8 + 6) == '\x01') {
      iVar5 = func_0x08237d24();
      if (iVar5 == 0) {
        uVar6 = 3;
        goto code_r0x08239330;
      }
    }
    else {
      uVar6 = 0;
code_r0x08239330:
      func_0x08250654(1,uVar6);
    }
    func_0x0825068c();
    break;
  case 10:
    switch(param_3) {
    case 0xd:
      *puRam08239618 = 1;
      break;
    case 0xe:
      *puRam08239618 = 0;
      break;
    case 0xf:
      func_0x08248544(0);
      if (*(int *)param_4 != 0) {
        func_0x082eeb08(uRam08239620,uRam0823961c,1,*(int *)param_4);
        return 0;
      }
      func_0x08248526(0);
      aux_082318d4(1,0x5e);
      uStack_90 = 2;
      uStack_8c = 2;
      *puRam08239624 = 1;
      func_0x08236238(0,0);
      func_0x08238974(&uStack_6c,&uStack_8c,0);
      iVar5 = iRam08239628;
      func_0x082387c8(&uStack_7c,&uStack_90,0);
      if ((*(char *)(iVar5 + 6) == '\x01') && (*pcRam0823962c == '\0')) {
        func_0x08279800();
        func_0x0827cc72(1);
      }
      pcVar1 = pcRam08239630;
      if ((*(char *)(iVar5 + 6) == '\0') || (*pcRam08239630 == '\0')) {
        func_0x08250654(0);
        func_0x08250654(1,0);
        func_0x0825068c();
        func_0x082ee038(uRam08239620,uRam08239634,2,*(undefined1 *)(iVar5 + 6),*pcVar1);
      }
      else {
        iVar4 = 0;
        func_0x082387c8(&uStack_7c,&uStack_90,0);
        pcVar1 = pcRam0823962c;
        for (uVar14 = 0; uVar14 < uStack_90; uVar14 = uVar14 + 1) {
          iVar13 = (int)&uStack_7c + uVar14 * 6;
          if ((*(char *)(iVar5 + 6) == '\0') || (uVar14 != 0)) {
            uStack_80 = 0xffffffff;
          }
          else {
            uStack_80 = 0xfffffefd;
            iVar4 = iVar13;
            if (*pcVar1 != '\0') {
              uStack_80 = 0xfffffead;
            }
          }
          func_0x082ee988(auStack_88,iVar13,6);
          func_0x081fde04(auStack_88);
        }
        if (*(char *)(iVar5 + 6) == '\0') {
code_r0x082394ce:
          uVar6 = 0;
        }
        else if (iVar4 == 0) {
          uVar6 = 3;
        }
        else {
          if (*pcRam0823962c == '\0') goto code_r0x082394ce;
          uVar6 = 2;
        }
        func_0x08250654(1,uVar6);
        func_0x0825068c();
        aux_082318d4(1,0x41);
      }
      uVar6 = 1;
code_r0x0823947a:
      func_0x08243da8(uVar6);
      aux_0823181c(0,4,1,0xf,0,0,0,0);
      aux_0823181c(0,4,1,0x10,0,0,0,0);
      return 0;
    case 0x10:
      func_0x082453d0();
      auStack_88[0] = 2;
      *puRam08239624 = 0;
      func_0x08236238(0,0);
      if (*pcRam08239638 != '\0') {
        *pcRam08239638 = '\0';
      }
      pcVar1 = pcRam0823962c;
      if (*pcRam0823962c == '\0') {
        func_0x08279800(1);
        func_0x0827cc72(0);
      }
      uStack_74 = 0;
      if (*pcVar1 == '\0') {
        uStack_74 = 0x10;
      }
      if (((uStack_74 != 0) && (iVar5 = func_0x08234b5c(), *(char *)(iVar5 + 2) == -1)) &&
         (iVar5 = func_0x08234b5c(), *(char *)(iVar5 + 1) == '\x05')) {
        func_0x08238888(&uStack_6c,auStack_88,0);
        for (uVar14 = 0; uVar14 < auStack_88[0]; uVar14 = uVar14 + 1) {
          func_0x082ee988(&uStack_7c,(int)&uStack_6c + uVar14 * 6,6);
          func_0x081fe2fc(&uStack_7c);
        }
      }
      uVar6 = 0;
      goto code_r0x0823947a;
    case 0x11:
    case 0x12:
      aux_0823181c(0,4,1,0xf,0,0,0,0);
      iVar5 = iRam08239628;
      if ((((param_3 == 0x12) && (param_4 != (ushort *)0x0)) && ((byte)*param_4 == 1)) &&
         (*(char *)(iRam08239628 + 0xd) != '\0')) {
        uStack_6c = CONCAT22(uStack_6c._2_2_,2);
        func_0x081def40(0,&uStack_6c);
        *(undefined1 *)(iVar5 + 0xd) = 0;
      }
    }
    break;
  case 0xb:
    if (param_3 == 0x15) {
      func_0x081fe268(0);
    }
    else if (param_3 == 0x19) {
      func_0x0823b0e0(1);
    }
  }
  return 0;
}


/* input 08238dcc function entry 08238a48 (created) */

undefined4 aux_08238a48(int *param_1,undefined4 param_2,uint param_3,ushort *param_4)

{
  char *pcVar1;
  undefined1 *puVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  char cVar7;
  uint uVar8;
  undefined1 uVar9;
  byte bVar10;
  char cVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  bool bVar15;
  undefined1 uStack_97;
  undefined1 uStack_96;
  undefined1 uStack_95;
  undefined4 uStack_94;
  uint uStack_90;
  undefined4 uStack_8c;
  uint auStack_88 [2];
  undefined4 uStack_80;
  uint uStack_7c;
  uint uStack_78;
  uint uStack_74;
  uint uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  uint uStack_64;
  uint uStack_60;
  
  iVar13 = iRam082393a8;
  iVar4 = iRam0823909c;
  iVar5 = iRam08238d60;
  switch(param_2) {
  case 0:
    if (param_3 == 0) {
      func_0x082528d0(iRam08238d60,0,0xe);
      *param_1 = iVar5;
      uStack_90 = 6;
      iVar4 = func_0x081c62f8(0xf318,&uStack_7c,&uStack_90);
      if (iVar4 == 0) {
        func_0x082ee988(iVar5,&uStack_7c,6);
      }
      uStack_90 = 4;
      iVar4 = func_0x081c62f8(0xf30a,&uStack_94,&uStack_90);
      uVar6 = uRam08238d68;
      pcVar1 = pcRam08238d64;
      if (iVar4 == 0) {
        *(undefined1 *)(iVar5 + 6) = (undefined1)uStack_94;
        *(bool *)uVar6 = uStack_94._1_1_ != '\0';
        *(bool *)uRam08238d6c = uStack_94._2_1_ != '\0';
        *pcVar1 = uStack_94._3_1_ != '\0';
      }
      uStack_90 = 1;
      iVar4 = func_0x081c62f8(0xf601,uRam08238d70,&uStack_90);
      if (iVar4 != 0) {
        *(undefined1 *)(iVar5 + 7) = 10;
      }
      puVar2 = puRam08238d74;
      uStack_90 = 1;
      iVar5 = func_0x081c62f8(0xf348,puRam08238d74,&uStack_90);
      if (iVar5 != 0) {
        *puVar2 = 0;
      }
      func_0x081def98(2);
      func_0x082ee038(uRam08238d7c,uRam08238d78,2,*pcVar1,*puVar2);
      func_0x08248544(1);
      func_0x081def30(1,uRam08238d80);
      func_0x081df748();
      puVar2 = puRam08238d84;
      cVar7 = *pcVar1;
      if (cVar7 != '\0') {
        uVar9 = 5;
      }
      else {
        uVar9 = 1;
      }
      *puRam08238d84 = uVar9;
      if (cVar7 != '\0') {
        uVar9 = 2;
      }
      else {
        uVar9 = 1;
      }
      puVar2[1] = uVar9;
      func_0x08237e78(puVar2 + 2);
      func_0x08237a54(1,puVar2 + 0x12,0);
      func_0x081e2d3c(puVar2);
      uStack_8c = 0;
      auStack_88[0] = 4;
      iVar5 = func_0x081c62f8(0xf347,&uStack_8c,auStack_88);
      if (iVar5 == 0) {
        func_0x082ee038(uRam08238d7c,uRam08238d94,4,uStack_8c._1_1_,uStack_8c & 0xff,
                        uStack_8c >> 0x10 & 0xff,uStack_8c >> 0x18);
        uStack_6c = CONCAT31(uStack_6c._1_3_,uStack_8c._1_1_);
        uStack_6c = CONCAT22(10,(undefined2)uStack_6c);
        uVar14 = uStack_8c >> 0x10 & 0xff;
        uVar12 = (uVar14 << 1) / 100;
        uStack_68 = CONCAT22((short)uVar12,(short)((uVar14 * 6) / 100));
        uStack_64 = CONCAT31(uStack_64._1_3_,(char)uVar12);
        uStack_64 = (uint)CONCAT12(uStack_8c._3_1_,(undefined2)uStack_64);
        func_0x081e4af4(&uStack_6c);
        aux_081e3dd0(0x14,&uStack_8c,1);
      }
      else {
        func_0x082eeb08(uRam08238d7c,uRam08238d88,0);
      }
      func_0x08237ee8();
      func_0x08243748();
      uVar6 = func_0x081d2660(uRam08238d8c,1);
      func_0x082ee038(uRam08238d7c,uRam08238d90,1,uVar6);
      return 1;
    }
    return 0;
  case 1:
    if (param_3 == 0x5e) {
      func_0x08248526(0);
      return 0;
    }
    if (param_3 < 0x5f) {
      if (param_3 == 0x41) {
        uStack_94 = 2;
        uStack_90 = 2;
        uStack_96 = 0;
        uStack_95 = 0;
        func_0x08238974(auStack_88,&uStack_94,&uStack_96);
        func_0x082387c8(&uStack_7c,&uStack_90,&uStack_95);
        func_0x082ee038(uRam08238d7c,uRam08238da0,4,uStack_90 != 0,uStack_95,uStack_94 != 0,
                        uStack_96);
        if (*pcRam08238da4 != '\0') {
          return 0;
        }
        if (uStack_90 != 0 || uStack_94 != 0) {
          return 0;
        }
        uStack_8c = 2;
        func_0x08215d98(&uStack_6c,&uStack_8c);
        iVar5 = iRam08238d60;
        for (uVar14 = 0; uVar14 < uStack_8c; uVar14 = uVar14 + 1) {
          iVar13 = (int)&uStack_6c + uVar14 * 0x25;
          iVar4 = func_0x082ea724(iVar13,iVar5,6);
          if (iVar4 != 0) goto code_r0x08238d3e;
        }
        iVar13 = 0;
code_r0x08238d3e:
        func_0x08237e1c(iVar13);
        return 0;
      }
      if (param_3 < 0x42) {
        if (param_3 != 0x40) {
          return 0;
        }
        func_0x082ee038(uRam08238d7c,uRam08238d98,0);
        iVar5 = func_0x081e65a4(0);
        if (iVar5 != 0) {
          uStack_6c = CONCAT22(uStack_6c._2_2_,2);
          func_0x081def40(1,&uStack_6c);
          *(undefined1 *)(iRam08238d60 + 0xd) = 1;
          func_0x08243718();
          return 0;
        }
        func_0x08243718();
        return 0;
      }
      if (param_3 == 0x4c) {
        uStack_68 = CONCAT22(uStack_68._2_2_,0x101);
        uStack_6c = CONCAT13(uStack_6c._3_1_,0x102);
        if ((byte)*param_4 == *(byte *)(iRam0823909c + 7)) {
          return 0;
        }
        func_0x081c6324(0xf601,param_4,1);
        bVar10 = (byte)*param_4;
        if (bVar10 < 0xb) {
          cVar7 = 'd';
        }
        else {
          cVar7 = ('\x14' - bVar10) * '\n';
        }
        if (bVar10 < 10) {
          cVar11 = bVar10 * '\n';
        }
        else {
          cVar11 = 'd';
        }
        uStack_68._0_3_ = CONCAT12(cVar7,(undefined2)uStack_68);
        uStack_6c = CONCAT13(cVar11,(undefined3)uStack_6c);
        iVar5 = func_0x081def40(9,&uStack_6c,7);
        if (iVar5 != 0) {
          return 0;
        }
        *(byte *)(iVar4 + 7) = (byte)*param_4;
        return 0;
      }
      bVar15 = param_3 == 0x4d;
    }
    else {
      if (param_3 == 0x94) {
        if (param_4 == (ushort *)0x0) {
          func_0x082ee038(uRam082390a4,uRam082390a8,1,0);
          iVar5 = func_0x081e6e74(0);
          if (iVar5 != 0) {
            uStack_6c._0_2_ = 1;
            func_0x081def40(1,&uStack_6c,2);
            uStack_6c = CONCAT22(uStack_6c._2_2_,0x101);
            func_0x081def40(1,&uStack_6c,2);
          }
          iVar5 = func_0x081e6e74(1);
          if (iVar5 == 0) {
            return 0;
          }
          uVar6 = 1;
          uStack_6c = CONCAT22(uStack_6c._2_2_,2);
        }
        else {
          func_0x082ee038(uRam082390a4,uRam082390a0,1,1);
          uStack_6c._0_2_ = 1;
          func_0x081def40(0,&uStack_6c,2);
          uStack_6c._0_2_ = 0x101;
          func_0x081def40(0,&uStack_6c,2);
          uVar6 = 0;
          uStack_6c = CONCAT22(uStack_6c._2_2_,2);
        }
        goto code_r0x08238e64;
      }
      if (param_3 < 0x95) {
        if (param_3 != 0x6f) {
          return 0;
        }
        func_0x08237ee8();
        return 0;
      }
      if (param_3 == 0xbd) {
        uStack_6c = CONCAT31(uStack_6c._1_3_,(byte)*param_4);
        func_0x082ee038(uRam082390a4,uRam082390ac,1);
        *(undefined1 *)(iRam0823909c + 8) = (undefined1)uStack_6c;
        func_0x0823e550(1,0xbe,&uStack_6c,1,0);
        return 1;
      }
      bVar15 = param_3 == 0xcc;
    }
    if (bVar15) {
      auStack_88[0] = CONCAT22(auStack_88[0]._2_2_,2);
      uStack_6c = 0;
      uStack_68 = 0;
      iVar5 = func_0x081def70(auStack_88[0],&uStack_6c);
      if ((iVar5 == 0) && (uStack_6c._3_1_ != '\0')) {
        uStack_78 = CONCAT31(uStack_78._1_3_,(byte)*param_4);
        uStack_7c = uRam08238d9c;
        func_0x081def40(2,&uStack_7c,5);
      }
      *(byte *)(iRam08238d60 + 8) = (byte)*param_4;
    }
    break;
  case 2:
    func_0x0823e980(&uStack_97,&uStack_96);
    if (param_4 == (ushort *)0x0) {
      uVar14 = func_0x08241e24(uStack_97,uStack_96);
    }
    else {
      uVar14 = (uint)*param_4;
    }
    iVar5 = iRam0823909c;
    if (uVar14 == 0x9a) {
      return 1;
    }
    if (0x9a < uVar14) {
      if (uVar14 != 0x9b) {
        return 0;
      }
      func_0x082ee038(uRam082390a4,uRam082390b0,1,*(undefined1 *)(iRam0823909c + 6));
      uStack_94 = 2;
      uVar14 = func_0x082173e8();
      if (uVar14 == 2) {
        *(bool *)(iVar5 + 6) = *(char *)(iVar5 + 6) == '\0';
        func_0x082387c8(auStack_88,&uStack_94,&uStack_95);
        pcVar1 = pcRam082390b4;
        if (*(char *)(iVar5 + 6) == '\x01') {
          func_0x08250654(1,3);
          cVar7 = *pcRam082390b8;
          if (cVar7 != '\0') {
            func_0x08279800(1);
          }
          else {
            func_0x08279800();
          }
          func_0x0827cc72(cVar7 == '\0');
          if (uStack_94 == 0) {
            if (*pcVar1 == '\0') {
              uStack_90 = 2;
              func_0x08238888(&uStack_7c,&uStack_90,&uStack_95);
              if (*pcVar1 == '\0') {
                func_0x08248544(1);
                func_0x08237f3c(1,0,0);
              }
              if (uStack_90 == 0) {
                uStack_8c = 2;
                func_0x08215d98(&uStack_6c,&uStack_8c);
                iVar5 = iRam0823909c;
                for (uVar14 = 0; uVar14 < uStack_8c; uVar14 = uVar14 + 1) {
                  iVar13 = (int)&uStack_6c + uVar14 * 0x25;
                  iVar4 = func_0x082ea724(iVar13,iVar5,6);
                  if (iVar4 != 0) {
                    func_0x08237e1c(iVar13);
                    break;
                  }
                }
              }
            }
          }
          else if ((*pcVar1 == '\0') && (uStack_94 < 2)) {
            func_0x08248544(1);
            func_0x08237f3c(1,0,0);
          }
        }
        else {
          func_0x08250654(1,0);
          uVar12 = 0;
          cVar7 = *pcVar1;
          *(undefined1 *)(iVar5 + 6) = 0;
          uStack_64 = 0xffffffff;
          if (cVar7 == '\0') {
            if (uStack_94 != 0) {
              func_0x08237f3c(1,0);
              func_0x08237fb4();
            }
          }
          else {
            uStack_94 = uVar14;
            func_0x08238888(auStack_88,&uStack_94,0);
            for (; uVar12 < uStack_94; uVar12 = uVar12 + 1) {
              func_0x082ee988(&uStack_6c,(int)auStack_88 + uVar12 * 6,6);
              func_0x081fde04(&uStack_6c);
            }
          }
        }
        func_0x0825068c();
        func_0x08237d6c();
      }
      func_0x082528d0(&uStack_68,0,0x10);
      uStack_6c = 0xd;
      func_0x082439a4(&uStack_6c,0);
      return 0;
    }
    if (uVar14 != 0x3e) {
      if (uVar14 != 0x99) {
        return 0;
      }
      func_0x08237fb4();
      func_0x08248526(1);
      func_0x08237f3c(1,1);
      return 0;
    }
    bVar10 = *(byte *)(iRam0823909c + 0xb) ^ 1;
    *(byte *)(iRam0823909c + 0xb) = bVar10;
    if (bVar10 == 0) {
      uVar6 = 4;
    }
    else {
      uVar6 = 3;
    }
    uStack_6c = CONCAT22(uStack_6c._2_2_,2);
code_r0x08238e64:
    func_0x081def40(uVar6,&uStack_6c);
    break;
  case 3:
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    uVar14 = (uint)*param_4;
    func_0x0823e9a8(&uStack_90,&uStack_8c,&uStack_7c,param_3);
    iVar5 = iRam082393a8;
    if (1 < uVar14 - 0x210) {
      return 0;
    }
    uVar12 = auStack_88[0] >> 8;
    auStack_88[0] = auStack_88[0] & 0xffffff00;
    uStack_6c._2_2_ = (ushort)(uStack_6c >> 0x10) & 0xff00;
    uStack_6c = CONCAT22(uStack_6c._2_2_,0x102);
    uStack_68 = CONCAT22(uStack_68._2_2_,0x101);
    uVar8 = (uint)*(byte *)(iRam082393a8 + 7);
    if (uVar14 == 0x211) {
      uStack_7c = uStack_7c + uVar8;
      if (0x13 < uStack_7c) {
        uStack_7c = 0x14;
      }
code_r0x0823910a:
      auStack_88[0] = CONCAT31((int3)uVar12,(char)uStack_7c);
    }
    else if (uStack_7c < uVar8) {
      uStack_7c = uVar8 - uStack_7c;
      goto code_r0x0823910a;
    }
    func_0x081c6324(0xf601,auStack_88,1);
    func_0x08238a30(auStack_88[0] & 0xff);
    pbVar3 = pbRam082393ac;
    if (*pbRam082393ac == 0xff) {
      *pbRam082393ac = (byte)auStack_88[0];
    }
    if ((uint)*pbVar3 != (auStack_88[0] & 0xff)) {
      *pbVar3 = (byte)auStack_88[0];
      func_0x08240234();
    }
    iVar4 = func_0x0823567c();
    uVar12 = auStack_88[0] & 0xff;
    if (iVar4 != 1) {
      if (*(byte *)(iVar5 + 7) != uVar12) {
        if (uVar12 < 0xb) {
          cVar7 = 'd';
        }
        else {
          cVar7 = ('\x14' - (byte)auStack_88[0]) * '\n';
        }
        if (uVar12 < 10) {
          cVar11 = (byte)auStack_88[0] * '\n';
        }
        else {
          cVar11 = 'd';
        }
        uStack_68._0_3_ = CONCAT12(cVar7,(undefined2)uStack_68);
        uStack_6c = CONCAT13(cVar11,(undefined3)uStack_6c);
        iVar4 = func_0x081def40(9,&uStack_6c,7);
        if (iVar4 == 0) {
          *(byte *)(iVar5 + 7) = (byte)auStack_88[0];
        }
      }
      return 1;
    }
    *(byte *)(iVar5 + 7) = (byte)auStack_88[0];
    func_0x0824348e(2,uVar14);
    break;
  case 7:
    if (*param_1 == 0) {
      return 0;
    }
    if (param_3 != uRam082393b0) {
      return 0;
    }
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    if ((byte)param_4[3] < 4) {
      if (*(byte *)((int)param_4 + 7) < 4) {
code_r0x0823925e:
        if ((param_4[3] == 1) && (*(int *)(param_4 + 8) != 2)) goto code_r0x0823926a;
      }
      else {
        uStack_7c = 2;
        aux_082318d4(1,0x41);
        if ((*(char *)(iVar13 + 6) == '\0') || (*pcRam082393b4 == '\0')) {
          func_0x082ee038(uRam082393bc,uRam082393b8,2,*(char *)(iVar13 + 6),*pcRam082393b4);
        }
        else {
          func_0x08238888(&uStack_6c,&uStack_7c,0);
          if ((*(char *)(iVar13 + 6) == '\0') && (*pcRam082393c0 != '\0')) {
            func_0x08237fb4();
          }
          func_0x08250654(0);
          if ((*(char *)(iVar13 + 6) == '\0') || (func_0x08250654(0), *pcRam082393c4 == '\0')) {
            uVar6 = 0;
          }
          else {
            uVar6 = 2;
          }
          func_0x08250654(1,uVar6);
        }
      }
    }
    else {
      if (3 < *(byte *)((int)param_4 + 7)) goto code_r0x0823925e;
code_r0x0823926a:
      if (*(char *)(iRam082393a8 + 6) == '\x01') {
        func_0x08250654(1,3);
        func_0x0825068c();
        iVar5 = func_0x08234b5c();
        if ((*(char *)(iVar5 + 2) == -1) &&
           (iVar5 = func_0x08234b5c(), *(char *)(iVar5 + 1) == '\x05')) {
          if (*pcRam082393c0 == '\0') goto code_r0x08239296;
          if (*pcRam082393c4 == '\0') {
            uStack_74 = 0x50;
            func_0x082ee988(&uStack_7c,&uStack_6c,6);
            func_0x081fde04(&uStack_7c);
            func_0x082ee988(&uStack_7c,(int)&uStack_68 + 2,6);
            func_0x081fde04(&uStack_7c);
          }
        }
        else {
          iVar5 = func_0x08234b5c();
          uVar9 = *(undefined1 *)(iVar5 + 2);
          iVar5 = func_0x08234b5c();
          func_0x082ee038(uRam082393bc,uRam082393c8,4,uVar9,*(undefined1 *)(iVar5 + 1),
                          *(undefined1 *)(iVar13 + 9),*(undefined1 *)(iVar13 + 10));
        }
      }
      else if (*pcRam082393c0 == '\0') {
code_r0x08239296:
        func_0x08248544(1);
        func_0x08237f3c(1,0);
      }
    }
    if ((((int)((*(uint *)(param_4 + 6) & ~*(uint *)(param_4 + 4)) << 0x1e) < 0) &&
        (*(char *)(iRam082393a8 + 6) == '\0')) && (*pcRam082393c0 == '\0')) {
      func_0x08237e1c(param_4);
      return 0;
    }
    break;
  case 8:
    func_0x0823f338(param_3,&uStack_8c,auStack_88);
    if ((uStack_8c & 0xff) == 3) {
      uStack_7c = auStack_88[0] & 0xff;
      if (uStack_7c != 0) {
        return 0;
      }
      uStack_78 = uStack_7c;
      uStack_74 = uStack_7c;
      uStack_70 = uStack_7c;
      uStack_6c = uStack_7c;
      uStack_68 = uStack_7c;
      uStack_64 = uStack_7c;
      uStack_60 = uStack_7c;
      func_0x08237e78(&uStack_7c);
      iVar5 = func_0x082495bc();
      if (iVar5 != 0) {
        return 0;
      }
      iVar5 = func_0x082ea724(&uStack_7c,&uStack_6c,0x10);
      if (iVar5 == 0) {
        return 0;
      }
      func_0x082ee038(uRam082393bc,uRam082393cc,0);
      return 0;
    }
    if ((uStack_8c & 0xff) != 7) {
      return 0;
    }
    if (*(char *)(iRam082393a8 + 6) == '\x01') {
      iVar5 = func_0x08237d24();
      if (iVar5 == 0) {
        uVar6 = 3;
        goto code_r0x08239330;
      }
    }
    else {
      uVar6 = 0;
code_r0x08239330:
      func_0x08250654(1,uVar6);
    }
    func_0x0825068c();
    break;
  case 10:
    switch(param_3) {
    case 0xd:
      *puRam08239618 = 1;
      break;
    case 0xe:
      *puRam08239618 = 0;
      break;
    case 0xf:
      func_0x08248544(0);
      if (*(int *)param_4 != 0) {
        func_0x082eeb08(uRam08239620,uRam0823961c,1,*(int *)param_4);
        return 0;
      }
      func_0x08248526(0);
      aux_082318d4(1,0x5e);
      uStack_90 = 2;
      uStack_8c = 2;
      *puRam08239624 = 1;
      func_0x08236238(0,0);
      func_0x08238974(&uStack_6c,&uStack_8c,0);
      iVar5 = iRam08239628;
      func_0x082387c8(&uStack_7c,&uStack_90,0);
      if ((*(char *)(iVar5 + 6) == '\x01') && (*pcRam0823962c == '\0')) {
        func_0x08279800();
        func_0x0827cc72(1);
      }
      pcVar1 = pcRam08239630;
      if ((*(char *)(iVar5 + 6) == '\0') || (*pcRam08239630 == '\0')) {
        func_0x08250654(0);
        func_0x08250654(1,0);
        func_0x0825068c();
        func_0x082ee038(uRam08239620,uRam08239634,2,*(undefined1 *)(iVar5 + 6),*pcVar1);
      }
      else {
        iVar4 = 0;
        func_0x082387c8(&uStack_7c,&uStack_90,0);
        pcVar1 = pcRam0823962c;
        for (uVar14 = 0; uVar14 < uStack_90; uVar14 = uVar14 + 1) {
          iVar13 = (int)&uStack_7c + uVar14 * 6;
          if ((*(char *)(iVar5 + 6) == '\0') || (uVar14 != 0)) {
            uStack_80 = 0xffffffff;
          }
          else {
            uStack_80 = 0xfffffefd;
            iVar4 = iVar13;
            if (*pcVar1 != '\0') {
              uStack_80 = 0xfffffead;
            }
          }
          func_0x082ee988(auStack_88,iVar13,6);
          func_0x081fde04(auStack_88);
        }
        if (*(char *)(iVar5 + 6) == '\0') {
code_r0x082394ce:
          uVar6 = 0;
        }
        else if (iVar4 == 0) {
          uVar6 = 3;
        }
        else {
          if (*pcRam0823962c == '\0') goto code_r0x082394ce;
          uVar6 = 2;
        }
        func_0x08250654(1,uVar6);
        func_0x0825068c();
        aux_082318d4(1,0x41);
      }
      uVar6 = 1;
code_r0x0823947a:
      func_0x08243da8(uVar6);
      aux_0823181c(0,4,1,0xf,0,0,0,0);
      aux_0823181c(0,4,1,0x10,0,0,0,0);
      return 0;
    case 0x10:
      func_0x082453d0();
      auStack_88[0] = 2;
      *puRam08239624 = 0;
      func_0x08236238(0,0);
      if (*pcRam08239638 != '\0') {
        *pcRam08239638 = '\0';
      }
      pcVar1 = pcRam0823962c;
      if (*pcRam0823962c == '\0') {
        func_0x08279800(1);
        func_0x0827cc72(0);
      }
      uStack_74 = 0;
      if (*pcVar1 == '\0') {
        uStack_74 = 0x10;
      }
      if (((uStack_74 != 0) && (iVar5 = func_0x08234b5c(), *(char *)(iVar5 + 2) == -1)) &&
         (iVar5 = func_0x08234b5c(), *(char *)(iVar5 + 1) == '\x05')) {
        func_0x08238888(&uStack_6c,auStack_88,0);
        for (uVar14 = 0; uVar14 < auStack_88[0]; uVar14 = uVar14 + 1) {
          func_0x082ee988(&uStack_7c,(int)&uStack_6c + uVar14 * 6,6);
          func_0x081fe2fc(&uStack_7c);
        }
      }
      uVar6 = 0;
      goto code_r0x0823947a;
    case 0x11:
    case 0x12:
      aux_0823181c(0,4,1,0xf,0,0,0,0);
      iVar5 = iRam08239628;
      if ((((param_3 == 0x12) && (param_4 != (ushort *)0x0)) && ((byte)*param_4 == 1)) &&
         (*(char *)(iRam08239628 + 0xd) != '\0')) {
        uStack_6c = CONCAT22(uStack_6c._2_2_,2);
        func_0x081def40(0,&uStack_6c);
        *(undefined1 *)(iVar5 + 0xd) = 0;
      }
    }
    break;
  case 0xb:
    if (param_3 == 0x15) {
      func_0x081fe268(0);
    }
    else if (param_3 == 0x19) {
      func_0x0823b0e0(1);
    }
  }
  return 0;
}


/* input 08239112 : no PUSH {..,LR} found within 0x400 bytes */

/* input 081eae04 function entry 081ead94 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_081ead94(uint param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  undefined1 auStack_24 [8];
  
  iVar1 = func_0x081e2c60();
  iVar2 = func_0x081e6cc8();
  uVar5 = 0;
  func_0x082ee038(_DAT_081eae40,_DAT_081eae3c,4,*(undefined1 *)(iVar1 + 0xc),param_1,
                  *(undefined1 *)(iVar2 + 3),*(undefined1 *)(iVar2 + 4));
  if (*(byte *)(iVar1 + 0xc) != param_1) {
    *(char *)(iVar1 + 0xc) = (char)param_1;
  }
  for (; uVar5 != 7; uVar5 = uVar5 + 1) {
    uVar4 = 1 << (uVar5 & 0xff);
    if (param_1 == 0) {
      if ((*(byte *)(iVar2 + 4) & uVar4) != 0) {
        uVar3 = func_0x081e7284(uVar4 & 0xff);
        func_0x081e7218(uVar3,auStack_24);
        *(byte *)(iVar2 + 4) = *(byte *)(iVar2 + 4) & ~(byte)uVar4;
        aux_081e3dd0(0,auStack_24,2);
      }
    }
    else if ((*(byte *)(iVar2 + 3) & uVar4) != 0) {
      uVar3 = func_0x081e7284(uVar4 & 0xff);
      func_0x081e7218(uVar3,auStack_24);
      aux_081e3dd0(1,auStack_24,2);
      *(byte *)(iVar2 + 4) = *(byte *)(iVar2 + 4) | (byte)uVar4;
    }
  }
  if ((param_1 != 0) && (*(char *)(iVar1 + 6) != '\0')) {
    func_0x081e1118();
  }
  return;
}

