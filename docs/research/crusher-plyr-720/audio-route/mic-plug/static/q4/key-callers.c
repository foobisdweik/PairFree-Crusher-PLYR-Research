/* Functions containing given addresses. */

/* input 0813f8dc function entry 0813f814 (created) */

undefined4
aux_0813f814(int *param_1,undefined4 param_2,uint param_3,ushort *param_4,undefined4 param_5)

{
  int *piVar1;
  short sVar2;
  bool bVar3;
  byte *pbVar4;
  short *psVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  undefined4 uVar10;
  int *piVar11;
  int *piVar12;
  undefined1 uVar13;
  undefined4 *puVar14;
  undefined4 uVar15;
  uint uVar16;
  byte bVar17;
  char *pcVar18;
  uint uVar19;
  undefined4 uVar20;
  char cStack_42;
  byte bStack_41;
  undefined2 uStack_40;
  undefined4 uStack_3c;
  undefined2 uStack_38;
  
  switch(param_2) {
  case 0:
    if (param_3 != 0) {
      return 1;
    }
    func_0x081e75f8(uRam0813fb18,uRam0813fb14);
    iVar7 = iRam0813fb1c;
    *param_1 = iRam0813fb1c;
    func_0x08152250(iVar7,0,0x34);
    puVar14 = (undefined4 *)*param_1;
    *puVar14 = 0;
    *(undefined1 *)((int)puVar14 + 9) = 0xfe;
    *(undefined1 *)((int)puVar14 + 7) = 0;
    func_0x081455f0();
    func_0x081430ee(0x23,8,0,0,0);
    return 1;
  case 1:
    pcVar18 = (char *)*param_1;
    uVar6 = func_0x0814006c(param_1,param_3,param_4,param_5);
    psVar5 = psRam0813fe6c;
    if (param_3 == 0x2b) {
      func_0x081e75f8(uRam0813fe44,uRam0813fe64,1,*psRam0813fe6c);
      iVar7 = func_0x0813e2ec();
      if (iVar7 == 0) {
        *psRam0813fe5c = *psRam0813fe68;
      }
      else {
        sVar2 = *psVar5;
        *psRam0813fe5c = 0;
        if (sVar2 == 0) {
          if (*psRam0813fe68 == 0x95) {
            uVar20 = 7;
          }
          else {
            uVar20 = 5;
          }
          *psVar5 = 1;
          func_0x0813f5f0(0x55);
          uVar10 = 0x5dc;
code_r0x0813fd20:
          func_0x08133f84(0,4,1,uVar20,0,0,0,uVar10);
        }
      }
    }
    else if (param_3 < 0x2c) {
      if (param_3 == 0x1b) {
        uVar19 = func_0x0810785c();
        func_0x081e7a40(uRam0813fe44,uRam0813fe60,1,uVar19);
        if (uVar19 < 0x10) {
          func_0x081406b8();
        }
      }
      else if (param_3 < 0x1c) {
        if (param_3 == 4) {
          if (*pcVar18 != '\0') {
            pcVar18[4] = '\0';
code_r0x0813fd88:
            func_0x0813f624(pcVar18);
            goto code_r0x0813fd3e;
          }
        }
        else if (param_3 == 0xf) {
          iVar7 = *param_1;
          if (iVar7 == 0) {
            uVar6 = 0;
          }
          else {
            uVar6 = 0;
            if (*(char *)(iVar7 + 1) != '\0') {
              iVar8 = func_0x0813d5d4();
              if ((*(char *)(iVar7 + 3) == '\0') && (*(byte *)(iVar8 + 3) < 2)) {
                if (*(char *)(iVar7 + 7) == '\0') {
                  uVar6 = 1;
                }
                else {
                  uVar6 = 2;
                }
              }
              else {
                uVar6 = 3;
              }
            }
          }
          func_0x08144cfc(uVar6);
          goto code_r0x0813fd3e;
        }
      }
      else if ((param_3 == 0x2a) && (*psRam0813fe5c != 0)) {
        uVar10 = 0;
        uVar20 = 0x2b;
        goto code_r0x0813fd20;
      }
    }
    else if (param_3 == 0x73) {
      piVar9 = (int *)func_0x081c9554();
      uVar16 = piVar9[1] + *piVar9;
      uVar19 = 0;
      if (uVar16 != 0) {
        uVar19 = (uint)(piVar9[1] * 100) / uVar16 & 0xff;
      }
      piVar12 = piVar9 + 2;
      while (piVar9 + 6 != piVar12) {
        piVar1 = piVar12 + 4;
        piVar11 = piVar12 + 1;
        uVar16 = *piVar1 + *piVar12;
        piVar12 = piVar11;
        if ((uVar16 != 0) && (uVar16 = (uint)(*piVar1 * 100) / uVar16 & 0xff, uVar19 < uVar16)) {
          uVar19 = uVar16;
        }
      }
      uStack_3c = CONCAT22(uStack_3c._2_2_,(short)(uVar19 << 8)) | 2;
      func_0x08144790(0x18,&uStack_3c,2);
    }
    else {
      if (param_3 < 0x74) {
        if (param_3 == 0x4a) {
          func_0x081e75f8(uRam0813ffb4,uRam0813ffb0,0);
          func_0x0813f6a8(*param_1,0);
        }
        else {
          if (param_3 != 0x5f) goto code_r0x0813fcb0;
          if (*pcVar18 != '\0') goto code_r0x0813fd88;
        }
      }
      else {
        if (param_3 != 0xaf) goto code_r0x0813fcb0;
        iVar7 = func_0x08131cd0(2);
        if (iVar7 == 0) {
          func_0x08145078(0xf,0x1e,0);
          func_0x08145a0c(0x41);
          func_0x08133f84(0,4,1,0x29,0,0,0,0);
          func_0x0813f70c(*param_1,1);
        }
        else {
          func_0x08145078(0xf,0x1e,0);
          func_0x08145a0c(1);
          func_0x08133f84(0,4,1,8,0,0,0,0);
        }
      }
code_r0x0813fd3e:
      uVar6 = 1;
    }
code_r0x0813fcb0:
    if (6 < param_3 - 5) {
      return uVar6;
    }
    iVar7 = func_0x0811fdcc();
    if (iVar7 == 0) {
      bVar3 = false;
    }
    else {
      iVar7 = func_0x0811fdcc();
      if (iVar7 == 1) {
        iVar7 = func_0x0811fb74();
        bVar3 = false;
        if (iVar7 != 1) {
          bVar3 = true;
        }
      }
      else {
        bVar3 = true;
      }
    }
    func_0x081e75f8(uRam0813fe44,uRam0813fe58,1,param_3);
    if (bVar3) {
      return 1;
    }
    if (param_3 == 5) {
      if (param_4 == (ushort *)0x0) {
        uVar13 = 1;
      }
      else {
        uVar13 = (undefined1)*param_4;
      }
      uVar6 = 1;
    }
    else {
      if (param_3 != 6) {
        if (param_3 != 7) {
          if (param_3 == 8) {
            if (param_4 == (ushort *)0x0) {
              pcVar18[8] = '\x01';
            }
            func_0x0813d4bc(param_4 != (ushort *)0x0,0,1);
            return 1;
          }
          if (param_3 != 9) {
            if (param_3 == 10) {
              pcVar18[8] = '\x01';
              uVar6 = 1;
            }
            else {
              if (param_3 != 0xb) {
                return 1;
              }
              func_0x081e75f8(uRam0813ffb4,uRam0813ffb8,0);
              pcVar18[8] = '\x01';
              uVar6 = 0;
            }
            func_0x0813d4bc(0,0,uVar6);
            return 1;
          }
          pcVar18[8] = '\x01';
          func_0x0813d4bc(0,1,param_4 != (ushort *)0x0,0);
LAB_0813f912:
          return 0;
        }
        uStack_3c = uStack_3c & 0xffffff00;
        func_0x0812f0dc(&uStack_3c);
        if ((uStack_3c & 0xff) != 0) {
          func_0x0814e074();
        }
code_r0x0813fa48:
        func_0x0813f6a8(*param_1,param_4);
        return 1;
      }
      uVar13 = 1;
      uVar6 = 0;
    }
    func_0x0813f70c(*param_1,uVar6,uVar13);
    return 1;
  case 2:
    pcVar18 = (char *)*param_1;
    func_0x081435c0(&cStack_42,&bStack_41);
    if ((pcVar18[9] == cStack_42) && (bStack_41 == 0)) {
      pcVar18[9] = -2;
      func_0x0813f624(pcVar18);
    }
    if (*pcVar18 == '\x01') {
      return 1;
    }
    if (param_4 == (ushort *)0x0) {
      uVar19 = func_0x08144cf0(cStack_42,bStack_41);
    }
    else {
      uVar19 = (uint)*param_4;
    }
    pbVar4 = pbRam0813fb30;
    if (uVar19 == 0x95) {
      *puRam0813fb24 = 0x95;
      uVar20 = 0;
      uVar15 = 0x2b;
      uVar10 = 4;
code_r0x0813f9c8:
      uVar6 = 0;
      goto code_r0x0813f9ca;
    }
    if (uVar19 < 0x96) {
      if (0x19 < uVar19) {
        return 0;
      }
      if (uVar19 < 0x16) {
        if (uVar19 != 2) {
          if (uVar19 == 3) {
            func_0x0813d524(0,0,0);
            func_0x08145078(0,0x1e,1);
            return 0;
          }
          return 0;
        }
        uVar6 = 0x85;
code_r0x0813f9e0:
        func_0x08133f84(0,4,1,uVar6,0,0,0,0);
        return 1;
      }
      switch(uVar19) {
      case 0x16:
        iVar7 = func_0x0814e4a4();
        if (iVar7 != 0) {
          uVar6 = func_0x0811e848(3);
          func_0x081e75f8(uRam0813fb18,uRam0813fb20,1,uVar6);
          pcVar18[1] = '\0';
          return 1;
        }
        uVar6 = 8;
        goto code_r0x0813f9e0;
      case 0x17:
        if (pcVar18[1] != '\0') {
          return 0;
        }
        func_0x0813d4bc(1,0,0,0);
        func_0x08145bfc();
        func_0x08145078(0xe,0x1e,0);
        uVar20 = 700;
        uVar15 = 0xa6;
        uVar10 = 3;
        goto code_r0x0813f9c8;
      case 0x18:
        func_0x08133f84(0,4,1,0xaf,0,0,0,0);
        if (0xf < bStack_41 - 0x21) {
          return 1;
        }
        pcVar18[9] = cStack_42;
        return 1;
      case 0x19:
        goto code_r0x0813fa46;
      default:
        goto LAB_0813f912;
      }
    }
    if (uVar19 == 0x300) {
      bVar17 = 1;
      uStack_40._0_1_ = 0;
      uStack_3c = 1;
      iVar7 = func_0x080dce6c(0x183a,&uStack_40,&uStack_3c);
      if (iVar7 == 0) {
        bVar17 = (byte)uStack_40 ^ 1;
      }
      uStack_3c = 1;
      uStack_40 = CONCAT11(uStack_40._1_1_,bVar17);
      uVar6 = func_0x080dce98(0x183a,&uStack_40);
      func_0x081e75f8(uRam0813fb18,uRam0813fb28,1,uVar6);
code_r0x0813fa8e:
      func_0x0813f6a8(*param_1,0);
      return 0;
    }
    if (0x300 < uVar19) {
      if (uVar19 != 0x301) {
        if (uVar19 != 0x400) {
          return 0;
        }
        iVar7 = func_0x0814a31c(1);
        if (iVar7 == 0xffff) {
          return 0;
        }
        func_0x08148dd8(iVar7,1);
        return 0;
      }
      uStack_40 = 0;
      uStack_3c = 2;
      iVar7 = func_0x080dce6c(0x1839,&uStack_40,&uStack_3c);
      if (iVar7 == 0) {
        uStack_40 = uStack_40 ^ 1;
      }
      else {
        uStack_40 = 1;
      }
      uStack_3c = 2;
      uVar6 = func_0x080dce98(0x1839,&uStack_40,2);
      func_0x081e75f8(uRam0813fb18,uRam0813fb2c,3,uVar6,(byte)uStack_40,uStack_40._1_1_,uVar6);
      goto code_r0x0813fa8e;
    }
    if (uVar19 != 0x10b) {
      if (uVar19 == 0x214) {
        if ((*pbRam0813fb30 ^ 1) == 0) {
          uVar6 = 8;
        }
        else {
          uVar6 = 0;
        }
        *pbRam0813fb30 = *pbRam0813fb30 ^ 1;
        uVar6 = func_0x08125700(uVar6);
        func_0x081e75f8(uRam0813fb18,uRam0813fb34,2,*pbVar4,uVar6);
        return 0;
      }
      if (uVar19 != 0x96) {
        return 0;
      }
      func_0x08152250(&uStack_3c,0,0x14);
      uStack_3c = 10;
      uStack_38 = 3;
      func_0x081458c8(&uStack_3c,0);
      *puRam0813fb24 = 0x96;
      uVar6 = 0x2b;
      goto code_r0x0813f9e0;
    }
    func_0x0813f5f0(0x56);
code_r0x0813fa46:
    param_4 = (ushort *)0x0;
    goto code_r0x0813fa48;
  default:
    goto LAB_0813f912;
  case 6:
    func_0x081e75f8(uRam0813fe44,uRam0813fe40,1,param_3);
    if (((param_3 == uRam0813fe48) && (0xf < *param_4)) && (param_4[1] < 0x10)) {
      func_0x0813403c(1,0x1b);
      func_0x08133f84(0,4,1,0x1b,0,0,0,uRam0813fe4c);
    }
    uVar6 = func_0x0813ffec(param_1,param_3,param_4,param_5);
    return uVar6;
  case 7:
    if (*param_1 == 0) {
      return 0;
    }
    uVar6 = func_0x08140070(param_1,param_3,param_4,param_5);
    if (param_3 != uRam0813fe50) {
      return uVar6;
    }
    if (param_4 == (ushort *)0x0) {
      return uVar6;
    }
    if ((byte)param_4[3] == 0) {
      return uVar6;
    }
    if ((byte)param_4[3] - 2 < 2) {
      return uVar6;
    }
    if (*(char *)((int)param_4 + 7) != '\0') {
      return uVar6;
    }
    func_0x0813403c(1,0x1b);
    uVar15 = 0x1b;
    uVar20 = uRam0813fe4c;
    break;
  case 8:
    if (*param_1 == 0) {
      return 0;
    }
    func_0x08143e40(param_3,&uStack_40,&uStack_3c);
    uVar6 = func_0x08140334(param_1,param_3,param_4,param_5);
    if ((char)uStack_3c != '\0') {
      return uVar6;
    }
    if ((byte)uStack_40 == '\x04') {
      func_0x0813f624(*param_1);
      return uVar6;
    }
    if ((byte)uStack_40 != '\a') {
      if ((byte)uStack_40 == '\b') {
        func_0x0813403c(1,0x1b);
        return uVar6;
      }
      return uVar6;
    }
    iVar7 = func_0x0811df08();
    if ((iVar7 == 0) && (iVar7 = func_0x0814b470(), iVar7 == 0)) {
      uVar20 = 0x9c4;
      uVar15 = 0x8d;
      uVar10 = 4;
      goto code_r0x0813f9ca;
    }
    func_0x0813403c(1,0x1b);
    func_0x0813403c(1,0x8d);
    func_0x08133f84(0,4,1,0x1b,0,0,0,uRam0813fe54);
    uVar15 = 0x8d;
    uVar20 = 10000;
  }
  uVar10 = 4;
code_r0x0813f9ca:
  func_0x08133f84(0,uVar10,1,uVar15,0,0,0,uVar20);
  return uVar6;
}


/* input 08141304 function entry 08141044 (created) */

undefined4 aux_08141044(undefined4 param_1,undefined4 param_2,int param_3,ushort *param_4)

{
  byte bVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  char cStack_29;
  undefined4 uStack_28;
  undefined2 uStack_24;
  
  switch(param_2) {
  case 0:
    if (param_3 != 0) {
      return 1;
    }
    func_0x081e75f8(uRam0814131c,uRam08141318);
    return 1;
  default:
    goto LAB_0814107c;
  case 2:
    cStack_29 = '\0';
    uStack_28 = CONCAT31(uStack_28._1_3_,0xff);
    func_0x081435c0(&cStack_29,&uStack_28);
    if (param_4 == (ushort *)0x0) {
      uVar11 = func_0x08144cf0(cStack_29,uStack_28 & 0xff);
    }
    else {
      uVar11 = (uint)*param_4;
    }
    if ((uVar11 & 0xfffb) == 0x1a) {
      if (uVar11 == 0x1e) {
        func_0x08140f0c();
      }
      else if (uVar11 == 0x1a) {
        func_0x08140fc8(0);
      }
      return 1;
    }
    return 0;
  case 6:
    if (param_3 != iRam08141350) {
      return 0;
    }
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    if (*(char *)((int)param_4 + 7) != (char)param_4[4]) {
      func_0x081e75f8(uRam0814131c,uRam08141354,5,*(char *)((int)param_4 + 7),(char)param_4[4],
                      *(undefined4 *)((int)param_4 + 3),*(undefined2 *)((int)param_4 + 1),
                      (char)*param_4);
    }
    if (*(char *)((int)param_4 + 7) == '\0') {
      if ((char)param_4[4] != '\x03') {
        return 0;
      }
      uVar2 = 2;
    }
    else {
      if (*(char *)((int)param_4 + 7) != '\x03') {
        return 0;
      }
      if ((char)param_4[4] != '\0') {
        return 0;
      }
      uVar2 = 3;
    }
    break;
  case 7:
    if (param_3 != iRam08141320) {
      return 0;
    }
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    uVar3 = func_0x080fb968();
    uVar4 = func_0x0811d508();
    iVar5 = func_0x081e3ed8(param_4,uVar4,6);
    uVar4 = *(undefined4 *)(param_4 + 6);
    uVar8 = *(undefined4 *)(param_4 + 4);
    uVar9 = (uint)*(byte *)((int)param_4 + 7);
    uVar10 = (uint)(byte)param_4[3];
    uVar11 = (uint)*param_4;
    uVar12 = *(uint *)(param_4 + 1);
    uVar7 = (uint)(iVar5 != 0);
    func_0x081e75f8(uRam0814131c,uRam08141324,8,uVar3,uVar7,uVar12,uVar11,uVar10,uVar9,uVar8,uVar4);
    if ((uVar3 & 0xbf) != 0) {
      return 0;
    }
    uVar3 = (uint)(byte)param_4[3];
    if ((uVar3 - 2 < 2) && (*(char *)((int)param_4 + 7) == '\0')) {
      func_0x081e75f8(uRam0814131c,uRam08141328,0,uVar3,uVar7,uVar12,uVar11,uVar10,uVar9,uVar8,uVar4
                     );
      return 0;
    }
    if (((uVar3 != 5) && (*(char *)((int)param_4 + 7) == '\x05')) && (iVar5 != 0)) {
      uStack_28 = 0;
      uStack_24 = 0;
      iVar6 = func_0x0811e246(param_4,&uStack_28);
      uVar3 = func_0x08120430(param_4,0x10);
      uVar7 = func_0x0811e202(param_4);
      uVar12 = uStack_28 & 0xffff;
      uVar11 = uVar7;
      uVar10 = uVar3;
      func_0x081e75f8(uRam0814131c,uRam0814132c,5,iVar6,uStack_28 >> 0x10,uVar12,uVar7,uVar3,uVar9,
                      uVar8,uVar4);
      if (*pcRam08141330 == '\x02') {
        if (((iVar6 == 0) && (uStack_28._2_2_ == 0x75)) && ((uStack_28 & 0xffff) == 0x100)) {
          func_0x0814069c(param_4);
        }
        else if ((-1 < (int)(uVar7 << 0x11)) && (uVar3 == 0)) {
          func_0x0814b51c(0,0,param_4);
        }
      }
      func_0x08140a10(0);
    }
    if ((((byte)param_4[3] < 4) && (3 < *(byte *)((int)param_4 + 7))) && (iVar5 != 0)) {
      iVar5 = func_0x08120430(param_4,0x10);
      iVar6 = func_0x0811e202(param_4);
      func_0x081e75f8(uRam0814131c,uRam08141334,2,iVar6,iVar5,uVar12,uVar11,uVar10,uVar9,uVar8,uVar4
                     );
      if ((-1 < iVar6 << 0x11) && (iVar5 == 0)) {
        return 0;
      }
      if (*pcRam08141330 != '\x02') {
        return 0;
      }
      func_0x0814069c(param_4);
      return 0;
    }
    if ((byte)param_4[3] == 0) {
      return 0;
    }
    if (*(char *)((int)param_4 + 7) != '\0') {
      return 0;
    }
    if (iVar5 == 0) {
      return 0;
    }
    bVar1 = *pbRam08141338;
    uVar3 = func_0x081408a4();
    func_0x081e75f8(uRam0814131c,uRam0814133c,2,(uint)bVar1,uVar3,uVar12,uVar11,uVar10,uVar9,uVar8,
                    uVar4);
    if (bVar1 <= uVar3) {
      return 0;
    }
    uVar2 = 1;
    break;
  case 8:
    cStack_29 = '\0';
    uStack_28 = (uint)uStack_28._1_3_ << 8;
    func_0x08143e40(param_3,&cStack_29,&uStack_28);
    uVar2 = (undefined1)uStack_28;
    if (cStack_29 == '\x03') {
      if ((uStack_28 & 0xff) == 0) {
        func_0x081e75f8(uRam0814131c,uRam08141344,0);
        func_0x08152250(pbRam08141338,0,3);
        *puRam08141348 = uVar2;
        if (*pcRam0814134c != '\0') {
          func_0x08140be8();
        }
      }
    }
    else if ((cStack_29 == '\x04') && ((uStack_28 & 0xff) == 0)) {
      func_0x081e75f8(uRam0814131c,uRam08141340,0);
      func_0x08152250(pbRam08141338,0,3);
      func_0x081490f0(0);
    }
    goto LAB_0814107c;
  }
  func_0x08140a10(uVar2);
LAB_0814107c:
  return 0;
}


/* input 08141d84 function entry 08141d24 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_08141d24(undefined4 param_1,undefined4 param_2,ushort *param_3,undefined4 param_4)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uStack_14;
  
  uStack_14 = param_4;
  func_0x081435c0((int)&uStack_14 + 2,(int)&uStack_14 + 3,param_2,param_4,param_1,param_2,param_3);
  if (param_3 == (ushort *)0x0) {
    uVar3 = func_0x08144cf0(uStack_14._2_1_,uStack_14._3_1_);
  }
  else {
    uVar3 = (uint)*param_3;
  }
  bVar1 = func_0x08141abc();
  func_0x081e75f8(_DAT_08141d98,_DAT_08141d94,1,bVar1 ^ 1);
  if ((bVar1 ^ 1) == 0) {
    uVar2 = 0;
    if (uVar3 != 0) {
      uVar2 = func_0x08141bdc(0,param_1,uVar3);
    }
  }
  else {
    uVar3 = 0;
    uVar2 = uVar3;
  }
  func_0x081e75f8(_DAT_08141d98,_DAT_08141d9c,2,uVar3,uVar2);
  if (uVar2 == 0) {
    uVar3 = 0;
  }
  return uVar3;
}


/* input 08141e78 function entry 08141dfc (created) */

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


/* input 08142714 function entry 081426a0 (created) */

int aux_081426a0(int *param_1,undefined4 param_2,uint param_3,ushort *param_4)

{
  undefined1 uVar1;
  char cVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined2 *puVar7;
  int iVar8;
  undefined1 uStack_1a;
  undefined1 auStack_19 [5];
  
  switch(param_2) {
  case 0:
    if (param_3 == 0) {
      func_0x081e75f8(uRam081428d8,uRam081428d4);
      *param_1 = (int)param_4;
      func_0x0814265c();
    }
    else if (param_3 == 1) {
      func_0x081e75f8(uRam081428d8,uRam081428dc,0);
      func_0x0814265c();
      return 1;
    }
    return 1;
  case 1:
    iVar8 = *param_1;
    if (iVar8 != 0) {
      iVar5 = func_0x08142304(*(undefined2 *)(iVar8 + 2));
      if (param_3 == 0xf) {
        if (iVar5 != 0x20) {
          func_0x08144cfc();
          return 1;
        }
      }
      else if (param_3 == 0x10) {
        iVar8 = func_0x08142474(*(undefined2 *)(iVar8 + 2));
        return iVar8;
      }
    }
    break;
  case 2:
    iVar8 = *param_1;
    func_0x081435c0(&uStack_1a,auStack_19);
    if (param_4 == (ushort *)0x0) {
      uVar4 = func_0x08144cf0(uStack_1a,auStack_19[0]);
    }
    else {
      uVar4 = (uint)*param_4;
    }
    if ((uVar4 != 0x3e) || (*(short *)(iVar8 + 2) == 0x400)) goto code_r0x08142702;
    *(byte *)(iVar8 + 6) = *(byte *)(iVar8 + 6) ^ 1;
    iVar5 = func_0x081ded28();
    if (*(byte *)(iVar8 + 6) == 0) {
      if (iVar5 == 0) goto code_r0x0814273a;
    }
    else if (iVar5 == 1) {
code_r0x0814273a:
      *(byte *)(iVar8 + 6) = *(byte *)(iVar8 + 6) ^ 1;
    }
    iVar3 = func_0x08142544(*(undefined1 *)(iVar8 + 6));
    func_0x081e75f8(uRam081428d8,uRam081428e0,3,*(undefined1 *)(iVar8 + 6),iVar5,iVar3);
    if (iVar3 != 0) {
      return iVar3;
    }
code_r0x08142702:
    iVar8 = func_0x08142348(uVar4);
    return iVar8;
  case 6:
    if (param_3 == uRam081428e4) {
      puVar7 = (undefined2 *)*param_1;
      uVar1 = func_0x08145934();
      func_0x081e75f8(uRam081428d8,uRam081428fc,4,*puVar7,puVar7[1],(char)param_4[3],uVar1);
      if ((char)param_4[3] == '\0') goto code_r0x0814285a;
      if ((puVar7[1] != 0x10) && (puVar7[1] != 0x80)) {
        return 0;
      }
      uVar6 = 0;
    }
    else {
      if (param_3 < uRam081428e4) {
        if (param_3 == uRam081428e8) {
          if (param_4 == (ushort *)0x0) {
            return 0;
          }
          uVar4 = (uint)param_4[1];
          iVar8 = *param_1;
          func_0x081e75f8(uRam081428d8,uRam081428f4,2,*param_4,uVar4);
          if ((param_4[1] != 0x10) && (param_4[1] != 0x80)) {
            func_0x0814232c();
          }
          if (4 < param_4[1]) {
            iVar8 = func_0x08142304();
            func_0x081e75f8(uRam081428d8,uRam081428f8,1,iVar8,uVar4);
            if (iVar8 != 0x20) {
              *(ushort *)*param_1 = *param_4;
              *(ushort *)(*param_1 + 2) = param_4[1];
            }
            func_0x0814265c();
            return 0;
          }
        }
        else {
          if (param_3 != uRam081428e8 + 1) {
            return 0;
          }
          if (param_4 == (ushort *)0x0) {
            return 0;
          }
          iVar8 = *param_1;
          if (iVar8 == 0) {
            return 0;
          }
          if (-1 < (int)((uint)*(byte *)((int)param_4 + 9) << 0x1f)) {
            return 0;
          }
          if ((int)((uint)(byte)param_4[5] << 0x1f) < 0) {
            return 0;
          }
          uVar4 = func_0x0810785c();
          iVar5 = func_0x081124d8(1);
          func_0x081e75f8(uRam081428d8,uRam08142900,2,uVar4,iVar5);
          if (0xf < uVar4) {
            return 0;
          }
          if (iVar5 != 0xffff) {
            return 0;
          }
          func_0x0814232c();
        }
        if (*(char *)(iVar8 + 5) == '\0') {
          return 0;
        }
        *(undefined1 *)(iVar8 + 5) = 0;
        *(undefined1 *)(iVar8 + 2) = 0;
        *(undefined1 *)(iVar8 + 3) = 0;
        func_0x08133f40(param_1,param_1);
        return 0;
      }
      if (param_3 != uRam081428ec) {
        return 0;
      }
      puVar7 = (undefined2 *)*param_1;
      func_0x081e75f8(uRam081428d8,uRam081428f0,3,*puVar7,puVar7[1],(char)*param_4);
      if ((char)*param_4 == '\0') {
        cVar2 = func_0x08145934();
        if ((cVar2 != '\x05') && (cVar2 != '\x13')) {
          return 0;
        }
code_r0x0814285a:
        func_0x0814232c();
        return 0;
      }
      if ((puVar7[1] != 0x10) && (puVar7[1] != 0x80)) {
        return 0;
      }
      uVar6 = 1;
    }
    func_0x081424d0(1,uVar6);
  }
  return 0;
}


/* input 081429d4 function entry 08142904 (created) */

undefined4 aux_08142904(int *param_1,undefined4 param_2,int param_3,ushort *param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 uStack_12;
  undefined1 uStack_11;
  
  switch(param_2) {
  case 0:
    if (param_3 == 0) {
      func_0x081e75f8(uRam081429e4,uRam081429e0,1,param_4);
      *param_1 = (int)param_4;
      if (param_4 != (ushort *)0x0) {
        func_0x08133f84(0,4,1,0xf,0,0,0,0);
      }
    }
    else if (param_3 == 1) {
      func_0x081e75f8(uRam081429e4,uRam081429e8,0);
    }
    break;
  case 1:
    iVar3 = *param_1;
    if (iVar3 == 0) {
      return 0;
    }
    if (param_3 != 0xf) {
      return 0;
    }
    func_0x081e75f8(uRam081429e4,uRam081429ec,1,*(undefined1 *)(iVar3 + 4));
    if (*(char *)(iVar3 + 4) == '\0') goto code_r0x08142990;
    func_0x08144cfc(0x1a);
    break;
  case 2:
    func_0x081435c0(&uStack_12,&uStack_11);
    if (param_4 == (ushort *)0x0) {
      uVar1 = func_0x08144cf0(uStack_12,uStack_11);
    }
    else {
      uVar1 = (uint)*param_4;
    }
    if (1 < (uVar1 - 10 & 0xffff)) {
      return 0;
    }
    uVar2 = uRam081429f4;
    if (uVar1 != 10) {
      uVar2 = uRam081429f8;
    }
    func_0x08106378(uVar2,0);
    break;
  default:
    return 0;
  case 6:
    if (param_3 != iRam081429f0) {
      return 0;
    }
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    if (param_4[1] < 5) {
      return 0;
    }
    *(undefined1 *)(*param_1 + 4) = 0;
code_r0x08142990:
    func_0x08133f40(param_1,param_1);
    return 0;
  }
  return 1;
}


/* input 08142ca4 function entry 08142bd4 (created) */

undefined4 aux_08142bd4(int *param_1,undefined4 param_2,int param_3,ushort *param_4)

{
  undefined2 *puVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  byte bVar5;
  char *pcVar6;
  undefined1 uStack_15;
  ushort uStack_14;
  ushort uStack_12;
  
  switch(param_2) {
  case 0:
    if (param_3 == 0) {
      func_0x081e75f8(uRam08142d74,uRam08142d70);
      *param_1 = (int)param_4;
      uStack_14 = *param_4;
      uStack_12 = param_4[1];
      *(undefined1 *)param_4 = 0;
      *(undefined1 *)(*param_1 + 1) = 0;
      *(undefined2 *)(*param_1 + 2) = 0;
      func_0x08142b30(param_1,&uStack_14);
    }
    else {
      if (param_3 != 1) {
        return 1;
      }
      func_0x081e75f8(uRam08142d74,uRam08142d78,0);
      puVar1 = (undefined2 *)*param_1;
      *puVar1 = 0;
      func_0x08142b14(puVar1,1);
      func_0x08133f84(0,4,1,0x10,0,0,0,0);
    }
    func_0x08133f84(0,4,1,0xf,0,0,0,0);
    return 1;
  case 1:
    if (param_3 == 0x10) {
      pcVar6 = (char *)*param_1;
      func_0x081e75f8(uRam08142d74,uRam08142d7c,0);
      if (*pcVar6 != '\0') {
        func_0x0814503c(5,0,4);
        return 1;
      }
      return 0;
    }
    if (param_3 == 0xf) {
      func_0x08144cfc(0x19);
      return 1;
    }
    if (param_3 != 0x12) {
      return 0;
    }
    iVar3 = *param_1;
    func_0x081e75f8(uRam08142d74,uRam08142d80,1,*(undefined1 *)(iVar3 + 4));
    bVar5 = *(char *)(iVar3 + 4) + 1;
    *(byte *)(iVar3 + 4) = bVar5;
    if (*(ushort *)(iVar3 + 2) == 0) {
      uVar2 = 7;
    }
    else {
      uVar2 = (int)(uint)*(ushort *)(iVar3 + 2) >> 2;
    }
    if (bVar5 < uVar2) {
      func_0x08142abc(*param_1);
      return 1;
    }
    func_0x081e75f8(uRam08142d74,uRam08142d84,0);
    goto code_r0x08142c92;
  case 2:
    func_0x081435c0(&uStack_15,&uStack_14);
    if (param_4 == (ushort *)0x0) {
      uVar2 = func_0x08144cf0(uStack_15,(undefined1)uStack_14);
    }
    else {
      uVar2 = (uint)*param_4;
    }
    if (uVar2 != 0x98) {
      return 0;
    }
    func_0x08142a98();
code_r0x08142c92:
    func_0x08133f40(param_1,param_1);
    return 1;
  default:
    goto LAB_08142cac;
  case 6:
    if (param_3 != iRam08142d88) {
      return 0;
    }
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    uVar4 = uRam08142d8c;
    if (param_4[1] < 0x10) {
      return 0;
    }
    break;
  case 7:
    if (param_3 != iRam08142d90) {
      return 0;
    }
    if ((char)param_4[3] == '\0') {
      return 0;
    }
    if (*(char *)((int)param_4 + 7) != '\0') {
      return 0;
    }
    iVar3 = func_0x080fc25c(0xfffffeff,0);
    uVar4 = uRam08142d94;
    if (iVar3 != 0) {
      return 0;
    }
    break;
  case 0xe:
    if (param_3 == 0) {
      func_0x08142b30(param_1,param_4);
      return 1;
    }
    return 0;
  }
  func_0x081e75f8(uRam08142d74,uVar4,0);
  func_0x08142a98();
  func_0x08133f40(param_1,param_1);
LAB_08142cac:
  return 0;
}


/* input 0814c68c : no PUSH {..,LR} found within 0x400 bytes */
