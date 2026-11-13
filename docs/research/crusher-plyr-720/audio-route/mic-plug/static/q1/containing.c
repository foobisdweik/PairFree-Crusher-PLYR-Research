/* Functions containing given addresses. */

/* input 081cfdbc function entry 081cfca0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_081cfca0(int param_1,undefined4 param_2)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  undefined4 uStack_1c;
  
  iVar9 = param_1;
  uStack_1c = param_2;
  uVar2 = func_0x081ca39c((int)&uStack_1c + 3);
  iVar7 = _DAT_081cfe20;
  iVar8 = param_1 * 0x68 + _DAT_081cfe20;
  *(undefined4 *)(iVar8 + 0x54) = uVar2;
  uVar2 = func_0x081ca28c((int)&uStack_1c + 2);
  *(undefined4 *)(iVar8 + 0x48) = uVar2;
  **(undefined4 **)(iVar8 + 0x54) = param_2;
  *(undefined2 *)(*(int *)(iVar8 + 0x54) + 8) = 0x1c;
  *(undefined2 *)(*(int *)(iVar8 + 0x48) + 0x24) = 7;
  iVar5 = *(int *)(iVar8 + 0x54);
  *(undefined4 *)(iVar5 + 0x10c) = *(undefined4 *)(iVar8 + 0x48);
  if (param_1 == 0) {
    *(undefined4 *)(iVar5 + 4) = _DAT_081cfe24;
    uVar2 = _DAT_081cfe28;
  }
  else {
    *(undefined4 *)(iVar5 + 4) = _DAT_081cfe48;
    uVar2 = _DAT_081cfe4c;
  }
  iVar6 = param_1 * 0x68 + iVar7;
  iVar5 = *(int *)(iVar6 + 0x54);
  *(undefined4 *)(iVar8 + 0x34) = uVar2;
  func_0x082ee988(iVar5 + 10,_DAT_081cfe2c,0x1c,uVar2,iVar9);
  func_0x082ee988(*(undefined4 *)(iVar6 + 0x48),_DAT_081cfe30,7);
  *(byte *)(*(int *)(iVar6 + 0x54) + 0xc) = uStack_1c._3_1_;
  iVar9 = *(int *)(iVar6 + 0x54);
  uVar1 = func_0x081ca938(7);
  *(undefined1 *)(iVar9 + 0x12) = uVar1;
  if (param_1 == 0) {
    func_0x081b6894(4,uStack_1c._2_1_,_DAT_081cfe34);
    iVar9 = *(int *)(iVar6 + 0x48);
    uVar2 = _DAT_081cfe38;
  }
  else {
    func_0x081b6894(4,uStack_1c._2_1_,_DAT_081cfe50);
    iVar9 = *(int *)(iVar6 + 0x48);
    uVar2 = _DAT_081cfe54;
  }
  *(undefined4 *)(iVar9 + 0x20) = uVar2;
  if (*(char *)(_DAT_081cfe3c + 0x13) != '\0') {
    puVar3 = (undefined1 *)func_0x081ca3d0();
    iVar9 = iVar7 + param_1 * 0x68;
    *(undefined1 **)(iVar9 + 0x60) = puVar3;
    *puVar3 = 8;
    *(undefined1 *)(*(int *)(iVar9 + 0x60) + 1) = 0xb;
    *(undefined1 *)(*(int *)(iVar9 + 0x60) + 3) = 2;
    uVar4 = func_0x081cfb74(param_1);
    if (uStack_1c._3_1_ < uVar4) {
      *(byte *)(*(int *)(iVar9 + 0x60) + 2) = uStack_1c._3_1_;
      *(undefined1 *)(*(int *)(iVar9 + 0x60) + 4) = 2;
      *(undefined1 *)(*(int *)(iVar9 + 0x60) + 5) = 2;
      *(undefined1 *)(*(int *)(iVar9 + 0x60) + 6) = 1;
      iVar5 = *(int *)(iVar9 + 0x60);
      iVar9 = *(int *)(iVar9 + 0x54);
    }
    else {
      *(undefined1 *)(*(int *)(iVar9 + 0x60) + 2) = *(undefined1 *)(iVar7 + param_1 * 0x68);
      *(undefined1 *)(*(int *)(iVar9 + 0x60) + 4) = 10;
      *(undefined1 *)(*(int *)(iVar9 + 0x60) + 5) = 0;
      *(undefined1 *)(*(int *)(iVar9 + 0x60) + 6) = 0;
      iVar5 = *(int *)(iVar9 + 0x60);
      iVar9 = *(int *)(iVar9 + 0x58);
    }
    *(undefined1 *)(iVar5 + 7) = *(undefined1 *)(iVar9 + 0x12);
    if (*(char *)(*(int *)(param_1 * 0x68 + iVar7 + 0x60) + 7) == '\0') {
      func_0x082eeb08(_DAT_081cfe44,_DAT_081cfe40);
    }
  }
  iVar7 = param_1 * 0x68 + iVar7;
  *(byte *)(*(int *)(iVar7 + 0x54) + 0x1f) = uStack_1c._3_1_;
  iVar9 = *(int *)(iVar7 + 0x54);
  uVar1 = func_0x081cfb74(param_1);
  *(undefined1 *)(iVar9 + 0x20) = uVar1;
  iVar9 = *(int *)(iVar7 + 0x54);
  uVar1 = func_0x081cfb74(param_1);
  *(undefined1 *)(iVar9 + 0x25) = uVar1;
  *(byte *)(*(int *)(iVar7 + 0x48) + 2) = uStack_1c._2_1_ | 0x80;
  *(undefined1 *)(*(int *)(iVar7 + 0x48) + 6) = 3;
  *(byte *)(*(int *)(iVar7 + 0x48) + 0x18) = uStack_1c._2_1_;
  *(undefined4 *)(*(int *)(iVar7 + 0x48) + 0x14) = 0xffffffff;
  *(undefined4 *)(iVar7 + 0x10) = 0x20a1;
  *(ushort *)(iVar7 + 0x14) = (ushort)uStack_1c._3_1_;
  *(undefined2 *)(iVar7 + 0x16) = 2;
  return;
}


/* input 081d51ec function entry 081d51c0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_081d51c0(void)

{
  byte bStack_20;
  char cStack_1f;
  undefined2 uStack_1e;
  undefined2 uStack_1c;
  undefined1 uStack_1a;
  undefined2 uStack_18;
  char cStack_14;
  char cStack_13;
  undefined2 uStack_12;
  undefined2 uStack_10;
  undefined1 uStack_e;
  undefined2 uStack_c;
  
  func_0x081be240(&bStack_20);
  uStack_12 = uStack_1e;
  uStack_e = uStack_1a;
  cStack_13 = cStack_1f;
  if (bStack_20 < 0x23) {
    cStack_14 = bStack_20 + 0x19;
  }
  else {
    cStack_14 = bStack_20 - 0x23;
    cStack_1f = cStack_1f + '\x01';
  }
  uStack_10 = uStack_1c;
  if (bStack_20 < 0x23) {
    cStack_1f = cStack_13;
  }
  cStack_13 = cStack_1f;
  uStack_c = uStack_18;
  func_0x081be258(&cStack_14);
  func_0x082ee038(_DAT_081d5250,_DAT_081d524c,7,uStack_e,(undefined1)uStack_10,uStack_12._1_1_,
                  (undefined1)uStack_12,cStack_13,cStack_14,uStack_c);
  return;
}


/* input 081d5204 function entry 081d51c0 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_081d51c0(void)

{
  byte bStack_20;
  char cStack_1f;
  undefined2 uStack_1e;
  undefined2 uStack_1c;
  undefined1 uStack_1a;
  undefined2 uStack_18;
  char cStack_14;
  char cStack_13;
  undefined2 uStack_12;
  undefined2 uStack_10;
  undefined1 uStack_e;
  undefined2 uStack_c;
  
  func_0x081be240(&bStack_20);
  uStack_12 = uStack_1e;
  uStack_e = uStack_1a;
  cStack_13 = cStack_1f;
  if (bStack_20 < 0x23) {
    cStack_14 = bStack_20 + 0x19;
  }
  else {
    cStack_14 = bStack_20 - 0x23;
    cStack_1f = cStack_1f + '\x01';
  }
  uStack_10 = uStack_1c;
  if (bStack_20 < 0x23) {
    cStack_1f = cStack_13;
  }
  cStack_13 = cStack_1f;
  uStack_c = uStack_18;
  func_0x081be258(&cStack_14);
  func_0x082ee038(_DAT_081d5250,_DAT_081d524c,7,uStack_e,(undefined1)uStack_10,uStack_12._1_1_,
                  (undefined1)uStack_12,cStack_13,cStack_14,uStack_c);
  return;
}


/* input 081db83a function entry 081db618 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081db618(int *param_1)

{
  int *piVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  byte bVar7;
  undefined2 uVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  uint uStack_24;
  
  uVar10 = _DAT_081dba74;
  if ((char)param_1[4] != '\x02') {
LAB_081db74a:
    uVar11 = 0;
    goto LAB_081db778;
  }
  iVar12 = *param_1;
  iVar13 = iVar12 + 9;
  func_0x082ee998(_DAT_081db888,_DAT_081db884,1999,1,_DAT_081db880,iVar13);
  iVar9 = func_0x082eb51c(iVar13,_DAT_081db88c,0xf);
  if (iVar9 == 0) {
    uVar10 = 1;
    *_DAT_081db890 = 1;
LAB_081db658:
    func_0x08215ff4(uVar10);
  }
  else {
    iVar9 = func_0x082eb51c(iVar13,_DAT_081db894,0xe);
    piVar1 = _DAT_081db8c4;
    uVar10 = _DAT_081db898;
    if (iVar9 == 0) {
      *_DAT_081db890 = 0;
      uVar10 = 0;
      goto LAB_081db658;
    }
    *(undefined1 *)*_DAT_081db8c4 = 1;
    iVar9 = func_0x082eb51c(iVar13,uVar10,0xb);
    if (iVar9 == 0) {
      *_DAT_081db890 = 0;
      func_0x08215ff4();
      if (*(char *)(*piVar1 + 1) == '\0') {
        iVar9 = func_0x0825e500(0,0);
        func_0x082ee038(_DAT_081db888,_DAT_081db89c,1,iVar9);
        if (iVar9 == 0) {
          return 0;
        }
        if (iVar9 != _DAT_081db8a0) goto LAB_081db748;
        *(undefined1 *)(*piVar1 + 1) = 1;
      }
    }
    else {
      iVar9 = func_0x082eb51c(iVar13,_DAT_081db8a4,0xc);
      if (iVar9 != 0) {
        iVar9 = func_0x082eb51c(iVar13,_DAT_081db8ac,9);
        if (iVar9 == 0) {
          iVar9 = func_0x082643e0(10,1);
          if (iVar9 == 0) {
            return 0;
          }
          if (iVar9 == _DAT_081db8a0) {
            return 0;
          }
        }
        else {
          iVar9 = func_0x082eb51c(iVar13,_DAT_081db8b0,3);
          if (iVar9 == 0) {
            uVar11 = func_0x08280bac();
            func_0x082ee038(_DAT_081db888,_DAT_081db8b4,1,uVar11);
            func_0x0824ef1c(2);
            uVar10 = 0;
            goto LAB_081db778;
          }
          iVar9 = func_0x082eb51c(iVar13,_DAT_081db8b8,0xd);
          if (iVar9 == 0) {
            uStack_28 = uStack_28 & 0xffff0000;
            uVar14 = 0;
            uStack_2c = 0;
            do {
              if (uVar14 == 0xc) {
                func_0x08280a58(&uStack_2c);
                goto LAB_081db65e;
              }
              iVar9 = func_0x081dae6c(iVar12 + 0x16 + uVar14,2,
                                      (int)&uStack_2c + ((uVar14 & 0xff) >> 1));
              uVar14 = uVar14 + 2;
            } while (-1 < iVar9);
          }
          else {
            iVar9 = func_0x082eb51c(iVar13,_DAT_081db8bc,10);
            if (iVar9 == 0) {
              bVar2 = func_0x082eb840(iVar12 + 0x13,0,10);
              bVar3 = func_0x082eb840(iVar12 + 0x17,0,10);
              bVar4 = func_0x082eb840(iVar12 + 0x15,0,10);
              uVar5 = func_0x082eb840(iVar12 + 0x19,0,10);
              uVar6 = func_0x082eb840(iVar12 + 0x1b,0,10);
              bVar7 = func_0x082eb840(iVar12 + 0x1d,0,10);
              iVar9 = _DAT_081db8a0;
              if ((byte)(bVar7 | bVar4 | bVar2 | bVar3) < 8) {
                uStack_2c._0_2_ = CONCAT11(uVar5,bVar2);
                uStack_2c = CONCAT13(bVar7,CONCAT12(uVar6,(ushort)uStack_2c));
                uStack_28._0_2_ = CONCAT11(bVar4,bVar3);
                iVar9 = func_0x0825efac(&uStack_2c);
              }
              func_0x082ee038(_DAT_081db888,_DAT_081db8c0,7,bVar2,bVar4,bVar3,uVar5,uVar6,bVar7,
                              iVar9);
joined_r0x081db874:
              if (iVar9 == 0) goto LAB_081db65e;
            }
            else {
              iVar9 = func_0x082eb51c(iVar13,_DAT_081dba5c,0xc);
              if (iVar9 == 0) {
                uStack_2c = 0xff00ff;
                uStack_28 = 0xff00ff;
                uStack_24 = 0;
                uStack_30 = uStack_30 & 0xffff0000;
                iVar9 = func_0x081dae6c(iVar12 + 0x15,4,&uStack_30);
                if (iVar9 != 0) {
                  uStack_2c = CONCAT22(uStack_2c._2_2_,
                                       CONCAT11((undefined1)uStack_30,uStack_30._1_1_));
                }
                iVar9 = func_0x081dae6c(iVar12 + 0x19,4,&uStack_30);
                if (iVar9 != 0) {
                  uStack_2c = CONCAT22(CONCAT11((undefined1)uStack_30,uStack_30._1_1_),
                                       (ushort)uStack_2c);
                }
                iVar9 = func_0x081dae6c(iVar12 + 0x1d,4,&uStack_30);
                if (iVar9 != 0) {
                  uStack_28 = CONCAT22(uStack_28._2_2_,
                                       CONCAT11((undefined1)uStack_30,uStack_30._1_1_));
                }
                iVar9 = func_0x081dae6c(iVar12 + 0x21,4,&uStack_30);
                if (iVar9 != 0) {
                  uStack_28 = CONCAT22(CONCAT11((undefined1)uStack_30,uStack_30._1_1_),
                                       (ushort)uStack_28);
                }
                if (((((ushort)uStack_2c < 0x40) && (uStack_2c._2_2_ < 0x40)) &&
                    ((ushort)uStack_28 < 0x40)) && (uStack_28._2_2_ < 0x40)) {
                  iVar9 = func_0x081c6324(0x2040,&uStack_2c,0xc);
                  func_0x082ee038(_DAT_081dba64,_DAT_081dba60,5,uStack_2c & 0xffff,uStack_2c >> 0x10
                                  ,uStack_28 & 0xffff,uStack_28 >> 0x10,iVar9);
                  goto joined_r0x081db874;
                }
              }
              else {
                uVar14 = func_0x082eb51c(iVar13,_DAT_081dba68,0xd);
                if (uVar14 == 0) {
                  iVar9 = func_0x082ee408(0x408);
                  if (iVar9 == 0) {
                    return 0;
                  }
                  uStack_30 = 0xc;
                  uStack_2c = uVar14;
                  uStack_28 = uVar14;
                  uStack_24 = uVar14;
                  iVar12 = func_0x081c62f8(0x2040,&uStack_2c,&uStack_30);
                  if (iVar12 == 0) {
                    func_0x082eb3c8(iVar9,0x400,_DAT_081dba6c,uStack_2c & 0xffff,uStack_2c >> 0x10,
                                    uStack_28 & 0xffff,uStack_28 >> 0x10);
                    uVar8 = func_0x081a61a8(iVar9);
                    uVar10 = 0x40;
                    *(undefined2 *)(iVar9 + 0x400) = uVar8;
                  }
                  else {
                    uVar10 = 0x80;
                    *(undefined2 *)(iVar9 + 0x400) = 0;
                  }
                  *(undefined4 *)(iVar9 + 0x404) = uVar10;
                  func_0x081d27e8(iVar9);
                  func_0x082ee4a8(iVar9);
                  return 0;
                }
                iVar9 = func_0x082eb51c(iVar13,_DAT_081dba70,0x15);
                if (iVar9 == 0) {
                  func_0x082d1228();
                  goto LAB_081db65e;
                }
              }
            }
          }
        }
LAB_081db748:
        uVar10 = 0;
        goto LAB_081db74a;
      }
      *_DAT_081db890 = 1;
      func_0x08215ff4(1);
      *(undefined1 *)(*piVar1 + 1) = 1;
      if (*(char *)(*piVar1 + 1) != '\0') {
        iVar9 = func_0x0825e7cc();
        func_0x082ee038(_DAT_081db888,_DAT_081db8a8,1,iVar9);
        if (iVar9 == 0) {
          return 0;
        }
        if (iVar9 != _DAT_081db8a0) {
          func_0x081da724(0,0);
          func_0x082528d0(*piVar1,0,7);
          return 0;
        }
        *(undefined1 *)(*piVar1 + 1) = 0;
      }
    }
  }
LAB_081db65e:
  uVar10 = 0;
  uVar11 = 1;
LAB_081db778:
  func_0x081da724(uVar11,uVar10);
  return 0;
}


/* input 081e4ad2 function entry 081e4a60 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081e4a60(undefined4 param_1,undefined1 *param_2)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 uStack_24;
  undefined1 uStack_22;
  undefined2 uStack_21;
  undefined2 uStack_1f;
  undefined2 uStack_1d;
  undefined1 uStack_1b;
  
  pbVar1 = (byte *)func_0x081e79b4();
  iVar2 = func_0x081e7b7c(param_1);
  uVar4 = _DAT_081e4ae8;
  if ((((pbVar1 != (byte *)0x0) && (iVar2 != 0xff)) &&
      (func_0x082ee038(_DAT_081e4af0,_DAT_081e4aec,7,param_1,*pbVar1,*param_2,
                       *(undefined2 *)(param_2 + 2),*(undefined2 *)(param_2 + 4),param_2[8]),
      uVar4 = _DAT_081e4ae8, 3 < *pbVar1)) &&
     ((iVar3 = func_0x081e7be4(iVar2), iVar3 << 0x1e < 0 ||
      (iVar2 = func_0x081e7be4(iVar2), uVar4 = _DAT_081e4ae8, iVar2 << 0x1f < 0)))) {
    uStack_22 = *param_2;
    uStack_21 = *(undefined2 *)(param_2 + 2);
    uStack_24 = (undefined2)param_1;
    uStack_1f = *(undefined2 *)(param_2 + 4);
    uStack_1d = *(undefined2 *)(param_2 + 6);
    uStack_1b = param_2[8];
    uVar4 = func_0x08258868(&uStack_24);
  }
  return uVar4;
}


/* input 081ea2ee function entry 081ea2a4 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081ea2a4(undefined4 param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  
  iVar7 = param_2;
  iVar1 = func_0x081e2c60();
  iVar2 = func_0x081e6cc8();
  iVar5 = param_2;
  func_0x082ee038(_DAT_081ea35c,_DAT_081ea358,2,param_1,param_2,iVar7,param_3);
  if (param_2 == 0) {
    func_0x081e2a24(param_1);
    iVar5 = func_0x081e7b4c();
    uVar6 = 0;
    if (iVar5 == 0) {
      for (; uVar6 != 7; uVar6 = uVar6 + 1) {
        func_0x081e6994(uVar6 & 0xff,1);
      }
      *(undefined1 *)(iVar2 + 5) = 0;
      *(undefined1 *)(iVar2 + 1) = 0;
      *(undefined1 *)(iVar2 + 0x115) = 1;
      if (*(char *)(iVar1 + 6) != '\0') {
        func_0x081e1118();
      }
      if (*(char *)(iVar1 + 7) != '\0') {
        func_0x081e76dc();
        *(undefined1 *)(iVar1 + 7) = 0;
      }
    }
    func_0x082ee038(_DAT_081ea35c,_DAT_081ea36c,0);
  }
  else if (param_2 == 1) {
    puVar3 = (undefined1 *)func_0x081e79b4(param_1);
    if (puVar3 == (undefined1 *)0x0) {
      func_0x082eeb08(_DAT_081ea35c,_DAT_081ea360,0);
      return _DAT_081ea364;
    }
    uVar4 = func_0x081e7b7c(param_1);
    *(undefined1 *)(iVar1 + 0x25) = 1;
    *(undefined1 *)(iVar1 + 0x26) = 0;
    func_0x081e7a38(uVar4,2);
    func_0x082ee038(_DAT_081ea35c,_DAT_081ea368,1,*puVar3,iVar5);
  }
  return 0;
}


/* input 081eb8bc function entry 081eb888 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081eb888(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = param_1;
  iVar1 = func_0x081e2c60();
  if (*(char *)(iVar1 + 0x24) == '\0') {
    iVar2 = func_0x082816a4(param_1,_DAT_081eb8e0);
    if (iVar2 == 0) {
      *(char *)(iVar1 + 0x24) = (char)param_1;
      *(undefined1 *)(iVar1 + 0x25) = 1;
      *(undefined1 *)(iVar1 + 0x26) = 0;
    }
    func_0x082ee038(_DAT_081eb8d8,_DAT_081eb8e4,2,param_1,iVar2,param_2);
  }
  else {
    func_0x082eeb08(_DAT_081eb8d8,_DAT_081eb8d4,1,*(char *)(iVar1 + 0x24),uVar3);
    iVar2 = _DAT_081eb8dc;
  }
  return iVar2;
}


/* input 081ebb70 function entry 081ebaec (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081ebaec(undefined2 *param_1)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  
  uVar1 = aux_081e79a0();
  iVar2 = func_0x081e2c60();
  iVar4 = 0;
  for (uVar5 = 0; uVar5 < uVar1; uVar5 = uVar5 + 1) {
    pcVar3 = (char *)aux_081e7a04(uVar5 & 0xff);
    if (((pcVar3 != (char *)0x0) && (*(short *)(pcVar3 + 2) != -1)) && (*pcVar3 == '\a')) {
      uStack_34 = (uint)CONCAT11(*(undefined1 *)(param_1 + 1),*(undefined1 *)(iVar2 + 0x25));
      uStack_30 = *(undefined4 *)(param_1 + 2);
      uStack_2c = 1;
      iVar4 = func_0x081eb990(*(undefined2 *)(pcVar3 + 2),*param_1,&uStack_34);
      if (iVar4 == 0) {
        if (*(char *)(iVar2 + 0x25) == -1) {
          *(undefined1 *)(iVar2 + 0x25) = 1;
        }
        else {
          *(char *)(iVar2 + 0x25) = *(char *)(iVar2 + 0x25) + '\x01';
        }
      }
    }
  }
  func_0x082ee038(_DAT_081ebb80,_DAT_081ebb7c,2,iVar4);
  return iVar4;
}


/* input 081ebb74 function entry 081ebaec (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081ebaec(undefined2 *param_1)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  
  uVar1 = aux_081e79a0();
  iVar2 = func_0x081e2c60();
  iVar4 = 0;
  for (uVar5 = 0; uVar5 < uVar1; uVar5 = uVar5 + 1) {
    pcVar3 = (char *)aux_081e7a04(uVar5 & 0xff);
    if (((pcVar3 != (char *)0x0) && (*(short *)(pcVar3 + 2) != -1)) && (*pcVar3 == '\a')) {
      uStack_34 = (uint)CONCAT11(*(undefined1 *)(param_1 + 1),*(undefined1 *)(iVar2 + 0x25));
      uStack_30 = *(undefined4 *)(param_1 + 2);
      uStack_2c = 1;
      iVar4 = func_0x081eb990(*(undefined2 *)(pcVar3 + 2),*param_1,&uStack_34);
      if (iVar4 == 0) {
        if (*(char *)(iVar2 + 0x25) == -1) {
          *(undefined1 *)(iVar2 + 0x25) = 1;
        }
        else {
          *(char *)(iVar2 + 0x25) = *(char *)(iVar2 + 0x25) + '\x01';
        }
      }
    }
  }
  func_0x082ee038(_DAT_081ebb80,_DAT_081ebb7c,2,iVar4);
  return iVar4;
}


/* input 081f1058 function entry 081f0fc4 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081f0fc4(char *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined2 uStack_24;
  undefined1 uStack_22;
  undefined4 uStack_20;
  undefined1 uStack_1c;
  
  iVar3 = *_DAT_081f10a8;
  if ((((iVar3 == 0) || (param_1 == (char *)0x0)) || (iVar1 = func_0x081f08a8(), iVar1 != 3)) ||
     ((1 < *(byte *)(iVar3 + 0xc) - 3 || (1 < *(byte *)(iVar3 + 0xd) - 2)))) {
    return 0xb;
  }
  if (param_1[1] == '\x01') {
    if (*param_1 == '\0') {
      func_0x081f436a(1,2,0);
      func_0x081f0ce6();
    }
    else {
      func_0x081f436a(0,(uint)*(byte *)(iVar3 + 0xd),*(undefined1 *)(iVar3 + 0xe));
      func_0x081f0d30();
    }
    return 0;
  }
  if (param_1[1] == '\x03') {
    uStack_20 = 0;
    uStack_1c = 0;
    iVar1 = func_0x081f0a30((int)&uStack_20 + 2);
    uStack_20 = CONCAT13(*(undefined1 *)(iVar3 + 0xd),(undefined3)uStack_20);
    uStack_1c = *(undefined1 *)(iVar3 + 0xe);
    if (*(char *)(iVar3 + 10) != '\0') {
      uStack_24 = 0;
      uStack_22 = 0;
      uVar2 = func_0x081ed090();
      uStack_24 = CONCAT11(*(undefined1 *)(iVar3 + 0xd),*param_1);
      uStack_22 = *(undefined1 *)(iVar3 + 0xe);
      iVar1 = func_0x081f70d4(&uStack_24,3,1,3,2,1,uStack_20 >> 0x10 & 0xff,uVar2,2,2,1);
    }
    if ((*(char *)(iVar3 + 10) != '\0') && (iVar1 == 0)) {
      *(undefined1 *)(iVar3 + 0xc) = 2;
      return 0;
    }
    uStack_20 = (uint)CONCAT21((short)(uStack_20 >> 0x10),*param_1) << 8;
    *(undefined1 *)(iVar3 + 0xc) = 2;
    uVar2 = func_0x081f0e24(&uStack_20);
    return uVar2;
  }
  return 2;
}


/* input 081f1176 function entry 081f1100 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081f1100(char *param_1)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 extraout_r1;
  undefined1 uVar5;
  int iVar6;
  undefined1 uStack_25;
  ushort uStack_24;
  char cStack_22;
  undefined4 uStack_20;
  undefined1 uStack_1c;
  
  iVar6 = *_DAT_081f1220;
  iVar3 = func_0x081f08a8();
  if ((((iVar6 == 0) || (param_1 == (char *)0x0)) || (iVar3 != 3)) ||
     (*(char *)(iVar6 + 0xc) != '\x01')) {
    return 0xb;
  }
  bVar1 = *(byte *)(iVar6 + 0xd);
  uStack_1c = *(undefined1 *)(iVar6 + 0xe);
  cVar2 = *param_1;
  uStack_20 = (uint)CONCAT11(bVar1,param_1[1]) << 0x10;
  if (cVar2 == '\0') {
    if (bVar1 != 1) {
      if (1 < bVar1 - 2) {
        return 2;
      }
      uStack_24 = 0x300;
      iVar3 = 0;
      if (*(char *)(iVar6 + 0xb) != '\0') {
        iVar3 = func_0x081f06c4(param_1[3]);
      }
      if ((*(char *)(iVar6 + 0xb) != '\0') && (iVar3 == 0)) {
        iVar3 = func_0x081f083c();
        uStack_25 = (undefined1)iVar3;
        if ((iVar3 == 0) && (iVar3 = func_0x081f480c(&uStack_25,3000,_DAT_081f1224,0), iVar3 == 0))
        {
          func_0x081f085c(uStack_25,0);
          uVar5 = 3;
          uVar4 = extraout_r1;
          goto LAB_081f11ae;
        }
      }
      uStack_24 = uStack_24 & 0xff00;
      *(undefined1 *)(iVar6 + 0xc) = 4;
      uVar4 = aux_081f0fc4(&uStack_24);
      return uVar4;
    }
    iVar3 = 0;
    if (*(char *)(iVar6 + 10) != '\0') {
      uStack_24 = 0;
      cStack_22 = cVar2;
      uVar4 = func_0x081ed090();
      uStack_24 = (ushort)*(byte *)(iVar6 + 0xd) << 8;
      cStack_22 = *(undefined1 *)(iVar6 + 0xe);
      iVar3 = func_0x081f70d4(&uStack_24,3,1,3,2,1,param_1[1],uVar4,2,2,1);
    }
    if ((*(char *)(iVar6 + 10) != '\0') && (iVar3 == 0)) {
      uVar5 = 2;
      uVar4 = 0;
LAB_081f11ae:
      *(undefined1 *)(iVar6 + 0xc) = uVar5;
      return uVar4;
    }
    uStack_20 = uStack_20 & 0xffff0000;
  }
  else {
    uStack_20 = CONCAT22(CONCAT11(bVar1,param_1[1]),CONCAT11(1,cVar2));
  }
  *(undefined1 *)(iVar6 + 0xc) = 2;
  uVar4 = func_0x081f0e24(&uStack_20);
  return uVar4;
}


/* input 081f11c2 function entry 081f1100 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081f1100(char *param_1)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 extraout_r1;
  undefined1 uVar5;
  int iVar6;
  undefined1 uStack_25;
  ushort uStack_24;
  char cStack_22;
  undefined4 uStack_20;
  undefined1 uStack_1c;
  
  iVar6 = *_DAT_081f1220;
  iVar3 = func_0x081f08a8();
  if ((((iVar6 == 0) || (param_1 == (char *)0x0)) || (iVar3 != 3)) ||
     (*(char *)(iVar6 + 0xc) != '\x01')) {
    return 0xb;
  }
  bVar1 = *(byte *)(iVar6 + 0xd);
  uStack_1c = *(undefined1 *)(iVar6 + 0xe);
  cVar2 = *param_1;
  uStack_20 = (uint)CONCAT11(bVar1,param_1[1]) << 0x10;
  if (cVar2 == '\0') {
    if (bVar1 != 1) {
      if (1 < bVar1 - 2) {
        return 2;
      }
      uStack_24 = 0x300;
      iVar3 = 0;
      if (*(char *)(iVar6 + 0xb) != '\0') {
        iVar3 = func_0x081f06c4(param_1[3]);
      }
      if ((*(char *)(iVar6 + 0xb) != '\0') && (iVar3 == 0)) {
        iVar3 = func_0x081f083c();
        uStack_25 = (undefined1)iVar3;
        if ((iVar3 == 0) && (iVar3 = func_0x081f480c(&uStack_25,3000,_DAT_081f1224,0), iVar3 == 0))
        {
          func_0x081f085c(uStack_25,0);
          uVar5 = 3;
          uVar4 = extraout_r1;
          goto LAB_081f11ae;
        }
      }
      uStack_24 = uStack_24 & 0xff00;
      *(undefined1 *)(iVar6 + 0xc) = 4;
      uVar4 = aux_081f0fc4(&uStack_24);
      return uVar4;
    }
    iVar3 = 0;
    if (*(char *)(iVar6 + 10) != '\0') {
      uStack_24 = 0;
      cStack_22 = cVar2;
      uVar4 = func_0x081ed090();
      uStack_24 = (ushort)*(byte *)(iVar6 + 0xd) << 8;
      cStack_22 = *(undefined1 *)(iVar6 + 0xe);
      iVar3 = func_0x081f70d4(&uStack_24,3,1,3,2,1,param_1[1],uVar4,2,2,1);
    }
    if ((*(char *)(iVar6 + 10) != '\0') && (iVar3 == 0)) {
      uVar5 = 2;
      uVar4 = 0;
LAB_081f11ae:
      *(undefined1 *)(iVar6 + 0xc) = uVar5;
      return uVar4;
    }
    uStack_20 = uStack_20 & 0xffff0000;
  }
  else {
    uStack_20 = CONCAT22(CONCAT11(bVar1,param_1[1]),CONCAT11(1,cVar2));
  }
  *(undefined1 *)(iVar6 + 0xc) = 2;
  uVar4 = func_0x081f0e24(&uStack_20);
  return uVar4;
}


/* input 081f12c2 function entry 081f1228 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081f1228(undefined1 *param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  undefined2 uStack_18;
  undefined1 uStack_16;
  int iStack_14;
  
  iVar3 = *_DAT_081f12dc;
  uStack_18 = 0;
  uStack_16 = 0;
  if ((iVar3 == 0) || (param_1 == (undefined1 *)0x0)) {
    return 0xb;
  }
  uVar1 = func_0x081f08a8();
  uStack_18 = CONCAT11(param_1[5],(undefined1)uStack_18);
  uStack_16 = param_1[6];
  iVar2 = func_0x081f09fa(uVar1,uVar1);
  if (iVar2 != 0) {
    uVar4 = func_0x081f0cb4(0);
    if ((int)uVar4 == 0) {
      uVar1 = 9;
      goto LAB_081f125e;
    }
    if ((int)((ulonglong)uVar4 >> 0x20) != 3) {
      *(undefined1 *)(iVar3 + 0xd) = param_1[5];
      iStack_14 = 0;
      *(undefined1 *)(iVar3 + 0xe) = param_1[6];
      func_0x081f0938(3);
      func_0x081f433c(*(undefined1 *)(iVar3 + 0xd),*(undefined1 *)(iVar3 + 0xe));
      iStack_14 = (uint)CONCAT21(*(undefined2 *)(param_1 + 5),*param_1) << 8;
      *(undefined1 *)(iVar3 + 0xc) = 1;
      uVar1 = aux_081f1100(&iStack_14);
      goto LAB_081f125e;
    }
  }
  uVar1 = 0;
LAB_081f125e:
  uStack_18 = CONCAT11(uStack_18._1_1_,(char)uVar1);
  func_0x081f70d4(&uStack_18,3,1,4,1,1,*param_1,*(undefined2 *)(param_1 + 2),0,param_1[4],1);
  return uVar1;
}


/* input 081f1348 function entry 081f12e0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 aux_081f12e0(char *param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  int iVar4;
  undefined8 uVar5;
  undefined4 uStack_1c;
  
  uVar3 = 0;
  iVar4 = *_DAT_081f1378;
  uStack_1c = 0;
  if ((iVar4 == 0) || (param_1 == (char *)0x0)) {
    return 0xb;
  }
  iVar1 = func_0x081f09fa();
  if (iVar1 != 0) {
    uVar2 = func_0x081f08a8();
    uVar5 = func_0x081f0cb4(0,uVar2);
    if ((int)uVar5 == 0) {
      uVar3 = 9;
      goto LAB_081f12fe;
    }
    uStack_1c._0_2_ = CONCAT11(*param_1,(undefined1)uStack_1c);
    uStack_1c = CONCAT13(param_1[6],CONCAT12(param_1[5],(undefined2)uStack_1c));
    if ((int)((ulonglong)uVar5 >> 0x20) == 3) {
      if (*param_1 != '\0') {
        func_0x081f436a(0,*(undefined1 *)(iVar4 + 0xd),*(undefined1 *)(iVar4 + 0xe));
        func_0x081f0d30();
        goto LAB_081f12fe;
      }
      func_0x081f436a(1,*(undefined1 *)(iVar4 + 0xd),*(undefined1 *)(iVar4 + 0xe));
      func_0x081f0de4();
    }
  }
  uVar3 = 0;
LAB_081f12fe:
  uStack_1c = CONCAT31(uStack_1c._1_3_,uVar3);
  if (*(short *)(param_1 + 2) != 0) {
    func_0x081f70d4(&uStack_1c,4,2,4,2,1,param_1[1],*(short *)(param_1 + 2),0,param_1[4],1);
  }
  return uVar3;
}


/* input 081f13a8 function entry 081f137c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081f137c(undefined1 *param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  bool bVar5;
  undefined8 uVar6;
  char cStack_25;
  undefined2 uStack_24;
  undefined1 uStack_22;
  undefined4 uStack_20;
  undefined1 uStack_1c;
  undefined1 uStack_1b;
  undefined1 uStack_1a;
  undefined1 uStack_19;
  
  uVar3 = 0;
  iVar4 = *_DAT_081f1478;
  uStack_24 = 0;
  uStack_22 = 0;
  cStack_25 = func_0x081f083c();
  if ((iVar4 == 0) || (param_1 == (undefined1 *)0x0)) {
    return 0xb;
  }
  uVar1 = func_0x081f08a8();
  uStack_24 = CONCAT11(param_1[5],(undefined1)uStack_24);
  uStack_22 = param_1[6];
  iVar2 = func_0x081f09fa(uVar1,uVar1);
  if (iVar2 == 0) {
LAB_081f13b8:
    bVar5 = false;
  }
  else {
    uVar6 = func_0x081f0cb4(0);
    if ((int)uVar6 == 0) {
      uVar3 = 9;
      bVar5 = false;
      goto LAB_081f13bc;
    }
    if ((int)((ulonglong)uVar6 >> 0x20) == 3) {
      if (cStack_25 != '\0') {
        iVar4 = func_0x081f487c();
        bVar5 = iVar4 != 0;
        goto LAB_081f13bc;
      }
      goto LAB_081f13b8;
    }
    *(undefined1 *)(iVar4 + 0xd) = param_1[5];
    *(undefined1 *)(iVar4 + 0xe) = param_1[6];
    func_0x081f0938(3);
    func_0x081f433c(*(undefined1 *)(iVar4 + 0xd),*(undefined1 *)(iVar4 + 0xe));
    if ((cStack_25 == '\0') && (iVar2 = func_0x081f480c(&cStack_25,9000,_DAT_081f147c), iVar2 == 0))
    {
      func_0x081f085c(cStack_25);
      *(undefined1 *)(iVar4 + 0xc) = 5;
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
  }
  uVar3 = 0;
LAB_081f13bc:
  uStack_24 = CONCAT11(uStack_24._1_1_,(char)uVar3);
  func_0x081f70d4(&uStack_24,3,2,4,1,1,*param_1,*(undefined2 *)(param_1 + 2),0,param_1[4],1);
  if (bVar5) {
    uStack_1b = param_1[5];
    uStack_1a = param_1[6];
    uStack_19 = 0;
    uStack_20 = 0;
    uStack_1c = 0;
    uVar3 = aux_081f12e0(&uStack_20);
  }
  return uVar3;
}


/* input 081f1b30 function entry 081f19dc (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081f19dc(undefined4 param_1,undefined4 param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int *piVar4;
  undefined1 uVar5;
  int iVar6;
  undefined4 uVar7;
  int extraout_r2;
  int iVar8;
  undefined4 extraout_r2_00;
  undefined4 extraout_r2_01;
  int extraout_r2_02;
  undefined1 uVar9;
  byte *pbVar10;
  undefined8 uVar11;
  undefined1 uStack_2d;
  undefined2 uStack_2c;
  uint uStack_28;
  undefined1 uStack_24;
  undefined1 uStack_23;
  undefined1 uStack_22;
  undefined1 uStack_21;
  
  iVar6 = func_0x081f17bc(param_1,param_2,param_1);
  piVar4 = _DAT_081f1ca0;
  uStack_2d = 0;
  if ((((extraout_r2 == 0) || (pbVar10 = *(byte **)(extraout_r2 + 4), pbVar10 == (byte *)0x0)) ||
      (iVar8 = *_DAT_081f1ca0, iVar8 == 0)) || (1 < (iVar6 - 1U & 0xff))) {
    return 3;
  }
  func_0x082ee038(_DAT_081f1ca8,_DAT_081f1ca4,3,*(undefined1 *)(iVar8 + 0xc),
                  *(undefined1 *)(iVar8 + 0xd),*(undefined1 *)(iVar8 + 0xe));
  iVar8 = func_0x081f0a30(&uStack_2d);
  if (iVar8 != 0) {
    return iVar8;
  }
  uVar7 = func_0x081f08a8();
  uVar9 = uStack_2d;
  bVar1 = pbVar10[1];
  bVar2 = pbVar10[2];
  iVar8 = *piVar4;
  if (iVar6 == 2) {
    if (iVar8 == 0) {
      return 0xb;
    }
    iVar6 = func_0x081f09fa(uVar7,uVar7);
    if (iVar6 == 0) {
      return 0;
    }
    uVar11 = func_0x081f0cb4(extraout_r2_00);
    iVar6 = (int)((ulonglong)uVar11 >> 0x20);
    if ((int)uVar11 == 0) {
      return 9;
    }
    if ((byte)(bVar2 + 0xd) < 2) {
      func_0x081f1480(iVar8,iVar6,bVar1,bVar2);
      return 0;
    }
    if ((bVar2 & 0xfd) == 0xf0) {
      *(undefined1 *)(iVar8 + 0xb) = 0;
    }
    if ((byte)(bVar2 + 0xf) < 2) {
      *(undefined1 *)(iVar8 + 10) = 0;
    }
    if (iVar6 == 1) {
LAB_081f1a9e:
      *(undefined1 *)(iVar8 + 0xf) = 1;
      return 0;
    }
    if (iVar6 == 3) {
      if (1 < (byte)(bVar2 + 0xf)) {
        return 0;
      }
      if (*(char *)(iVar8 + 0xc) != '\x05') {
        return 0;
      }
LAB_081f1ab0:
      uStack_21 = 0;
      uStack_23 = *(undefined1 *)(iVar8 + 0xd);
      uStack_22 = *(undefined1 *)(iVar8 + 0xe);
      uStack_28 = 0;
      uStack_24 = 0;
      iVar6 = aux_081f12e0(&uStack_28);
      return iVar6;
    }
    *(byte *)(iVar8 + 0xd) = bVar1;
    *(byte *)(iVar8 + 0xe) = bVar2;
    func_0x081f0938(3);
    func_0x081f433c(*(undefined1 *)(iVar8 + 0xd),*(undefined1 *)(iVar8 + 0xe));
    iVar6 = 0;
    if (*(char *)(iVar8 + 10) != '\0') {
      uStack_28 = CONCAT22(uStack_28._2_2_,*(undefined2 *)(iVar8 + 0xd));
      uVar7 = func_0x081ed090();
      iVar6 = func_0x081f70d4(&uStack_28,2,2,3,1,1,uVar9,uVar7,2,2,1);
    }
    if ((*(char *)(iVar8 + 10) == '\0') || (iVar6 != 0)) goto LAB_081f1ab0;
  }
  else {
    bVar3 = *pbVar10;
    if (iVar8 == 0) {
      return 0xb;
    }
    uStack_2c._1_1_ = bVar3;
    iVar6 = func_0x081f09fa(uVar7,uVar7);
    if (iVar6 == 0) {
      return 0;
    }
    uVar11 = func_0x081f0cb4(extraout_r2_01);
    iVar6 = (int)((ulonglong)uVar11 >> 0x20);
    if ((int)uVar11 == 0) {
      return 9;
    }
    if ((byte)(bVar2 + 0xd) < 2) {
      if (iVar6 != 3) {
        *(byte *)(iVar8 + 0xd) = bVar1;
        *(byte *)(iVar8 + 0xe) = bVar2;
        func_0x081f0938(3);
        func_0x081f433c(*(undefined1 *)(iVar8 + 0xd),*(undefined1 *)(iVar8 + 0xe));
      }
      func_0x081f436a(1,*(undefined1 *)(iVar8 + 0xd),*(undefined1 *)(iVar8 + 0xe));
      func_0x081f0ce6();
      return 0;
    }
    if ((bVar2 & 0xfd) == 0xf0) {
      *(undefined1 *)(iVar8 + 0xb) = 0;
    }
    if ((bVar2 == 3) || (bVar2 == 0xf2)) {
      *(undefined1 *)(iVar8 + 10) = 0;
    }
    if (iVar6 == 1) goto LAB_081f1a9e;
    if (iVar6 == 3) {
      if ((bVar2 & 0xfd) != 0xf0) {
        return 0;
      }
      if (1 < *(byte *)(iVar8 + 0xc) - 3) {
        return 0;
      }
LAB_081f1bae:
      uStack_2c = (ushort)uStack_2c._1_1_ << 8;
      iVar6 = aux_081f0fc4(&uStack_2c);
      return iVar6;
    }
    if (bVar3 == 1) {
      uVar5 = func_0x081f083c();
      uStack_28 = CONCAT31(uStack_28._1_3_,uVar5);
      *(byte *)(iVar8 + 0xd) = bVar1;
      *(byte *)(iVar8 + 0xe) = bVar2;
      func_0x081f0938(3);
      func_0x081f433c(*(undefined1 *)(iVar8 + 0xd),*(undefined1 *)(iVar8 + 0xe));
      iVar6 = 0;
      if (*(char *)(iVar8 + 0xb) != '\0') {
        iVar6 = func_0x081f06c4(*(undefined1 *)(iVar8 + 0xe),uVar9);
      }
      if (((*(char *)(iVar8 + 0xb) != '\0') && (iVar6 == 0)) && ((char)uStack_28 == '\0')) {
        uVar11 = func_0x081f480c(&uStack_28,3000,_DAT_081f1cac,0);
        if ((int)uVar11 == 0) {
          func_0x081f085c(uStack_28 & 0xff,(int)((ulonglong)uVar11 >> 0x20),0);
          uVar9 = 3;
          iVar6 = extraout_r2_02;
          goto LAB_081f1c18;
        }
      }
      *(undefined1 *)(iVar8 + 0xc) = 4;
      goto LAB_081f1bae;
    }
    if (bVar3 != 3) {
      return 2;
    }
    *(byte *)(iVar8 + 0xd) = bVar1;
    *(byte *)(iVar8 + 0xe) = bVar2;
    func_0x081f0938(3);
    func_0x081f433c(*(undefined1 *)(iVar8 + 0xd),*(undefined1 *)(iVar8 + 0xe));
    iVar6 = 0;
    if (*(char *)(iVar8 + 10) != '\0') {
      uStack_28 = CONCAT22(uStack_28._2_2_,*(undefined2 *)(iVar8 + 0xd));
      uVar7 = func_0x081ed090();
      iVar6 = func_0x081f70d4(&uStack_28,2,1,3,1,1,uVar9,uVar7,2,2,1);
    }
    if ((*(char *)(iVar8 + 10) == '\0') || (iVar6 != 0)) {
      uStack_28 = (uint)CONCAT12(*(undefined1 *)(iVar8 + 0xe),
                                 CONCAT11(*(undefined1 *)(iVar8 + 0xd),uVar9)) << 8;
      *(undefined1 *)(iVar8 + 0xc) = 1;
      iVar6 = aux_081f1100(&uStack_28);
      return iVar6;
    }
  }
  iVar6 = 0;
  uVar9 = 1;
LAB_081f1c18:
  *(undefined1 *)(iVar8 + 0xc) = uVar9;
  return iVar6;
}


/* input 081f36dc function entry 081f35d0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * aux_081f35d0(byte *param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  undefined4 uVar6;
  undefined1 uVar7;
  uint uVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  byte *pbVar11;
  undefined1 auStack_6c [4];
  uint uStack_68;
  uint uStack_64;
  undefined4 uStack_60;
  undefined1 uStack_5c;
  undefined1 uStack_5b;
  undefined1 uStack_5a;
  byte bStack_58;
  undefined1 uStack_57;
  undefined1 uStack_56;
  undefined1 uStack_55;
  undefined1 uStack_54;
  byte bStack_53;
  undefined1 uStack_52;
  undefined2 uStack_51;
  undefined2 uStack_4f;
  ushort uStack_4d;
  undefined2 uStack_4b;
  undefined2 uStack_49;
  undefined2 uStack_47;
  undefined2 uStack_45;
  undefined1 uStack_43;
  undefined1 uStack_42;
  undefined1 uStack_41;
  undefined1 uStack_40;
  
  uVar8 = (uint)*(ushort *)(param_1 + 4);
  iVar1 = param_3;
  func_0x082ee038(_DAT_081f38d0,_DAT_081f38cc,3,param_1[1],uVar8,param_3);
  if ((param_1[1] != 0x5a) && (param_1[1] != 0x5c)) goto LAB_081f3c2a;
  switch(*(undefined2 *)(param_1 + 4)) {
  case 0xcc0:
    uStack_68 = 10;
    iVar1 = func_0x081ed1b4(0x172);
    if (iVar1 != 0) {
      func_0x082528d0(iVar1,0,0x172);
      func_0x08216ab8(iVar1,&uStack_68);
      puVar9 = (undefined1 *)
               aux_081f3f5e(*param_1 >> 4,0x5b,0xcc0,uStack_68 * 0x17 + 2 & 0xffff,param_3);
      if (puVar9 == (undefined1 *)0x0) {
        func_0x082ee038(uRam081f3bd0,uRam081f3bdc,0);
      }
      else {
        uVar8 = 0;
        *puVar9 = 0;
        puVar9[1] = (char)uStack_68;
        if (uStack_68 != 0) {
          puVar10 = puVar9 + 9;
          for (; uVar8 < uStack_68; uVar8 = uVar8 + 1) {
            puVar10[-7] = 0;
            func_0x08216b3c(uVar8 * 0x25 + iVar1,&bStack_58);
            func_0x082ee988(puVar10,&uStack_52,0x10);
            puVar10 = puVar10 + 0x17;
          }
        }
      }
      func_0x081ed1d0(iVar1);
      return puVar9;
    }
  default:
LAB_081f3c2a:
    puVar9 = (undefined1 *)0x0;
    break;
  case 0xcc1:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcc1,1,param_3);
    uVar6 = uRam081f3be8;
    if (puVar9 == (undefined1 *)0x0) goto code_r0x081f3892;
code_r0x081f38c8:
    uVar7 = 1;
    goto code_r0x081f3710;
  case 0xcc2:
    pbVar11 = param_1 + 6;
    func_0x082ee988(uRam081f3bec,pbVar11,6);
    iVar2 = param_3;
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcc2,1,param_3);
    if (puVar9 != (undefined1 *)0x0) {
      *puVar9 = 0;
      iVar4 = func_0x082173e8(2);
      if (iVar4 == 2) {
        func_0x08217380(0,uRam081f3bf8,param_3 << 8 | (uint)(*param_1 >> 4));
        *puVar9 = 0;
      }
      else {
        func_0x0825e484(pbVar11);
        func_0x08215f74(pbVar11);
        iVar2 = param_3;
        puVar10 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5d,0xcc2,1,param_3);
        uVar6 = uRam081f3bf0;
        if (puVar10 == (undefined1 *)0x0) goto code_r0x081f3892;
        *puVar10 = 0;
        aux_081ecd48(puVar10,param_3,puVar10);
      }
    }
    func_0x082ee038(uRam081f3bd0,uRam081f3bf4,1,puVar9,iVar2,iVar1);
    break;
  case 0xcc3:
    iVar1 = func_0x081fdd64(*(undefined4 *)(param_1 + 6),0);
    puVar10 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcc3,iVar1 * 6 + 2U & 0xffff,param_3);
    puVar9 = (undefined1 *)0x0;
    uVar6 = uRam081f3bfc;
    if (puVar10 != (undefined1 *)0x0) {
      puVar10[1] = (char)iVar1;
      *puVar10 = 0;
      if (iVar1 == 0) {
        return puVar10;
      }
      func_0x081fdd64(*(undefined4 *)(param_1 + 6),puVar10 + 2,iVar1);
      return puVar10;
    }
    goto code_r0x081f3892;
  case 0xcc4:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcc4,2,param_3);
    uVar6 = uRam081f3c30;
    if (puVar9 != (undefined1 *)0x0) goto code_r0x081f38c8;
    goto code_r0x081f3892;
  case 0xcc5:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcc5,0x14,param_3);
    func_0x08210440();
    break;
  case 0xcc6:
    iVar2 = func_0x082ee408(0x460);
    uStack_68 = 8;
    if (iVar2 == 0) {
      uStack_68 = 0;
    }
    else {
      func_0x082019a8(8,iVar2,&uStack_68);
    }
    func_0x082ee038(uRam081f3bd0,uRam081f3be0,1,uStack_68,uVar8,iVar1);
    puVar9 = (undefined1 *)
             aux_081f3f5e(*param_1 >> 4,0x5b,0xcc6,uStack_68 * 0x17 + 2 & 0xffff,param_3);
    if (puVar9 == (undefined1 *)0x0) {
      func_0x082ee038(uRam081f3bd0,uRam081f3be4,0);
    }
    else {
      uVar8 = 0;
      *puVar9 = 0;
      puVar9[1] = (char)uStack_68;
      if (uStack_68 != 0) {
        bStack_58 = 0;
        uStack_57 = 0;
        uStack_56 = 0;
        uStack_55 = 0;
        uStack_54 = 0;
        bStack_53 = 0;
        puVar10 = puVar9 + 3;
        iVar1 = iVar2 + 0x6c;
        for (; uVar8 < uStack_68; uVar8 = uVar8 + 1) {
          puVar10[-1] = 0;
          func_0x082ee988(puVar10 + 6,iVar1 + -0x65,0x10);
          iVar3 = func_0x082ea724(iVar1,&bStack_58,6);
          iVar4 = iVar1;
          if (iVar3 == 0) {
            iVar4 = iVar1 + -0x6b;
          }
          func_0x082ee988(puVar10,iVar4,6);
          puVar10 = puVar10 + 0x17;
          iVar1 = iVar1 + 0x8c;
        }
      }
    }
    func_0x082ee4a8(iVar2);
    break;
  case 0xcce:
    puVar9 = (undefined1 *)func_0x081f35aa(param_1,param_3);
    break;
  case 0xccf:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xccf,0xd,param_3);
    func_0x0821037c();
    break;
  case 0xcd1:
    puVar9 = (undefined1 *)func_0x081f33ca(param_1,param_3);
    break;
  case 0xcd2:
    puVar9 = (undefined1 *)func_0x081f3348(param_1,param_3);
    break;
  case 0xcd3:
    puVar9 = (undefined1 *)func_0x081f3486(param_1,param_3);
    break;
  case 0xcd4:
    puVar9 = (undefined1 *)func_0x081f34a6(param_1,param_3);
    break;
  case 0xcd5:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcd5,8,param_3);
    uVar6 = uRam081f3bd8;
    if (puVar9 != (undefined1 *)0x0) {
      iVar1 = func_0x08215ff0();
      puVar9[1] = param_1[6];
      if (iVar1 == 0) goto code_r0x081f38c8;
      func_0x082ee988(puVar9 + 2,iVar1,6);
      goto code_r0x081f370e;
    }
    goto code_r0x081f3892;
  case 0xcd6:
    puVar9 = (undefined1 *)func_0x081f34de(param_1,param_3);
    break;
  case 0xcd7:
    puVar9 = (undefined1 *)func_0x081f3552(param_1,param_3);
    break;
  case 0xcd8:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcd8,1,param_3);
    if (puVar9 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    uStack_60 = 0;
    uStack_5c = 0;
    uStack_68 = *(uint *)(param_1 + 7);
    uStack_64 = (uint)*(ushort *)(param_1 + 0xb);
    uStack_5a = 1;
    uStack_5b = 7;
    func_0x082528d0(&bStack_58,0,0x20);
    bStack_58 = param_1[0xd];
    if (0x1e < bStack_58) {
      bStack_58 = 0x1f;
    }
    func_0x082ee988(&uStack_57,param_1 + 0xe);
    auStack_6c[0] = param_1[6] != 0;
    if ((bool)auStack_6c[0]) {
      pbVar11 = &bStack_58;
      puVar5 = &uStack_68;
    }
    else {
      puVar5 = (uint *)0x0;
      pbVar11 = (byte *)0x0;
    }
    func_0x08261e8c(auStack_6c,puVar5,pbVar11,0);
    goto code_r0x081f370e;
  case 0xcd9:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcd9,1,param_3);
    if (puVar9 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    func_0x081fd480(param_1[6]);
    goto code_r0x081f370e;
  case 0xcda:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcda,1,param_3);
    if (puVar9 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    uStack_56 = *(undefined1 *)(puRam081f38d4 + 1);
    bStack_58 = (byte)*puRam081f38d4;
    uStack_57 = (undefined1)((ushort)*puRam081f38d4 >> 8);
    func_0x08259b94(&bStack_58);
    goto code_r0x081f370e;
  case 0xcdb:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcdb,1,param_3);
    if (puVar9 != (undefined1 *)0x0) {
      bStack_53 = (byte)*(undefined2 *)(param_1 + 6);
      uStack_52 = (undefined1)((ushort)*(undefined2 *)(param_1 + 6) >> 8);
      uStack_51 = *(undefined2 *)(param_1 + 8);
      uStack_4f = *(undefined2 *)(param_1 + 10);
      uStack_4d = *(ushort *)(param_1 + 0xc);
      uStack_54 = 0;
      bStack_58 = (byte)uRam081f38d8;
      uStack_57 = (undefined1)((uint)uRam081f38d8 >> 8);
      uStack_56 = (undefined1)((uint)uRam081f38d8 >> 0x10);
      uStack_55 = (undefined1)((uint)uRam081f38d8 >> 0x18);
      func_0x08259b94(&bStack_58);
      uStack_55 = 0x33;
      uStack_54 = 0;
      func_0x08259b94(&bStack_58);
      uStack_55 = 0x34;
      uStack_54 = 0;
      func_0x08259b94(&bStack_58);
      *puVar9 = 0;
    }
    break;
  case 0xcdc:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcdc,1,param_3);
    if (puVar9 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    func_0x08260fa0(param_1 + 6);
    goto code_r0x081f370e;
  case 0xcdd:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcdd,1,param_3);
    if (puVar9 != (undefined1 *)0x0) {
      bStack_58 = 0x10;
      uStack_57 = 0;
      uStack_56 = 0x10;
      uStack_55 = 0;
      uStack_41 = 0x90;
      uStack_40 = 1;
      bStack_53 = param_1[0xc];
      uStack_54 = 0;
      uStack_4d = (ushort)(byte)uStack_4d;
      uStack_43 = 0;
      uStack_42 = 0;
      func_0x082ee988(&uStack_52,param_1 + 6);
      uStack_4b = *(undefined2 *)(param_1 + 0xd);
      uStack_49 = *(undefined2 *)(param_1 + 0xf);
      uStack_47 = *(undefined2 *)(param_1 + 0x11);
      uStack_45 = *(undefined2 *)(param_1 + 0x13);
      func_0x0825eb88(&bStack_58);
      *puVar9 = 0;
    }
    break;
  case 0xcde:
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcde,1,param_3);
    iVar1 = func_0x081fd412(param_1 + 6);
    uVar6 = uRam081f38dc;
    if (puVar9 != (undefined1 *)0x0) {
      if (iVar1 == 0) {
        func_0x082ee038(_DAT_081f38d0,uRam081f38e0);
        goto code_r0x081f38c8;
      }
      if (param_1[0xc] == 0) {
        bStack_58 = 1;
        func_0x082625c4();
      }
      else {
        bStack_58 = 0;
      }
      func_0x08262680(iVar1,&bStack_58);
      goto code_r0x081f370e;
    }
code_r0x081f3892:
    func_0x082ee038(_DAT_081f38d0,uVar6,0);
    break;
  case 0xcdf:
    func_0x082ee038(uRam081f3bd0,uRam081f3bcc,1,*(undefined2 *)(param_1 + 2),uVar8,iVar1);
    puVar9 = (undefined1 *)aux_081f3f5e(*param_1 >> 4,0x5b,0xcdf,1,param_3);
    if (puVar9 == (undefined1 *)0x0) {
      func_0x082eeb08(uRam081f3bd0,uRam081f3bd4,0);
      return (undefined1 *)0x0;
    }
    if ((*(short *)(param_1 + 2) == 2) || (param_1[6] < 2)) {
      func_0x08216794(0);
    }
code_r0x081f370e:
    uVar7 = 0;
code_r0x081f3710:
    *puVar9 = uVar7;
  }
  return puVar9;
}


/* input 081f639c function entry 081f6344 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_081f6344(int param_1,undefined4 param_2)

{
  char *pcVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 *puVar5;
  undefined1 uVar6;
  byte bVar7;
  byte bStack_2e;
  char cStack_2d;
  short asStack_2c [2];
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 auStack_1c [2];
  
  pcVar1 = _DAT_081f6490;
  uStack_28 = 0;
  uStack_24 = 0;
  asStack_2c[0] = 0;
  bStack_2e = 0xff;
  uStack_20 = 0;
  cStack_2d = -1;
  if (((param_1 == 0) || (*(short *)(param_1 + 5) == 0)) || (*(short *)(param_1 + 8) == 0)) {
    uVar2 = 3;
  }
  else if (*_DAT_081f6490 == '\0') {
    asStack_2c[0] = (ushort)*(byte *)(param_1 + 10) << 8;
    iVar3 = func_0x0822b784(&bStack_2e,&uStack_28,&uStack_24,&uStack_20,&cStack_2d);
    if (iVar3 == 0) {
      if (*(char *)(param_1 + 10) == cStack_2d) {
        if ((bStack_2e < 2) || (bStack_2e == 3)) {
          uVar4 = func_0x0822ce44();
          auStack_1c[0] = 0;
          puVar5 = (undefined1 *)func_0x081ed1b4(0x14);
          if (puVar5 != (undefined1 *)0x0) {
            puVar5[6] = bStack_2e;
            *puVar5 = *(undefined1 *)(param_1 + 3);
            puVar5[1] = *(undefined1 *)(param_1 + 4);
            *(undefined2 *)(puVar5 + 4) = *(undefined2 *)(param_1 + 1);
            *(undefined4 *)(puVar5 + 8) = uStack_28;
            puVar5[0x10] = cStack_2d;
            *(undefined2 *)(puVar5 + 2) = *(undefined2 *)(param_1 + 5);
            uVar6 = *(undefined1 *)(param_1 + 7);
            puVar5[0x12] = (char)param_2;
            puVar5[0x11] = uVar6;
            iVar3 = func_0x0822cc48(auStack_1c,uVar4,uStack_24,uStack_20,cStack_2d,_DAT_081f649c,
                                    puVar5);
            func_0x082ee038(_DAT_081f6498,_DAT_081f64a0,1,iVar3);
            if (iVar3 == 0xfb) {
              iVar3 = func_0x081f1d6a(auStack_1c[0]);
              bVar7 = (byte)iVar3;
              if (iVar3 == 0) {
                *pcVar1 = '\x01';
              }
              else {
                func_0x0822cd96(auStack_1c[0]);
              }
            }
            else if (iVar3 == 0) {
              bVar7 = 0;
            }
            else {
              bVar7 = 0xd;
            }
            return (uint)bVar7;
          }
          uVar6 = 4;
        }
        else {
          uVar6 = 2;
        }
      }
      else {
        uVar6 = 10;
      }
    }
    else {
      uVar6 = 1;
    }
    asStack_2c[0] = CONCAT11(asStack_2c[0]._1_1_,uVar6);
    uVar2 = func_0x081f71f2(asStack_2c,2,2,*(undefined2 *)(param_1 + 1),*(undefined1 *)(param_1 + 3)
                            ,*(undefined1 *)(param_1 + 4),*(undefined2 *)(param_1 + 5),
                            *(undefined1 *)(param_1 + 7),param_2);
  }
  else {
    func_0x082ee9d8(_DAT_081f6498,_DAT_081f6494,2,*(undefined2 *)(param_1 + 1),
                    *(undefined1 *)(param_1 + 4));
    uVar2 = 0;
  }
  return uVar2;
}


/* input 081fda16 function entry 081fd990 (created) */

/* WARNING: Possible PIC construction at 0x081fd9aa: Changing call to branch */
/* WARNING: Possible PIC construction at 0x081fd9fc: Changing call to branch */
/* WARNING: Possible PIC construction at 0x081fd8c8: Changing call to branch */
/* WARNING: Possible PIC construction at 0x081fd8fc: Changing call to branch */
/* WARNING: Possible PIC construction at 0x081ff6ec: Changing call to branch */
/* WARNING: Possible PIC construction at 0x081fd936: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x081ff6f0) */
/* WARNING: Removing unreachable block (ram,0x081fd8cc) */
/* WARNING: Removing unreachable block (ram,0x081fda00) */
/* WARNING: Removing unreachable block (ram,0x081fd88c) */
/* WARNING: Removing unreachable block (ram,0x081fd898) */
/* WARNING: Removing unreachable block (ram,0x081fd8ae) */
/* WARNING: Removing unreachable block (ram,0x081fd8d4) */
/* WARNING: Removing unreachable block (ram,0x081fd912) */
/* WARNING: Removing unreachable block (ram,0x081fd958) */
/* WARNING: Removing unreachable block (ram,0x081fd918) */
/* WARNING: Removing unreachable block (ram,0x081fd91c) */
/* WARNING: Removing unreachable block (ram,0x081fd92a) */
/* WARNING: Removing unreachable block (ram,0x081fd8da) */
/* WARNING: Removing unreachable block (ram,0x081fd8e6) */
/* WARNING: Removing unreachable block (ram,0x081fd8f2) */
/* WARNING: Removing unreachable block (ram,0x081fd8f6) */
/* WARNING: Removing unreachable block (ram,0x081fd8b4) */
/* WARNING: Removing unreachable block (ram,0x081fd8c0) */
/* WARNING: Removing unreachable block (ram,0x081fd89e) */
/* WARNING: Removing unreachable block (ram,0x081fd9ae) */
/* WARNING: Removing unreachable block (ram,0x081fd9b0) */
/* WARNING: Removing unreachable block (ram,0x081fd9c6) */
/* WARNING: Removing unreachable block (ram,0x081fd9d6) */
/* WARNING: Removing unreachable block (ram,0x081fd9e2) */
/* WARNING: Removing unreachable block (ram,0x081fda10) */
/* WARNING: Removing unreachable block (ram,0x081fd9f6) */
/* WARNING: Removing unreachable block (ram,0x081fd9dc) */
/* WARNING: Removing unreachable block (ram,0x081fd9d0) */
/* WARNING: Removing unreachable block (ram,0x081fd9b6) */
/* WARNING: Removing unreachable block (ram,0x081fd9ba) */
/* WARNING: Removing unreachable block (ram,0x081fd93a) */
/* WARNING: Removing unreachable block (ram,0x081fd940) */
/* WARNING: Removing unreachable block (ram,0x081fd952) */
/* WARNING: Removing unreachable block (ram,0x081fd900) */
/* WARNING: Removing unreachable block (ram,0x081ff694) */
/* WARNING: Removing unreachable block (ram,0x081ff6aa) */
/* WARNING: Removing unreachable block (ram,0x081ff6ae) */
/* WARNING: Removing unreachable block (ram,0x081ff6cc) */
/* WARNING: Removing unreachable block (ram,0x081ff6b4) */
/* WARNING: Removing unreachable block (ram,0x081ff6d0) */
/* WARNING: Removing unreachable block (ram,0x081ff6ba) */
/* WARNING: Removing unreachable block (ram,0x0825442c) */
/* WARNING: Removing unreachable block (ram,0x0825443a) */
/* WARNING: Removing unreachable block (ram,0x08254442) */
/* WARNING: Removing unreachable block (ram,0x08254452) */
/* WARNING: Removing unreachable block (ram,0x08254456) */
/* WARNING: Removing unreachable block (ram,0x08254484) */
/* WARNING: Removing unreachable block (ram,0x08254448) */
/* WARNING: Removing unreachable block (ram,0x08253d30) */
/* WARNING: Removing unreachable block (ram,0x08253d40) */
/* WARNING: Removing unreachable block (ram,0x08253d8c) */
/* WARNING: Removing unreachable block (ram,0x08253d56) */
/* WARNING: Removing unreachable block (ram,0x08253d60) */
/* WARNING: Removing unreachable block (ram,0x08253d62) */
/* WARNING: Removing unreachable block (ram,0x08253d80) */
/* WARNING: Removing unreachable block (ram,0x081fd956) */
/* WARNING: Removing unreachable block (ram,0x081fd8d0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_081fd990(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  func_0x081fd788(1,param_1,param_3,param_4,param_1,param_2);
                    /* WARNING: Could not recover jumptable at 0x082ee040. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_082ee044)(_DAT_081fda24,_DAT_081fda20,2,*param_1,param_2);
  return;
}


/* input 08205cd0 function entry 08205c9c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08205c9c(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 uVar5;
  
  iVar2 = _DAT_08205ce4;
  uVar5 = _DAT_08205cec;
  if (-1 < (int)((uint)*(ushort *)(_DAT_08205ce4 + 0x26) << 0x1f)) {
    iVar4 = func_0x08204dc0();
    if (iVar4 == 0) {
      iVar4 = func_0x082058b4();
      if (iVar4 == 0) {
        func_0x08205414();
        bVar1 = false;
      }
      else {
        bVar1 = false;
      }
    }
    else {
      bVar1 = true;
    }
    iVar4 = func_0x08205380(param_1);
    uVar3 = _DAT_08205ce8;
    if ((iVar4 != 0) || (uVar5 = 0, !bVar1)) {
      *(ushort *)(iVar2 + 0x26) = *(ushort *)(iVar2 + 0x26) | 1;
      *(char *)(iVar2 + 0x25) = (char)param_1;
      uVar5 = uVar3;
    }
  }
  return uVar5;
}


/* input 08206168 function entry 08206120 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08206120(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  
  iVar1 = _DAT_08206184;
  func_0x082ee038(_DAT_0820618c,_DAT_08206188,1,0);
  iVar2 = func_0x08205030(*(undefined1 *)(iVar1 + 0x25));
  if ((iVar2 == 0) && (iVar3 = func_0x08204dc0(), iVar3 != 0)) {
    if (*(code **)(iVar1 + 0x30) != (code *)0x0) {
      iStack_20 = iVar2;
      iStack_1c = iVar2;
      iStack_18 = iVar2;
      iStack_14 = iVar2;
      (**(code **)(iVar1 + 0x30))(4,&iStack_20);
      *(undefined4 *)(iVar1 + 0x30) = 0;
    }
    *(ushort *)(iVar1 + 0x26) = *(ushort *)(iVar1 + 0x26) & 0xfffe;
    *(undefined1 *)(iVar1 + 0x25) = 0;
    if (*(char *)(iVar1 + 0x24) == '\x01') {
      *(undefined1 *)(iVar1 + 0x24) = 0;
      func_0x0821717c();
    }
    else {
      *(undefined1 *)(iVar1 + 0x24) = 2;
    }
  }
  return;
}


/* input 08212a62 function entry 08212a0c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_08212a0c(int param_1,int param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uStack_34;
  undefined1 uStack_30;
  ushort uStack_2f;
  ushort uStack_2d;
  ushort uStack_2b;
  ushort uStack_29;
  ushort uStack_27;
  ushort uStack_25;
  ushort uStack_23;
  ushort uStack_21;
  ushort uStack_1f;
  ushort uStack_1d;
  
  uStack_34 = 0x15;
  func_0x082528d0(&uStack_30,0);
  uStack_2f = 0x8c;
  uStack_2b = 100;
  uStack_29 = 100;
  uStack_27 = 0xf0;
  uStack_25 = 0xf0;
  uStack_23 = 0xf0;
  uStack_21 = 0xf0;
  uStack_2d = 400;
  uStack_1f = 400;
  uVar1 = func_0x081c62f8(0xe440,&uStack_30,&uStack_34);
  if (param_4 == 0) {
    if (param_1 == 1) {
      if (param_2 == 0) {
        if (param_3 == 0) {
          uVar2 = (uint)uStack_2b;
        }
        else {
          uVar2 = (uint)uStack_29;
        }
      }
      else if (param_3 == 0) {
        uVar2 = (uint)uStack_23;
      }
      else {
        uVar2 = (uint)uStack_21;
      }
    }
    else if (param_2 == 0) {
      if (param_3 == 0) {
        uVar2 = (uint)uStack_2f;
      }
      else {
        uVar2 = (uint)uStack_2d;
      }
    }
    else if (param_3 == 0) {
      uVar2 = (uint)uStack_27;
    }
    else {
      uVar2 = (uint)uStack_25;
    }
  }
  else if (param_3 == 0) {
    uVar2 = (uint)uStack_1f;
  }
  else {
    uVar2 = (uint)uStack_1d;
  }
  func_0x082ee038(_DAT_08212afc,_DAT_08212af8,5,param_1,param_2,param_3,uVar2 * 1000,uVar1);
  return uVar2 * 1000;
}


/* input 08215908 function entry 08215884 (created) */

/* WARNING: Possible PIC construction at 0x0821589c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x082158e4: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08215918: Changing call to branch */
/* WARNING: Possible PIC construction at 0x082155c6: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08215618: Changing call to branch */
/* WARNING: Possible PIC construction at 0x08264bc4: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x0821561c) */
/* WARNING: Removing unreachable block (ram,0x0821591c) */
/* WARNING: Removing unreachable block (ram,0x0821592a) */
/* WARNING: Removing unreachable block (ram,0x08219508) */
/* WARNING: Removing unreachable block (ram,0x08219524) */
/* WARNING: Removing unreachable block (ram,0x08219554) */
/* WARNING: Removing unreachable block (ram,0x08219558) */
/* WARNING: Removing unreachable block (ram,0x0821955c) */
/* WARNING: Removing unreachable block (ram,0x0821960e) */
/* WARNING: Removing unreachable block (ram,0x08219560) */
/* WARNING: Removing unreachable block (ram,0x08219576) */
/* WARNING: Removing unreachable block (ram,0x0821957e) */
/* WARNING: Removing unreachable block (ram,0x082195b8) */
/* WARNING: Removing unreachable block (ram,0x08219588) */
/* WARNING: Removing unreachable block (ram,0x082195be) */
/* WARNING: Removing unreachable block (ram,0x082195c6) */
/* WARNING: Removing unreachable block (ram,0x082195e4) */
/* WARNING: Removing unreachable block (ram,0x082195ee) */
/* WARNING: Removing unreachable block (ram,0x0821960a) */
/* WARNING: Removing unreachable block (ram,0x082195f8) */
/* WARNING: Removing unreachable block (ram,0x082195fa) */
/* WARNING: Removing unreachable block (ram,0x08219602) */
/* WARNING: Removing unreachable block (ram,0x08219604) */
/* WARNING: Removing unreachable block (ram,0x082195ca) */
/* WARNING: Removing unreachable block (ram,0x082195ce) */
/* WARNING: Removing unreachable block (ram,0x0821957a) */
/* WARNING: Removing unreachable block (ram,0x0821958a) */
/* WARNING: Removing unreachable block (ram,0x08219594) */
/* WARNING: Removing unreachable block (ram,0x082195a2) */
/* WARNING: Removing unreachable block (ram,0x082195ae) */
/* WARNING: Removing unreachable block (ram,0x08219510) */
/* WARNING: Removing unreachable block (ram,0x082158e8) */
/* WARNING: Removing unreachable block (ram,0x08215902) */
/* WARNING: Removing unreachable block (ram,0x08215906) */
/* WARNING: Removing unreachable block (ram,0x082158f2) */
/* WARNING: Removing unreachable block (ram,0x0821943c) */
/* WARNING: Removing unreachable block (ram,0x08219494) */
/* WARNING: Removing unreachable block (ram,0x082194f0) */
/* WARNING: Removing unreachable block (ram,0x08219498) */
/* WARNING: Removing unreachable block (ram,0x082194d4) */
/* WARNING: Removing unreachable block (ram,0x082194d6) */
/* WARNING: Removing unreachable block (ram,0x082194e2) */
/* WARNING: Removing unreachable block (ram,0x082194de) */
/* WARNING: Removing unreachable block (ram,0x0821947a) */
/* WARNING: Removing unreachable block (ram,0x08219484) */
/* WARNING: Removing unreachable block (ram,0x08219486) */
/* WARNING: Removing unreachable block (ram,0x08219768) */
/* WARNING: Removing unreachable block (ram,0x082197b8) */
/* WARNING: Removing unreachable block (ram,0x08219782) */
/* WARNING: Removing unreachable block (ram,0x082197a6) */
/* WARNING: Removing unreachable block (ram,0x08219788) */
/* WARNING: Removing unreachable block (ram,0x082197a2) */
/* WARNING: Removing unreachable block (ram,0x08264bc8) */
/* WARNING: Removing unreachable block (ram,0x082155fa) */
/* WARNING: Removing unreachable block (ram,0x08215610) */
/* WARNING: Removing unreachable block (ram,0x08215600) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_08215884(undefined4 param_1,char *param_2,int param_3,undefined4 param_4)

{
  code *pcVar1;
  byte bVar2;
  bool bVar3;
  char cVar4;
  char *pcVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int extraout_r1;
  undefined4 uVar10;
  undefined4 extraout_r2;
  undefined4 extraout_r3;
  undefined4 extraout_r3_00;
  char *unaff_r4;
  byte *pbVar11;
  undefined4 unaff_r5;
  undefined4 uVar12;
  undefined4 unaff_r6;
  undefined4 uVar13;
  undefined4 unaff_r7;
  uint *puVar14;
  char *unaff_lr;
  undefined4 uVar15;
  int *piVar16;
  undefined4 *puVar18;
  undefined8 uVar19;
  uint uStack_28;
  uint uStack_24;
  uint uStack_20;
  char *pcStack_18;
  undefined2 uStack_10;
  undefined1 uStack_e;
  char *pcStack_d;
  undefined1 uStack_9;
  int *piVar17;
  
  pcStack_d._1_3_ = (undefined3)unaff_r6;
  uStack_9 = (undefined1)((uint)unaff_r6 >> 0x18);
  uStack_10 = (undefined2)unaff_r5;
  uStack_e = (undefined1)((uint)unaff_r5 >> 0x10);
  pcStack_d._0_1_ = (undefined1)((uint)unaff_r5 >> 0x18);
  if ((param_2 == (char *)0x0) || ((param_3 != 0xb && (param_3 != 2)))) {
    uVar10 = 0x7f;
    iVar7 = _DAT_082159c8 + 0x41;
    unaff_lr = (char *)0x82158a1;
    iVar8 = _DAT_082159c8;
    unaff_r4 = param_2;
    register0x00000054 = (BADSPACEBASE *)&uStack_28;
    goto SUB_0825442c;
  }
  func_0x082ee038(_DAT_082159d0,_DAT_082159cc,1,*param_2);
  pbVar11 = _DAT_082159d4;
  cVar4 = *param_2;
  if (cVar4 == '\x01') {
    uStack_20 = (uint)_DAT_082159d4[0x25];
    uStack_24 = (uint)_DAT_082159d4[0x24];
    uStack_28 = (uint)*_DAT_082159d4;
    uVar19 = func_0x082ee038(_DAT_082159d0,_DAT_082159d8,4,param_2[1]);
    iVar7 = (int)((ulonglong)uVar19 >> 0x20);
    if (*pbVar11 == param_2[1]) {
      return (uint)uVar19;
    }
    *pbVar11 = param_2[1];
    bVar2 = param_2[2];
    pbVar11[1] = bVar2;
    if (param_2[1] == '\0') {
      if (bVar2 == 1) {
        iVar8 = 2;
      }
      else {
        iVar8 = 1;
      }
      unaff_lr = (char *)0x821591d;
      uVar10 = 1;
      unaff_r4 = param_2;
      register0x00000054 = (BADSPACEBASE *)&uStack_28;
SUB_082157d8:
      *(char **)((int)register0x00000054 + -4) = unaff_lr;
      *(undefined4 *)((int)register0x00000054 + -8) = uVar10;
      *(byte **)((int)register0x00000054 + -0xc) = pbVar11;
      *(char **)((int)register0x00000054 + -0x10) = unaff_r4;
      piVar16 = (int *)((int)register0x00000054 + -0x14);
      *piVar16 = iVar7;
      piVar17 = (int *)((int)register0x00000054 + -0x18);
      *piVar17 = iVar8;
      pcVar5 = _DAT_0821586c;
      if ((iVar8 != 0) && (pcVar5 = _DAT_08215878, 1 < iVar8 - 1U)) {
        func_0x0825442c(_DAT_08215868 + 0x41,_DAT_08215868,0x121);
                    /* WARNING: Does not return */
        pcVar1 = (code *)software_udf(0xff,0x82157f6);
        (*pcVar1)();
      }
      if ((pcVar5 != (char *)0x0) && (*pcVar5 != -1)) {
        pcVar5[2] = '\0';
        iVar7 = _DAT_0821587c;
        if (iVar8 == 0) {
          iVar6 = (int)*(char *)(_DAT_0821587c + 4);
          if (iVar6 != -1) {
            if ((*(char *)(_DAT_0821587c + 6) == '\0') && (*(char *)(_DAT_0821587c + 5) != '\0')) {
              iVar6 = func_0x082280c8();
            }
            else {
              iVar6 = -1;
            }
          }
          cVar4 = *(char *)(iVar7 + 4);
          *piVar16 = iVar6;
          *piVar17 = (int)cVar4;
          func_0x082ee038(_DAT_08215874,_DAT_08215880,3,*(undefined1 *)(iVar7 + 6));
        }
        else if (pcVar5[1] != '\0') {
          iVar7 = func_0x082280c8();
          goto LAB_08215800;
        }
      }
      iVar7 = -1;
LAB_08215800:
      cVar4 = *pcVar5;
      *piVar16 = iVar7;
      *piVar17 = (int)cVar4;
      uVar9 = func_0x082ee038(_DAT_08215874,_DAT_08215870,3,iVar8);
      return uVar9;
    }
    unaff_lr = (char *)0x82158e9;
    unaff_r6 = 1;
    unaff_r4 = param_2;
    puVar14 = &uStack_28;
  }
  else {
    if (cVar4 != '\x02') {
      if (cVar4 == '\x03') {
        pcStack_18 = param_2 + 1;
        uStack_9 = (undefined1)((uint)extraout_r3 >> 0x18);
        uStack_10 = 0xc3f;
        uStack_e = 10;
        pcStack_d = pcStack_18;
        func_0x0826f134();
        func_0x082593d8(&uStack_10,0);
        unaff_lr = (char *)0x8264bc9;
        register0x00000054 = (BADSPACEBASE *)&pcStack_18;
SUB_0826f150:
        iVar8 = *_DAT_0826f15c;
        if (iVar8 == 0) {
          return 0;
        }
        *(char **)((int)register0x00000054 + -4) = unaff_lr;
        *(char **)((int)register0x00000054 + -8) = unaff_r4;
        iVar7 = func_0x082eebc8();
        if (iVar7 == 1) {
          return 1;
        }
        func_0x082ee888(iVar8);
        func_0x082ef1b8();
        pcVar5 = (char *)func_0x082ef2b8(iVar8);
        if (pcVar5 == (char *)0x1) {
          pcVar5 = (char *)func_0x0826f128();
        }
        *(char **)((int)register0x00000054 + -4) = pcVar5;
                    /* WARNING: Could not recover jumptable at 0x082ee080. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        uVar9 = (*_DAT_082ee084)(*(char **)((int)register0x00000054 + -4));
        return uVar9;
      }
      if (cVar4 == '\x04') {
        uVar9 = func_0x082ee038(_DAT_082159d0,_DAT_082159e0,1,param_2[1]);
        if (param_2[1] != '\0') {
          return uVar9;
        }
        pcStack_18 = (char *)func_0x0820b4dc();
        if (pcStack_18 != (char *)0x0) {
          uStack_10 = 0xd;
          uStack_e = 0;
          pcStack_d = (char *)((int)pcStack_18 << 8);
          uStack_9 = (undefined1)((uint)pcStack_18 >> 0x18);
          func_0x0820922c();
          func_0x0820b520(CONCAT13(uStack_9,pcStack_d._1_3_),
                          CONCAT13(pcStack_d._0_1_,CONCAT12(uStack_e,uStack_10)),0);
          goto SUB_0826f150;
        }
        uVar10 = 0xc2;
        iVar8 = _DAT_082159e4;
        param_4 = extraout_r3_00;
      }
      else {
        uVar10 = 200;
        iVar8 = _DAT_082159e8;
        param_4 = extraout_r3;
      }
      iVar7 = iVar8 + 0x41;
      unaff_r5 = CONCAT13(pcStack_d._0_1_,CONCAT12(uStack_e,uStack_10));
      unaff_r6 = CONCAT13(uStack_9,pcStack_d._1_3_);
      goto SUB_0825442c;
    }
    uStack_28 = (uint)_DAT_082159d4[2];
    func_0x082ee038(_DAT_082159d0,_DAT_082159dc,2,param_2[1]);
    uVar9 = (uint)(byte)param_2[1];
    if (pbVar11[2] == uVar9) {
      return uVar9;
    }
    pbVar11[2] = param_2[1];
    if (uVar9 == 0) {
      pbVar11 = (byte *)CONCAT13(pcStack_d._0_1_,CONCAT12(uStack_e,uStack_10));
      uVar10 = CONCAT13(uStack_9,pcStack_d._1_3_);
      iVar8 = 0;
      iVar7 = extraout_r1;
      goto SUB_082157d8;
    }
    pbVar11 = (byte *)CONCAT13(pcStack_d._0_1_,CONCAT12(uStack_e,uStack_10));
    unaff_r6 = CONCAT13(uStack_9,pcStack_d._1_3_);
    puVar14 = (uint *)register0x00000054;
  }
  unaff_r5 = 0;
  *(char **)((int)puVar14 + -4) = unaff_lr;
  *(byte **)((int)puVar14 + -8) = pbVar11;
  *(char **)((int)puVar14 + -0xc) = unaff_r4;
  register0x00000054 = (BADSPACEBASE *)((int)puVar14 + -0x60);
  func_0x082528d0((undefined1 *)((int)puVar14 + -0x58),0,0x48);
  unaff_r4 = _DAT_0821562c;
  *(undefined2 *)((int)puVar14 + -0x58) = 10;
  *(undefined4 *)((int)puVar14 + -0x18) = _DAT_08215628;
  if (((_DAT_0821562c != (char *)0x0) && (*_DAT_0821562c != -1)) &&
     (iVar8 = func_0x08228134(), iVar8 != -1)) {
    *unaff_r4 = -1;
  }
  if ((unaff_r4 != (char *)0x0) && (*unaff_r4 == -1)) {
    cVar4 = func_0x08227f60((undefined1 *)((int)puVar14 + -0x58));
    *unaff_r4 = cVar4;
  }
  if (*unaff_r4 != -1) {
    unaff_r4[2] = '\x01';
    if (unaff_r4[1] == '\0') {
      func_0x081fca4c(_DAT_08215634);
      uVar10 = func_0x0822803c((int)*unaff_r4);
    }
    else {
      uVar10 = 0xffffffff;
    }
    cVar4 = *unaff_r4;
    *(undefined4 *)((int)puVar14 + -0x5c) = uVar10;
    *(int *)((int)puVar14 + -0x60) = (int)cVar4;
    uVar9 = func_0x082ee038(_DAT_0821563c,_DAT_08215638,3,0);
    return uVar9;
  }
  uVar10 = 0x109;
  iVar7 = _DAT_08215630 + 0x41;
  unaff_lr = (char *)0x82155cb;
  param_4 = 0;
  iVar8 = _DAT_08215630;
SUB_0825442c:
  piVar16 = _DAT_08254488;
  *(char **)((int)register0x00000054 + -4) = unaff_lr;
  *(undefined4 *)((int)register0x00000054 + -8) = unaff_r7;
  *(undefined4 *)((int)register0x00000054 + -0xc) = unaff_r6;
  *(undefined4 *)((int)register0x00000054 + -0x10) = unaff_r5;
  puVar18 = (undefined4 *)((int)register0x00000054 + -0x14);
  *puVar18 = unaff_r4;
  *(undefined4 *)((int)register0x00000054 + -0x18) = param_4;
  if (*_DAT_08254488 == 0) {
    func_0x0824db8e();
    *piVar16 = 1;
  }
  uVar19 = func_0x081c4d10();
  if ((int)uVar19 != 0) {
    bVar3 = (bool)isCurrentModePrivileged();
    if (bVar3) {
      isIRQinterruptsEnabled();
    }
    disableIRQinterrupts();
    func_0x081c53ba();
    *(uint *)(_DAT_08254490 + 0x14) = *(uint *)(_DAT_08254490 + 0x14) | 8;
    *_DAT_08254494 = 2;
    _DAT_08254494[1] = iVar7;
    _DAT_08254494[2] = iVar8;
    _DAT_08254494[3] = uVar10;
    _DAT_08254494[4] = _DAT_08254498;
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  uVar10 = *puVar18;
  uVar12 = *(undefined4 *)((int)register0x00000054 + -0x10);
  uVar13 = *(undefined4 *)((int)register0x00000054 + -0xc);
  uVar15 = *(undefined4 *)((int)register0x00000054 + -4);
  *(undefined4 *)((int)register0x00000054 + -4) = *(undefined4 *)((int)register0x00000054 + -0x18);
  *(undefined4 *)((int)register0x00000054 + -8) = extraout_r2;
  *(int *)((int)register0x00000054 + -0xc) = (int)((ulonglong)uVar19 >> 0x20);
  *(undefined4 *)((int)register0x00000054 + -0x10) = _DAT_0825448c;
  *puVar18 = uVar15;
  *(undefined4 *)((int)register0x00000054 + -0x18) = uVar13;
  *(undefined4 *)((int)register0x00000054 + -0x1c) = uVar12;
  *(undefined4 *)((int)register0x00000054 + -0x20) = uVar10;
  uVar9 = 0;
  if (*_DAT_08253d90 != '\0') {
    *(undefined1 **)((int)register0x00000054 + -0x144) =
         (undefined1 *)((int)register0x00000054 + -0xc);
    uVar9 = func_0x082ebd20((undefined1 *)((int)register0x00000054 + -0x120),0x100,
                            *(undefined4 *)((int)register0x00000054 + -0x10));
    piVar16 = _DAT_08253d94;
    if ((int)uVar9 < 0) {
      uVar9 = 0;
    }
    else {
      if (0xff < uVar9) {
        uVar9 = 0xff;
      }
      *(undefined4 *)((int)register0x00000054 + -0x134) = 4;
      *(undefined1 **)((int)register0x00000054 + -0x130) =
           (undefined1 *)((int)register0x00000054 + -0x120);
      *(int **)((int)register0x00000054 + -0x138) = _DAT_08253d94;
      *(uint *)((int)register0x00000054 + -300) = uVar9;
      *(undefined4 *)((int)register0x00000054 + -0x128) = 0;
      func_0x082ede38(0xf12,0,(undefined1 *)((int)register0x00000054 + -0x140));
      *piVar16 = *piVar16 + 1;
    }
  }
  return uVar9;
}


/* input 08226624 function entry 08226384 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * aux_08226384(undefined4 param_1,char *param_2)

{
  undefined2 uVar1;
  byte bVar2;
  char cVar3;
  int *piVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  undefined1 uVar15;
  undefined4 uVar16;
  uint uVar17;
  undefined1 *puVar18;
  uint uVar19;
  
  if (param_2 == (char *)0x0) {
LAB_08226390:
    puVar18 = (undefined1 *)0x0;
  }
  else {
    func_0x082ee038(_DAT_08226534,_DAT_08226530,1,param_2[0x18]);
    piVar4 = _DAT_08226538;
    if (*param_2 == '\x02') {
      puVar18 = (undefined1 *)0x0;
    }
    else {
      if (*_DAT_08226538 == 0) {
        puVar18 = (undefined1 *)func_0x082ee408(0x10c);
        if (puVar18 == (undefined1 *)0x0) goto LAB_08226390;
        func_0x082528d0(puVar18,0,0x10c);
        uVar10 = *(undefined4 *)(param_2 + 4);
        uVar11 = *(undefined4 *)(param_2 + 8);
        uVar16 = *(undefined4 *)(param_2 + 0xc);
        *(undefined4 *)(puVar18 + 0xb4) = *(undefined4 *)param_2;
        *(undefined4 *)(puVar18 + 0xb8) = uVar10;
        *(undefined4 *)(puVar18 + 0xbc) = uVar11;
        *(undefined4 *)(puVar18 + 0xc0) = uVar16;
        uVar10 = *(undefined4 *)(param_2 + 0x14);
        uVar11 = *(undefined4 *)(param_2 + 0x18);
        uVar16 = *(undefined4 *)(param_2 + 0x1c);
        *(undefined4 *)(puVar18 + 0xc4) = *(undefined4 *)(param_2 + 0x10);
        *(undefined4 *)(puVar18 + 200) = uVar10;
        *(undefined4 *)(puVar18 + 0xcc) = uVar11;
        *(undefined4 *)(puVar18 + 0xd0) = uVar16;
        uVar10 = *(undefined4 *)(param_2 + 0x24);
        *(undefined4 *)(puVar18 + 0xd4) = *(undefined4 *)(param_2 + 0x20);
        *(undefined4 *)(puVar18 + 0xd8) = uVar10;
        puVar18[0xb4] = *param_2;
        *(undefined4 *)(puVar18 + 0x68) = _DAT_0822653c;
        *(undefined4 *)(puVar18 + 0x70) = _DAT_08226540;
        *(undefined4 *)(puVar18 + 0x9c) = _DAT_08226544;
      }
      else {
        puVar18 = (undefined1 *)0x0;
      }
      puVar6 = (undefined4 *)func_0x082ee408(0x1e8);
      bVar2 = param_2[0x18];
      uVar19 = (uint)bVar2;
      uVar7 = func_0x08223d14(0);
      uVar8 = func_0x08223d14(1);
      puVar5 = _DAT_0822655c;
      if (uVar19 - 2 < 3) {
        *_DAT_0822655c = 1;
        func_0x08225ed8(puVar5);
      }
      else {
        if (*(int *)(param_2 + 0x24) == 8) {
          uVar15 = 2;
        }
        else {
          *_DAT_0822655c = 0;
          uVar12 = uVar7;
          if (48000 < (uint)puVar6[7]) {
            uVar12 = uVar8;
          }
          if (uVar12 < 3) goto LAB_08226436;
          uVar15 = 1;
        }
        *puVar5 = uVar15;
      }
LAB_08226436:
      func_0x082ee038(_DAT_08226534,_DAT_08226548,1,*puVar5);
      func_0x081b58bc(*puVar5,1);
      if (puVar6 == (undefined4 *)0x0) {
        func_0x082eeb08(_DAT_08226534,_DAT_0822654c,0);
        func_0x0825442c(_DAT_08226550 + 0x43,_DAT_08226550,0x314);
        func_0x082ee038(_DAT_08226534,_DAT_08226554,0);
        if (*piVar4 == 0) {
          func_0x082ee4a8(puVar18);
        }
        goto LAB_08226390;
      }
      func_0x082528d0(puVar6,0,0x1e8);
      *puVar6 = 2;
      puVar6[1] = 0;
      *(byte *)(puVar6 + 4) = bVar2;
      puVar6[3] = 0xd;
      uVar15 = *_DAT_08226558;
      puVar6[8] = *(undefined4 *)(param_2 + 0x24);
      uVar17 = *(uint *)(param_2 + 0x1c);
      *(undefined1 *)((int)puVar6 + 0x45) = uVar15;
      puVar6[7] = uVar17;
      uVar12 = uVar7;
      if (48000 < uVar17) {
        uVar12 = uVar8;
      }
      if (1 < uVar12) {
        *(undefined1 *)((int)puVar6 + 0x45) = 1;
      }
      if (param_2[0x20] == '\0') {
        *(undefined1 *)((int)puVar6 + 0x11) = 1;
      }
      else {
        *(undefined1 *)((int)puVar6 + 0x11) = 2;
        if ((byte)param_2[0x20] - 2 < 2) {
          *(undefined1 *)(puVar6 + 9) = 1;
          uVar10 = func_0x081ba970();
          puVar6[0xb] = uVar10;
        }
      }
      cVar3 = param_2[0x21];
      if (cVar3 == '\x02') {
LAB_08226506:
        uVar10 = 5000;
      }
      else if (cVar3 == '\x03') {
        uVar10 = 0x1d4c;
      }
      else if (cVar3 == '\x04') {
        uVar10 = 10000;
      }
      else if (cVar3 == '\x05') {
        uVar10 = 1000;
      }
      else {
        if (cVar3 != '\x06') goto LAB_08226506;
        uVar10 = 2000;
      }
      puVar6[6] = uVar10;
      *(undefined2 *)(puVar6 + 5) = *(undefined2 *)(param_2 + 0x22);
      uVar10 = func_0x081ba968();
      puVar6[10] = uVar10;
      func_0x081bac10();
      uVar10 = *(undefined4 *)puVar6[10];
      uVar12 = (uint)*(byte *)((int)puVar6 + 0x45);
      uVar17 = (uint)*(ushort *)(puVar6 + 5);
      uVar11 = puVar6[6];
      uVar13 = (uint)*(byte *)((int)puVar6 + 0x12);
      uVar14 = (uint)*(byte *)((int)puVar6 + 0x11);
      func_0x082ee038(_DAT_0822685c,_DAT_08226858,0xb,*(undefined1 *)(puVar6 + 4),puVar6[8],
                      puVar6[7],uVar14,uVar13,uVar11,uVar17,uVar12,uVar10,uVar7,uVar8);
      if (*(int *)(param_2 + 0x24) == 2) {
        uVar16 = 1;
      }
      else {
        if (48000 < (uint)puVar6[7]) {
          func_0x08223bec(1);
        }
        uVar16 = 0;
      }
      func_0x081b9084(uVar16,puVar6 + 0x3f);
      func_0x082ee038(_DAT_0822685c,_DAT_08226860,3,puVar6[0x3f],puVar6[0x69],puVar6[0x6a],uVar14,
                      uVar13,uVar11,uVar17,uVar12,uVar10,uVar7,uVar8);
      puVar6[0x5a] = 1;
      if (*(int *)(param_2 + 0x24) == 2) {
        uVar10 = 2;
      }
      else {
        uVar10 = 10;
      }
      puVar6[0x58] = uVar10;
      if (((*(int *)(param_2 + 0x24) == 0x1234) || (*(int *)(param_2 + 0x24) == 0x5678)) ||
         (uVar19 == 2)) {
        uVar10 = *(undefined4 *)(param_2 + 0x1c);
        puVar6[0x54] = uVar10;
        puVar6[0x55] = uVar10;
      }
      else {
        uVar10 = func_0x081b82f4(8);
        puVar6[0x55] = uVar10;
        uVar10 = func_0x081b82f4(8);
        puVar6[0x54] = uVar10;
      }
      *(undefined1 *)((int)puVar6 + 0x19b) = 0;
      if (param_2[0x20] == '\x03') {
        uVar15 = 4;
      }
      else {
        uVar15 = 0;
      }
      *(undefined1 *)((int)puVar6 + 0x25) = uVar15;
      *(short *)(puVar6 + 0x57) = (short)((((uint)puVar6[0x54] / 1000) * puVar6[6]) / 1000);
      iVar9 = func_0x08223b14(puVar6[3]);
      if (iVar9 != 0) {
        uVar10 = func_0x08223b14(puVar6[3]);
        puVar6[0x54] = uVar10;
      }
      if (*(int *)(param_2 + 0x24) == 2) {
        puVar6[3] = 0xc;
        *(undefined1 *)((int)puVar6 + 0x25) = 1;
        iVar9 = func_0x08223340();
        if (iVar9 == 2) {
          iVar9 = func_0x081fd47c();
          if (iVar9 == 0x20) {
            uVar10 = 1;
          }
          else {
            uVar10 = 2;
          }
        }
        else {
          uVar10 = func_0x08223340();
        }
        uVar11 = _DAT_08226868;
        uVar1 = *_DAT_08226864;
        puVar6[0x10] = uVar10;
        *(undefined2 *)(puVar6 + 0xf) = uVar1;
        func_0x082ee038(_DAT_0822685c,uVar11,2,uVar10,uVar1);
        uVar10 = func_0x081b82f4(6);
        puVar6[0x55] = uVar10;
        uVar7 = func_0x081b82f4(6);
        puVar6[0x54] = uVar7;
        *(short *)(puVar6 + 0x57) = (short)((puVar6[6] * (uVar7 / 1000)) / 1000);
        iVar9 = func_0x08223b14(puVar6[3]);
        if (iVar9 != 0) {
          uVar10 = func_0x08223b14(puVar6[3]);
          puVar6[0x54] = uVar10;
        }
      }
      uVar11 = _DAT_0822686c;
      uVar10 = _DAT_0822685c;
      *(undefined1 *)((int)puVar6 + 0x19a) = 6;
      *(undefined1 *)((int)puVar6 + 0x1e5) = 1;
      puVar6[0x59] = 1;
      puVar6[0x75] = 1;
      func_0x082ee038(uVar10,uVar11,1,1);
      func_0x082ee038(_DAT_0822685c,_DAT_08226870,0);
      func_0x0821ec40(0xc,puVar6,1);
      uVar10 = func_0x081ba41c(puVar6,0x1e8,10);
      if (uVar19 == 1) {
        uVar11 = 3;
LAB_08226710:
        func_0x081ba188(0x220,uVar11,uVar10,1);
      }
      else {
        if (uVar19 == 2) {
          uVar11 = 4;
          goto LAB_08226710;
        }
        if (uVar19 == 3) {
          uVar11 = 0x105;
          goto LAB_08226710;
        }
        if (uVar19 == 4) {
          uVar11 = 5;
          goto LAB_08226710;
        }
      }
      func_0x082ee4a8(puVar6);
      if (puVar18 != (undefined1 *)0x0) {
        *puVar18 = 1;
        *(undefined4 *)(puVar18 + 0x1c) = param_1;
      }
      *piVar4 = (int)puVar18;
      *_DAT_08226874 = 1;
    }
    piVar4 = _DAT_08226878;
    if (*param_2 != '\0') {
      if (*_DAT_08226878 == 0) {
        puVar18 = (undefined1 *)func_0x082ee408(0x10c);
        if (puVar18 == (undefined1 *)0x0) goto LAB_08226390;
        func_0x082528d0(puVar18,0,0x10c);
        uVar10 = *(undefined4 *)(param_2 + 4);
        uVar11 = *(undefined4 *)(param_2 + 8);
        uVar16 = *(undefined4 *)(param_2 + 0xc);
        *(undefined4 *)(puVar18 + 0xb4) = *(undefined4 *)param_2;
        *(undefined4 *)(puVar18 + 0xb8) = uVar10;
        *(undefined4 *)(puVar18 + 0xbc) = uVar11;
        *(undefined4 *)(puVar18 + 0xc0) = uVar16;
        uVar10 = *(undefined4 *)(param_2 + 0x14);
        uVar11 = *(undefined4 *)(param_2 + 0x18);
        uVar16 = *(undefined4 *)(param_2 + 0x1c);
        *(undefined4 *)(puVar18 + 0xc4) = *(undefined4 *)(param_2 + 0x10);
        *(undefined4 *)(puVar18 + 200) = uVar10;
        *(undefined4 *)(puVar18 + 0xcc) = uVar11;
        *(undefined4 *)(puVar18 + 0xd0) = uVar16;
        uVar10 = *(undefined4 *)(param_2 + 0x24);
        *(undefined4 *)(puVar18 + 0xd4) = *(undefined4 *)(param_2 + 0x20);
        *(undefined4 *)(puVar18 + 0xd8) = uVar10;
        puVar18[0xb4] = *param_2;
        *(undefined4 *)(puVar18 + 0x68) = _DAT_0822687c;
        *(undefined4 *)(puVar18 + 0x70) = _DAT_08226880;
        *(undefined4 *)(puVar18 + 0x9c) = _DAT_08226884;
      }
      iVar9 = func_0x08225f18(param_2 + 4);
      if (iVar9 == -0x1b01) {
        func_0x082ee038(_DAT_0822685c,_DAT_08226888,0);
        if (*piVar4 == 0) {
          func_0x082ee4a8(puVar18);
          return (undefined1 *)0x0;
        }
        goto LAB_08226390;
      }
      if (puVar18 != (undefined1 *)0x0) {
        *puVar18 = 1;
        *(undefined4 *)(puVar18 + 0x1c) = param_1;
      }
      *piVar4 = (int)puVar18;
    }
    func_0x082ee038(_DAT_0822685c,_DAT_0822688c,0);
  }
  return puVar18;
}


/* input 0822665a function entry 08226384 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * aux_08226384(undefined4 param_1,char *param_2)

{
  undefined2 uVar1;
  byte bVar2;
  char cVar3;
  int *piVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  undefined1 uVar15;
  undefined4 uVar16;
  uint uVar17;
  undefined1 *puVar18;
  uint uVar19;
  
  if (param_2 == (char *)0x0) {
LAB_08226390:
    puVar18 = (undefined1 *)0x0;
  }
  else {
    func_0x082ee038(_DAT_08226534,_DAT_08226530,1,param_2[0x18]);
    piVar4 = _DAT_08226538;
    if (*param_2 == '\x02') {
      puVar18 = (undefined1 *)0x0;
    }
    else {
      if (*_DAT_08226538 == 0) {
        puVar18 = (undefined1 *)func_0x082ee408(0x10c);
        if (puVar18 == (undefined1 *)0x0) goto LAB_08226390;
        func_0x082528d0(puVar18,0,0x10c);
        uVar10 = *(undefined4 *)(param_2 + 4);
        uVar11 = *(undefined4 *)(param_2 + 8);
        uVar16 = *(undefined4 *)(param_2 + 0xc);
        *(undefined4 *)(puVar18 + 0xb4) = *(undefined4 *)param_2;
        *(undefined4 *)(puVar18 + 0xb8) = uVar10;
        *(undefined4 *)(puVar18 + 0xbc) = uVar11;
        *(undefined4 *)(puVar18 + 0xc0) = uVar16;
        uVar10 = *(undefined4 *)(param_2 + 0x14);
        uVar11 = *(undefined4 *)(param_2 + 0x18);
        uVar16 = *(undefined4 *)(param_2 + 0x1c);
        *(undefined4 *)(puVar18 + 0xc4) = *(undefined4 *)(param_2 + 0x10);
        *(undefined4 *)(puVar18 + 200) = uVar10;
        *(undefined4 *)(puVar18 + 0xcc) = uVar11;
        *(undefined4 *)(puVar18 + 0xd0) = uVar16;
        uVar10 = *(undefined4 *)(param_2 + 0x24);
        *(undefined4 *)(puVar18 + 0xd4) = *(undefined4 *)(param_2 + 0x20);
        *(undefined4 *)(puVar18 + 0xd8) = uVar10;
        puVar18[0xb4] = *param_2;
        *(undefined4 *)(puVar18 + 0x68) = _DAT_0822653c;
        *(undefined4 *)(puVar18 + 0x70) = _DAT_08226540;
        *(undefined4 *)(puVar18 + 0x9c) = _DAT_08226544;
      }
      else {
        puVar18 = (undefined1 *)0x0;
      }
      puVar6 = (undefined4 *)func_0x082ee408(0x1e8);
      bVar2 = param_2[0x18];
      uVar19 = (uint)bVar2;
      uVar7 = func_0x08223d14(0);
      uVar8 = func_0x08223d14(1);
      puVar5 = _DAT_0822655c;
      if (uVar19 - 2 < 3) {
        *_DAT_0822655c = 1;
        func_0x08225ed8(puVar5);
      }
      else {
        if (*(int *)(param_2 + 0x24) == 8) {
          uVar15 = 2;
        }
        else {
          *_DAT_0822655c = 0;
          uVar12 = uVar7;
          if (48000 < (uint)puVar6[7]) {
            uVar12 = uVar8;
          }
          if (uVar12 < 3) goto LAB_08226436;
          uVar15 = 1;
        }
        *puVar5 = uVar15;
      }
LAB_08226436:
      func_0x082ee038(_DAT_08226534,_DAT_08226548,1,*puVar5);
      func_0x081b58bc(*puVar5,1);
      if (puVar6 == (undefined4 *)0x0) {
        func_0x082eeb08(_DAT_08226534,_DAT_0822654c,0);
        func_0x0825442c(_DAT_08226550 + 0x43,_DAT_08226550,0x314);
        func_0x082ee038(_DAT_08226534,_DAT_08226554,0);
        if (*piVar4 == 0) {
          func_0x082ee4a8(puVar18);
        }
        goto LAB_08226390;
      }
      func_0x082528d0(puVar6,0,0x1e8);
      *puVar6 = 2;
      puVar6[1] = 0;
      *(byte *)(puVar6 + 4) = bVar2;
      puVar6[3] = 0xd;
      uVar15 = *_DAT_08226558;
      puVar6[8] = *(undefined4 *)(param_2 + 0x24);
      uVar17 = *(uint *)(param_2 + 0x1c);
      *(undefined1 *)((int)puVar6 + 0x45) = uVar15;
      puVar6[7] = uVar17;
      uVar12 = uVar7;
      if (48000 < uVar17) {
        uVar12 = uVar8;
      }
      if (1 < uVar12) {
        *(undefined1 *)((int)puVar6 + 0x45) = 1;
      }
      if (param_2[0x20] == '\0') {
        *(undefined1 *)((int)puVar6 + 0x11) = 1;
      }
      else {
        *(undefined1 *)((int)puVar6 + 0x11) = 2;
        if ((byte)param_2[0x20] - 2 < 2) {
          *(undefined1 *)(puVar6 + 9) = 1;
          uVar10 = func_0x081ba970();
          puVar6[0xb] = uVar10;
        }
      }
      cVar3 = param_2[0x21];
      if (cVar3 == '\x02') {
LAB_08226506:
        uVar10 = 5000;
      }
      else if (cVar3 == '\x03') {
        uVar10 = 0x1d4c;
      }
      else if (cVar3 == '\x04') {
        uVar10 = 10000;
      }
      else if (cVar3 == '\x05') {
        uVar10 = 1000;
      }
      else {
        if (cVar3 != '\x06') goto LAB_08226506;
        uVar10 = 2000;
      }
      puVar6[6] = uVar10;
      *(undefined2 *)(puVar6 + 5) = *(undefined2 *)(param_2 + 0x22);
      uVar10 = func_0x081ba968();
      puVar6[10] = uVar10;
      func_0x081bac10();
      uVar10 = *(undefined4 *)puVar6[10];
      uVar12 = (uint)*(byte *)((int)puVar6 + 0x45);
      uVar17 = (uint)*(ushort *)(puVar6 + 5);
      uVar11 = puVar6[6];
      uVar13 = (uint)*(byte *)((int)puVar6 + 0x12);
      uVar14 = (uint)*(byte *)((int)puVar6 + 0x11);
      func_0x082ee038(_DAT_0822685c,_DAT_08226858,0xb,*(undefined1 *)(puVar6 + 4),puVar6[8],
                      puVar6[7],uVar14,uVar13,uVar11,uVar17,uVar12,uVar10,uVar7,uVar8);
      if (*(int *)(param_2 + 0x24) == 2) {
        uVar16 = 1;
      }
      else {
        if (48000 < (uint)puVar6[7]) {
          func_0x08223bec(1);
        }
        uVar16 = 0;
      }
      func_0x081b9084(uVar16,puVar6 + 0x3f);
      func_0x082ee038(_DAT_0822685c,_DAT_08226860,3,puVar6[0x3f],puVar6[0x69],puVar6[0x6a],uVar14,
                      uVar13,uVar11,uVar17,uVar12,uVar10,uVar7,uVar8);
      puVar6[0x5a] = 1;
      if (*(int *)(param_2 + 0x24) == 2) {
        uVar10 = 2;
      }
      else {
        uVar10 = 10;
      }
      puVar6[0x58] = uVar10;
      if (((*(int *)(param_2 + 0x24) == 0x1234) || (*(int *)(param_2 + 0x24) == 0x5678)) ||
         (uVar19 == 2)) {
        uVar10 = *(undefined4 *)(param_2 + 0x1c);
        puVar6[0x54] = uVar10;
        puVar6[0x55] = uVar10;
      }
      else {
        uVar10 = func_0x081b82f4(8);
        puVar6[0x55] = uVar10;
        uVar10 = func_0x081b82f4(8);
        puVar6[0x54] = uVar10;
      }
      *(undefined1 *)((int)puVar6 + 0x19b) = 0;
      if (param_2[0x20] == '\x03') {
        uVar15 = 4;
      }
      else {
        uVar15 = 0;
      }
      *(undefined1 *)((int)puVar6 + 0x25) = uVar15;
      *(short *)(puVar6 + 0x57) = (short)((((uint)puVar6[0x54] / 1000) * puVar6[6]) / 1000);
      iVar9 = func_0x08223b14(puVar6[3]);
      if (iVar9 != 0) {
        uVar10 = func_0x08223b14(puVar6[3]);
        puVar6[0x54] = uVar10;
      }
      if (*(int *)(param_2 + 0x24) == 2) {
        puVar6[3] = 0xc;
        *(undefined1 *)((int)puVar6 + 0x25) = 1;
        iVar9 = func_0x08223340();
        if (iVar9 == 2) {
          iVar9 = func_0x081fd47c();
          if (iVar9 == 0x20) {
            uVar10 = 1;
          }
          else {
            uVar10 = 2;
          }
        }
        else {
          uVar10 = func_0x08223340();
        }
        uVar11 = _DAT_08226868;
        uVar1 = *_DAT_08226864;
        puVar6[0x10] = uVar10;
        *(undefined2 *)(puVar6 + 0xf) = uVar1;
        func_0x082ee038(_DAT_0822685c,uVar11,2,uVar10,uVar1);
        uVar10 = func_0x081b82f4(6);
        puVar6[0x55] = uVar10;
        uVar7 = func_0x081b82f4(6);
        puVar6[0x54] = uVar7;
        *(short *)(puVar6 + 0x57) = (short)((puVar6[6] * (uVar7 / 1000)) / 1000);
        iVar9 = func_0x08223b14(puVar6[3]);
        if (iVar9 != 0) {
          uVar10 = func_0x08223b14(puVar6[3]);
          puVar6[0x54] = uVar10;
        }
      }
      uVar11 = _DAT_0822686c;
      uVar10 = _DAT_0822685c;
      *(undefined1 *)((int)puVar6 + 0x19a) = 6;
      *(undefined1 *)((int)puVar6 + 0x1e5) = 1;
      puVar6[0x59] = 1;
      puVar6[0x75] = 1;
      func_0x082ee038(uVar10,uVar11,1,1);
      func_0x082ee038(_DAT_0822685c,_DAT_08226870,0);
      func_0x0821ec40(0xc,puVar6,1);
      uVar10 = func_0x081ba41c(puVar6,0x1e8,10);
      if (uVar19 == 1) {
        uVar11 = 3;
LAB_08226710:
        func_0x081ba188(0x220,uVar11,uVar10,1);
      }
      else {
        if (uVar19 == 2) {
          uVar11 = 4;
          goto LAB_08226710;
        }
        if (uVar19 == 3) {
          uVar11 = 0x105;
          goto LAB_08226710;
        }
        if (uVar19 == 4) {
          uVar11 = 5;
          goto LAB_08226710;
        }
      }
      func_0x082ee4a8(puVar6);
      if (puVar18 != (undefined1 *)0x0) {
        *puVar18 = 1;
        *(undefined4 *)(puVar18 + 0x1c) = param_1;
      }
      *piVar4 = (int)puVar18;
      *_DAT_08226874 = 1;
    }
    piVar4 = _DAT_08226878;
    if (*param_2 != '\0') {
      if (*_DAT_08226878 == 0) {
        puVar18 = (undefined1 *)func_0x082ee408(0x10c);
        if (puVar18 == (undefined1 *)0x0) goto LAB_08226390;
        func_0x082528d0(puVar18,0,0x10c);
        uVar10 = *(undefined4 *)(param_2 + 4);
        uVar11 = *(undefined4 *)(param_2 + 8);
        uVar16 = *(undefined4 *)(param_2 + 0xc);
        *(undefined4 *)(puVar18 + 0xb4) = *(undefined4 *)param_2;
        *(undefined4 *)(puVar18 + 0xb8) = uVar10;
        *(undefined4 *)(puVar18 + 0xbc) = uVar11;
        *(undefined4 *)(puVar18 + 0xc0) = uVar16;
        uVar10 = *(undefined4 *)(param_2 + 0x14);
        uVar11 = *(undefined4 *)(param_2 + 0x18);
        uVar16 = *(undefined4 *)(param_2 + 0x1c);
        *(undefined4 *)(puVar18 + 0xc4) = *(undefined4 *)(param_2 + 0x10);
        *(undefined4 *)(puVar18 + 200) = uVar10;
        *(undefined4 *)(puVar18 + 0xcc) = uVar11;
        *(undefined4 *)(puVar18 + 0xd0) = uVar16;
        uVar10 = *(undefined4 *)(param_2 + 0x24);
        *(undefined4 *)(puVar18 + 0xd4) = *(undefined4 *)(param_2 + 0x20);
        *(undefined4 *)(puVar18 + 0xd8) = uVar10;
        puVar18[0xb4] = *param_2;
        *(undefined4 *)(puVar18 + 0x68) = _DAT_0822687c;
        *(undefined4 *)(puVar18 + 0x70) = _DAT_08226880;
        *(undefined4 *)(puVar18 + 0x9c) = _DAT_08226884;
      }
      iVar9 = func_0x08225f18(param_2 + 4);
      if (iVar9 == -0x1b01) {
        func_0x082ee038(_DAT_0822685c,_DAT_08226888,0);
        if (*piVar4 == 0) {
          func_0x082ee4a8(puVar18);
          return (undefined1 *)0x0;
        }
        goto LAB_08226390;
      }
      if (puVar18 != (undefined1 *)0x0) {
        *puVar18 = 1;
        *(undefined4 *)(puVar18 + 0x1c) = param_1;
      }
      *piVar4 = (int)puVar18;
    }
    func_0x082ee038(_DAT_0822685c,_DAT_0822688c,0);
  }
  return puVar18;
}


/* input 08229876 : no PUSH {..,LR} found within 0x400 bytes */

/* input 08229fd2 function entry 08229f00 (created) */

/* WARNING: Possible PIC construction at 0x08229fae: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x08229fb2) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08229f00(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  uint uVar4;
  
  puVar2 = (undefined4 *)func_0x082ee408(0x1e8);
  func_0x082528d0(puVar2,0,0x1e8);
  func_0x082ee038(_DAT_08229ff8,_DAT_08229ff4,0);
  *puVar2 = 0xd;
  puVar2[1] = 0;
  puVar2[5] = 0x600;
  puVar2[0x5a] = 4;
  puVar2[0x58] = 6;
  puVar1 = _DAT_08229ffc;
  puVar2[0x54] = 48000;
  puVar2[0x55] = 48000;
  *puVar1 = 48000;
  uVar4 = 1;
  *(undefined2 *)((int)puVar2 + 0x19a) = 0x804;
  *(undefined2 *)(puVar2 + 0x57) = 0x180;
  puVar2[3] = 0x60;
  *(undefined1 *)((int)puVar2 + 0x1e5) = 1;
  puVar2[0x75] = 1;
  func_0x081b9084(0,puVar2 + 0x3f);
  func_0x0821ec40(0x60,puVar2,1);
  if (puVar2[0x3f] != 0x30000) {
    uVar4 = (uint)(puVar2[0x40] == 0x30000);
  }
  puVar2[0x53] = uVar4;
  uVar3 = func_0x081ba41c(puVar2,0x1e8,0xe);
  func_0x081ba188(0x260,0x709,uVar3,1);
                    /* WARNING: Could not recover jumptable at 0x082ee4b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_082ee4b4)(puVar2);
  return;
}


/* input 0822f2a8 function entry 0822f0c6 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0822f0c6(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined1 param_4)

{
  byte bVar1;
  undefined1 *puVar2;
  byte *pbVar3;
  undefined1 *puVar4;
  byte bVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  byte *pbVar13;
  byte bStack_24;
  byte bStack_23;
  byte bStack_1c;
  byte bStack_1b;
  byte bStack_1a;
  
  puVar2 = _DAT_0822f35c;
  *_DAT_0822f35c = param_4;
  switch(param_1) {
  case 0:
    func_0x082ee038(uRam0822f360,uRam0822f364,0);
    uVar6 = 0;
    goto code_r0x0822f0f2;
  case 1:
    func_0x082ee038(uRam0822f360,uRam0822f368,0);
    uVar6 = 1;
code_r0x0822f0f2:
    func_0x0822edd4(uVar6);
    break;
  case 2:
    iVar11 = func_0x0822ebac(0,&bStack_24,0xc);
    pbVar3 = pbRam0822f36c;
    if (iVar11 == 0) break;
    uVar9 = (uint)bStack_1c;
    bVar5 = pbRam0822f36c[8];
    if (bVar5 != uVar9) {
      bVar1 = bVar5 ^ bStack_1c;
      if ((bVar1 & 0xe0) != 0) {
        func_0x082ee038(uRam0822f360,uRam0822f370,2,bVar5 >> 5,bStack_1c >> 5);
      }
      if ((bVar1 & 0x18) != 0) {
        switch((uVar9 & 0x1f) >> 3) {
        case 0:
          uVar6 = uRam0822f374;
          break;
        case 1:
          uVar6 = uRam0822f398;
          break;
        case 2:
          uVar6 = uRam0822f39c;
          break;
        case 3:
          uVar6 = uRam0822f3a0;
          break;
        default:
          goto code_r0x0822f164;
        }
        func_0x082ee038(uRam0822f360,uVar6,0);
      }
code_r0x0822f164:
      if ((int)((uint)bVar1 << 0x1d) < 0) {
        func_0x082ee038(uRam0822f360,uRam0822f378,1,(uVar9 & 7) >> 2);
      }
    }
    bVar5 = bStack_1b;
    uVar9 = (uint)bStack_1b;
    if (pbVar3[9] != uVar9) {
      bVar1 = pbVar3[9] ^ bStack_1b;
      uVar12 = (uint)bVar1;
      if (((int)(uVar12 << 0x18) < 0) && ((int)(uVar9 << 0x18) < 0)) {
        func_0x082ee038(uRam0822f360,uRam0822f37c,0);
      }
      if (((int)(uVar12 << 0x19) < 0) && ((int)(uVar9 << 0x19) < 0)) {
        func_0x082ee038(uRam0822f360,uRam0822f380,0);
      }
      uVar10 = uVar9 & 0x30;
      if ((((bVar5 & 0x30) != 0) && ((bVar1 & 0x30) != 0)) &&
         ((uVar6 = uRam0822f384, uVar10 == 0x10 ||
          ((uVar6 = uRam0822f3a4, uVar10 == 0x20 || (uVar6 = uRam0822f3a8, uVar10 == 0x30)))))) {
        func_0x082ee038(uRam0822f360,uVar6,0);
      }
      if (((int)(uVar9 << 0x1c) < 0) && ((int)(uVar12 << 0x1c) < 0)) {
        func_0x082ee038(uRam0822f360,uRam0822f388,0);
      }
      if (((bVar5 & 7) != 0) && ((bVar1 & 7) != 0)) {
        func_0x082ee038(uRam0822f360,uRam0822f38c,1,uVar9 & 7);
      }
    }
    uVar9 = (uint)bStack_1a;
    if (pbVar3[10] != uVar9) {
      func_0x082ee038(uRam0822f360,uRam0822f390,7,bStack_1a >> 7,(uVar9 & 0x7f) >> 6,
                      (uVar9 & 0x3f) >> 5,(uVar9 & 0xf) >> 3,(uVar9 & 7) >> 2,(uint)pbVar3[10],uVar9
                     );
    }
    bVar5 = bStack_24;
    uVar6 = uRam0822f394;
    if (-1 < (char)bStack_1b) {
      if (((*pbVar3 ^ bStack_24) & 0x1f) != 0) {
        uVar6 = func_0x0822e9d0(*pbVar3 & 0x1f);
        uVar7 = func_0x0822e9d0(bVar5 & 0x1f);
        func_0x082ee038(uRam0822f360,uRam0822f3ac,2,uVar6,uVar7);
        bVar5 = func_0x0822eb50();
        bStack_24 = bStack_24 & 0xe0 | bVar5 & 0x1f;
        func_0x0822ec6c(0,bStack_24);
      }
      bStack_23 = bStack_23 | 0x40;
      func_0x0822ec6c(1);
      iVar11 = func_0x0822ea00(pbRam0822f36c);
      iVar8 = func_0x0822ea00(&bStack_24);
      func_0x082ee988(pbRam0822f36c,&bStack_24,0xc);
      if (iVar11 != iVar8) {
        func_0x0822f92c();
      }
      break;
    }
    goto code_r0x0822f226;
  case 3:
    uVar6 = uRam0822f3b0;
code_r0x0822f226:
    func_0x082ee038(uRam0822f360,uVar6,0);
    func_0x0822eccc();
    break;
  case 4:
    func_0x082ee038(uRam0822f360,uRam0822f3b8,1,*puRam0822f3b4);
    puVar4 = puRam0822f3bc;
    pbVar3 = pbRam0822f36c;
    bVar5 = pbRam0822f36c[4] & 7 | 0x78;
    pbRam0822f36c[4] = bVar5;
    *puVar4 = 0xf;
    func_0x0822ec6c(4,bVar5);
    bVar5 = func_0x0822eae8();
    bVar5 = pbVar3[2] & 0xc0 | bVar5 & 0x3f;
    pbVar3[2] = bVar5;
    func_0x0822ec6c(2,bVar5);
    break;
  case 6:
    func_0x082ee038(uRam0822f360,uRam0822f3c0,0);
    *puRam0822f3c4 = 0xff;
    func_0x0822ec0c();
    pbVar3 = pbRam0822f36c;
    pbVar13 = pbRam0822f3c8;
    for (iVar11 = 0; iVar11 != 8; iVar11 = iVar11 + 1) {
      func_0x0822ec6c((uint)*pbVar13,pbVar3[*pbVar13]);
      pbVar13 = pbVar13 + 1;
    }
    func_0x0822ebac(8,uRam0822f3cc,4);
    func_0x082ee038(uRam0822f360,uRam0822f3d0,0);
  }
  *puVar2 = 0;
  return;
}


/* input 0823c75a function entry 0823c690 (created) */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0823c690(undefined4 param_1,undefined4 param_2,ushort *param_3)

{
  char cVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined1 uStack_23;
  undefined1 uStack_22;
  byte bStack_21;
  uint uStack_20;
  undefined4 uStack_1c;
  undefined1 auStack_1b [3];
  undefined4 uStack_18;
  undefined2 uStack_14;
  
  if (param_3 == (ushort *)0x0) {
    return 0;
  }
  uVar7 = (uint)*param_3;
  func_0x0823e9a8(&uStack_23,&uStack_22,&uStack_20,param_2);
  if (1 < uVar7 - 10) {
    return 0;
  }
  uStack_18 = func_0x0823c808();
  if (uStack_18 != 0) {
    func_0x0823c78c(0,uVar7 == 10,uStack_20);
    return 1;
  }
  uStack_1c = 2;
  uStack_14 = 3;
  bStack_21 = 2;
  iVar4 = func_0x0823c1e8(&bStack_21,auStack_1b);
  if (iVar4 == 0) {
    return 0;
  }
  if (bStack_21 == 1) {
    uStack_18._3_1_ = 2;
  }
  else {
    if (bStack_21 != 2) {
      return 0;
    }
    uStack_18._3_1_ = 3;
  }
  bVar3 = func_0x08208f78(auStack_1b,uStack_18._3_1_);
  uVar6 = (uint)bVar3;
  uVar5 = (uint)bStack_21;
  uVar8 = uVar6;
  uVar9 = uVar7;
  uVar10 = uStack_20;
  func_0x082ee038(_DAT_0823c780,_DAT_0823c77c,5,0,uVar5,uVar6,uVar7,uStack_20);
  uVar2 = uStack_20;
  if (uVar7 == 10) {
    uVar7 = func_0x0821e5b0();
    if (uVar7 <= uVar2 + uVar6) {
      uVar7 = func_0x0821e5b0();
      goto LAB_0823c756;
    }
    cVar1 = (char)uStack_20;
  }
  else {
    if (uVar6 <= uStack_20) {
      uVar7 = 0;
      goto LAB_0823c756;
    }
    cVar1 = -(char)uStack_20;
  }
  uVar7 = (uint)(byte)(bVar3 + cVar1);
LAB_0823c756:
  uStack_14 = CONCAT11((char)uVar7,(undefined1)uStack_14);
  func_0x08207c78(_DAT_0823c784,&stack0xffffffe4);
  func_0x082ee038(_DAT_0823c780,_DAT_0823c788,1,uVar7,uVar5,uVar8,uVar9,uVar10);
  return 1;
}


/* input 08247018 function entry 08246e98 (created) */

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


/* input 082474d0 function entry 0824716c (created) */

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


/* input 08247518 function entry 0824716c (created) */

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


/* input 082475c2 : no PUSH {..,LR} found within 0x400 bytes */

/* input 082476aa : no PUSH {..,LR} found within 0x400 bytes */

/* input 082476d8 : no PUSH {..,LR} found within 0x400 bytes */

/* input 082478be function entry 08247800 (created) */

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


/* input 08247f6a function entry 08247e8c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08247e8c(int *param_1,uint param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 uVar4;
  char cVar5;
  ushort uVar6;
  undefined2 uVar7;
  ushort uVar8;
  int *piStack_18;
  uint uStack_14;
  
  if ((undefined2 *)param_1[2] != (undefined2 *)0x0) {
    *(undefined2 *)param_1[2] = 0;
  }
  if ((param_1[1] != 0) && (*(int *)(param_1[1] + 4) != 0)) {
    piStack_18 = param_1;
    uStack_14 = param_2;
    iVar2 = func_0x08234f00();
    piStack_18 = (int *)0x0;
    uStack_14 = uStack_14 & 0xffff0000;
    **(undefined1 **)(param_1[1] + 4) = 2;
    *(undefined1 *)(*(int *)(param_1[1] + 4) + 1) = 1;
    if (iVar2 == 0) {
      uVar4 = 4;
    }
    else {
      uVar4 = 6;
    }
    *(undefined1 *)(*(int *)(param_1[1] + 4) + 2) = uVar4;
    puVar3 = _DAT_08248018;
    if (*_DAT_08248014 != '\0') {
      *(undefined1 *)(*(int *)(param_1[1] + 4) + 3) = 7;
      *(undefined1 *)(*(int *)(param_1[1] + 4) + 4) = 0x2e;
      func_0x081e4d28(&piStack_18);
      func_0x082ee988(*(int *)(param_1[1] + 4) + 5,&piStack_18,6);
      uVar1 = _DAT_0824801c;
      *(undefined1 *)(*(int *)(param_1[1] + 4) + 0xb) = 0x11;
      *(undefined1 *)(*(int *)(param_1[1] + 4) + 0xc) = 0x21;
      func_0x082ee988(*(int *)(param_1[1] + 4) + 0xd,uVar1,0x10);
      uVar4 = *puVar3;
      *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x1d) = 5;
      *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x1e) = 0xff;
      *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x1f) = 0x94;
      *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x20) = 0;
      *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x21) = 0xff;
      *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x22) = uVar4;
      if (*_DAT_08248020 == '\0') {
        uVar7 = 0x23;
      }
      else {
        *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x23) = 5;
        *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x24) = 0xff;
        *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x25) = 0x94;
        *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x26) = 0;
        *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x27) = 0xff;
        *(undefined1 *)(*(int *)(param_1[1] + 4) + 0x28) = 3;
        uVar7 = 0x29;
      }
      *(undefined2 *)param_1[1] = uVar7;
    }
  }
  uVar6 = *_DAT_08248028;
  uVar8 = *_DAT_0824802c;
  if ((*(char *)(_DAT_08248024 + 4) == '\x02') || (*(char *)(_DAT_08248024 + 4) == '\x04')) {
    if (0x4f < uVar6) {
      uVar6 = 0x50;
    }
    if (0x4f < uVar8) {
      uVar8 = 0x50;
    }
  }
  puVar3 = (undefined1 *)*param_1;
  if (puVar3 != (undefined1 *)0x0) {
    puVar3[1] = 0;
    *puVar3 = 1;
    iVar2 = *param_1;
    *(char *)(iVar2 + 2) = (char)uVar6;
    *(char *)(iVar2 + 3) = (char)(uVar6 >> 8);
    *(undefined1 *)(iVar2 + 4) = 0;
    iVar2 = *param_1;
    *(char *)(iVar2 + 5) = (char)uVar8;
    *(char *)(iVar2 + 6) = (char)(uVar8 >> 8);
    *(undefined1 *)(iVar2 + 7) = 0;
    *(undefined1 *)(*param_1 + 8) = 7;
    *(undefined1 *)(*param_1 + 9) = 1;
    *(undefined1 *)(*param_1 + 0x11) = 0;
    *(undefined1 *)(*param_1 + 0x12) = 0x7f;
    *(undefined1 *)(*param_1 + 0x13) = 1;
    *(undefined1 *)(*param_1 + 0x15) = 1;
  }
  if (*param_1 != 0) {
    cVar5 = *_DAT_08248030;
    if (cVar5 == '\x01') {
      cVar5 = '\0';
    }
    else if (cVar5 != '\x03') {
      if (cVar5 != '\x02') {
        return 0;
      }
      cVar5 = '\x03';
    }
    *(char *)(*param_1 + 0x11) = cVar5;
  }
  return 0;
}


/* input 08249e98 function entry 08249e34 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08249e34(undefined4 *param_1,int param_2)

{
  byte *pbVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  undefined1 uStack_18;
  undefined1 uStack_17;
  undefined1 uStack_16;
  undefined1 uStack_15;
  undefined1 uStack_14;
  undefined1 uStack_13;
  undefined1 uStack_12;
  
  pbVar1 = _DAT_08249f40;
  *(undefined4 *)_DAT_08249f40 = *param_1;
  uVar4 = (uint)pbVar1[3];
  *(undefined2 *)(pbVar1 + 4) = *(undefined2 *)(param_1 + 1);
  uVar8 = (uint)*(byte *)((int)param_1 + 6);
  uVar5 = (uint)pbVar1[2];
  pbVar1[6] = *(byte *)((int)param_1 + 6);
  uVar6 = (uint)pbVar1[1];
  uVar7 = (uint)*pbVar1;
  uVar9 = (uint)pbVar1[5];
  func_0x082ee038(_DAT_08249f44,_DAT_08249f48,8,param_2,pbVar1[4],uVar9,uVar8,uVar7,uVar6,uVar5,
                  uVar4);
  uStack_18 = *(undefined1 *)param_1;
  uStack_17 = *(undefined1 *)((int)param_1 + 1);
  uStack_16 = *(undefined1 *)((int)param_1 + 2);
  uStack_15 = *(undefined1 *)((int)param_1 + 3);
  uStack_14 = *(undefined1 *)(param_1 + 1);
  uStack_13 = *(undefined1 *)((int)param_1 + 5);
  uStack_12 = *(undefined1 *)((int)param_1 + 6);
  uVar2 = func_0x081c6324(0xf31b,&uStack_18,7);
  func_0x082ee038(_DAT_08249f44,_DAT_08249f4c,1,uVar2);
  if (pbVar1[4] == 0) {
    uVar10 = 0;
  }
  else {
    uVar10 = 0x100;
  }
  if (pbVar1[5] != 0) {
    uVar10 = uVar10 | 0x200;
  }
  if (pbVar1[6] != 0) {
    uVar10 = uVar10 | 0x400;
  }
  if (*pbVar1 == 100) {
    uVar10 = uVar10 | 4;
  }
  else if (*pbVar1 == 0) {
    uVar10 = uVar10 | 8;
  }
  if (pbVar1[1] == 100) {
    uVar10 = uVar10 | 1;
  }
  else if (pbVar1[1] == 0) {
    uVar10 = uVar10 | 2;
  }
  if (pbVar1[2] == 100) {
    uVar10 = uVar10 | 0x40;
  }
  else if (pbVar1[2] == 0) {
    uVar10 = uVar10 | 0x80;
  }
  if (pbVar1[3] == 100) {
    uVar10 = uVar10 | 0x10;
  }
  else if (pbVar1[3] == 0) {
    uVar10 = uVar10 | 0x20;
  }
  uVar11 = param_2 - 1U & 0xff;
  if (uVar11 < 0xe) {
    uVar3 = *(undefined1 *)(_DAT_08249f50 + uVar11);
  }
  else {
    uVar3 = 0;
  }
  func_0x082ee038(_DAT_08249f44,_DAT_08249f54,2,uVar10,uVar3,uVar9,uVar8,uVar7,uVar6,uVar5,uVar4);
  return;
}


/* input 0824e3ac function entry 0824e2bc (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0824e2bc(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  undefined1 uStack_129;
  undefined4 uStack_128;
  undefined4 uStack_124;
  undefined4 uStack_120;
  ushort uStack_11c;
  undefined1 auStack_118 [128];
  undefined1 auStack_98 [132];
  
  func_0x082ee988(auStack_118,_DAT_0824e424,0x80);
  func_0x082ee988(auStack_98,_DAT_0824e428,0x80);
  func_0x0826f678(0);
  func_0x0826da64(auStack_118,auStack_98);
  uStack_129 = 1;
  uStack_128 = 1;
  uVar1 = func_0x081c62f8(0xf204,&uStack_129,&uStack_128);
  func_0x082ee038(_DAT_0824e430,_DAT_0824e42c,2,uVar1,uStack_129);
  func_0x0820f1dc(uStack_129);
  func_0x0824e17c();
  func_0x08215d14();
  uStack_120 = 0;
  uStack_11c = 0;
  uVar1 = func_0x08215ff0();
  iVar2 = func_0x082ea724(uVar1,&uStack_120,6);
  if (iVar2 == 0) {
    func_0x082ee038(_DAT_0824e430,_DAT_0824e434,0);
    iVar2 = func_0x081b7da0();
    if (iVar2 != 0) {
      func_0x082ee038(_DAT_0824e430,_DAT_0824e438,0);
    }
    iVar2 = _DAT_0824e43c;
    uVar1 = _DAT_0824e430;
    cVar4 = '\x1f';
    iVar5 = _DAT_0824e43c + 0x3f;
    while( true ) {
      cVar4 = cVar4 + -1;
      if (cVar4 == '\0') break;
      iVar3 = func_0x081b7df4(&uStack_124);
      if (iVar3 != 0) {
        func_0x082ee038(uVar1,iVar2,0);
      }
      func_0x082ee038(uVar1,iVar5,1,uStack_124);
    }
    iVar2 = func_0x081b7df4(&uStack_124);
    if (iVar2 != 0) {
      func_0x082ee038(_DAT_0824e430,_DAT_0824e440,0);
    }
    func_0x082ee038(_DAT_0824e430,_DAT_0824e444,1,uStack_124);
    uStack_120 = uStack_124;
    iVar2 = func_0x081b7df4(&uStack_124);
    if (iVar2 != 0) {
      func_0x082ee038(_DAT_0824e430,_DAT_0824e448,0);
    }
    func_0x082ee038(_DAT_0824e430,_DAT_0824e44c,1,uStack_124);
    uStack_11c = (ushort)uStack_124 & 0xcfff;
    func_0x081b7dd4();
    func_0x08215f74(&uStack_120);
  }
  else {
    func_0x082ee038(_DAT_0824e430,_DAT_0824e464,0);
  }
  func_0x081fce7c(0,0x200,_DAT_0824e450);
  func_0x081fce7c(1,0,_DAT_0824e454);
  func_0x081fce7c(0xc,0,_DAT_0824e458);
  func_0x081fce7c(0xe,0,_DAT_0824e45c);
  func_0x081fce7c(4,0,_DAT_0824e460);
  func_0x0825d534(1);
  return;
}


/* input 0825a680 function entry 0825a438 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_0825a438(char *param_1)

{
  undefined2 uVar1;
  uint *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  char *pcVar9;
  ushort *puVar10;
  uint uVar11;
  uint uVar12;
  bool bVar13;
  bool bVar14;
  uint uStack_34;
  undefined4 uStack_30;
  undefined2 uStack_2c;
  undefined1 uStack_2a;
  byte bStack_28;
  undefined1 uStack_27;
  undefined1 uStack_26;
  undefined1 uStack_25;
  undefined1 uStack_24;
  undefined1 uStack_23;
  undefined1 uStack_22;
  
  func_0x081fbe04(_DAT_0825a6f8,_DAT_0825a6f4,0);
  if (param_1 == (char *)0x0) {
    func_0x081fc2f0(0,_DAT_0825a6fc + 0x46,_DAT_0825a6fc,0x7e1);
  }
  if (*param_1 != '\x04') {
    func_0x081fc2f0(0,_DAT_0825a700 + 0x46,_DAT_0825a700,0x7e2);
  }
  uVar11 = (uint)(byte)param_1[1];
  uStack_34 = 0;
  iVar3 = func_0x08258e2e();
  if (((iVar3 != 0) || (iVar3 = func_0x08263db4(), iVar3 != 0)) &&
     (iVar3 = func_0x0825b268(), iVar3 == 0)) {
    iVar3 = func_0x0825b118(uVar11,param_1);
    if (iVar3 == 0) {
      func_0x081fbe04(_DAT_0825a6f8,_DAT_0825a704,2,uVar11,*(undefined2 *)(param_1 + 4));
      func_0x0825b288(1);
      func_0x0825b1dc();
    }
    else {
      iVar3 = func_0x0825b1be(uVar11,param_1);
      if (iVar3 == 0) {
        func_0x0826de98(_DAT_0825a70c,param_1 + -0x13,0);
        return _DAT_0825a710;
      }
    }
  }
  iVar3 = _DAT_0825a730;
  puVar2 = _DAT_0825a708;
  bVar13 = (*_DAT_0825a708 & 0xfffffffd) == 0;
  if ((*_DAT_0825a708 == 2) && (uVar11 == 0xe)) {
    bVar13 = *(short *)(param_1 + 4) != 0xc03;
  }
  else if (uVar11 == 0xe4) {
    uStack_30 = *_DAT_0825a714;
    uStack_2c = *(undefined2 *)(_DAT_0825a714 + 1);
    uStack_2a = *(undefined1 *)((int)_DAT_0825a714 + 6);
    uVar4 = *(undefined4 *)((int)_DAT_0825a714 + 7);
    uStack_22 = *(undefined1 *)((int)_DAT_0825a714 + 0xd);
    bStack_28 = (byte)uVar4;
    uStack_27 = (undefined1)((uint)uVar4 >> 8);
    uStack_26 = (undefined1)((uint)uVar4 >> 0x10);
    uStack_25 = (undefined1)((uint)uVar4 >> 0x18);
    uStack_24 = (undefined1)*(undefined2 *)((int)_DAT_0825a714 + 0xb);
    uStack_23 = (undefined1)((ushort)*(undefined2 *)((int)_DAT_0825a714 + 0xb) >> 8);
    iVar3 = func_0x0826f66c(param_1 + 2,&uStack_30,7);
    if (iVar3 != 0) {
      iVar3 = func_0x0826f66c(param_1 + 2,&bStack_28,bStack_28 + 1);
      uVar4 = _DAT_0825a944;
      if (iVar3 == 0) {
        func_0x081fbe04(_DAT_0825a910,_DAT_0825a92c,0);
        iVar3 = func_0x0826eb24(_DAT_0825a930);
        if (iVar3 != 0) {
          func_0x081fbe30(_DAT_0825a910,_DAT_0825a934,0);
        }
        iVar3 = func_0x0826eb24(_DAT_0825a938);
        if (iVar3 != 0) {
          func_0x081fbe30(_DAT_0825a910,_DAT_0825a93c,0);
        }
        *_DAT_0825a940 = 0;
        func_0x082807ea();
        return 0;
      }
LAB_0825a7b8:
      func_0x081fbe04(_DAT_0825a910,uVar4,0);
      return 0;
    }
    func_0x081fbe04(_DAT_0825a6f8,_DAT_0825a718,0);
    iVar3 = func_0x0826eb24(_DAT_0825a71c);
    if (iVar3 != 0) {
      func_0x081fbe30(_DAT_0825a6f8,_DAT_0825a720,0);
    }
    iVar3 = func_0x082807d2();
    uVar4 = _DAT_0825a928;
    if (iVar3 == 0) goto LAB_0825a7b8;
    iVar3 = func_0x082807dc();
    if (iVar3 == 0) {
      func_0x082807e4();
      return 0;
    }
    goto LAB_0825a68c;
  }
  if (uVar11 < 0xe5) {
    if (uVar11 == 0xf) {
      uStack_34 = uStack_34 | *(ushort *)(param_1 + 5);
      *(undefined2 *)(_DAT_0825a730 + 4) = 1;
      if (*(short *)(iVar3 + 0xe) == 1) {
        func_0x081fbe04(_DAT_0825a6f8,_DAT_0825a750,0);
        func_0x0826f1d4();
      }
      *(undefined2 *)(iVar3 + 0xe) = 0;
    }
    else {
      if (0xf < uVar11) {
        if (uVar11 == 0x11) {
          func_0x08262468(*(undefined2 *)(param_1 + 3));
          func_0x08267c80();
          return 0;
        }
        bVar14 = uVar11 == 0x3e;
        goto LAB_0825a58e;
      }
      if (uVar11 != 0xe) goto LAB_0825a4ea;
      uVar12 = (uint)*(ushort *)(param_1 + 4);
      uStack_34 = uStack_34 | uVar12;
      *(undefined2 *)(_DAT_0825a730 + 4) = 1;
      if (*(short *)(iVar3 + 0xe) == 1) {
        func_0x081fbe04(_DAT_0825a6f8,_DAT_0825a734,0);
        func_0x0826f1d4();
      }
      *(undefined2 *)(iVar3 + 0xe) = 0;
      if (uVar12 == 0xfcc0) {
        uVar4 = func_0x082807d8();
        uVar5 = func_0x082807d2();
        uVar6 = func_0x082807dc();
        func_0x081fbe04(_DAT_0825a6f8,_DAT_0825a738,3,uVar4,uVar5,uVar6);
        iVar3 = func_0x0826eb24(_DAT_0825a73c);
        uVar4 = _DAT_0825a744;
        if (iVar3 != 0) {
          uVar4 = _DAT_0825a740;
        }
        func_0x081fbe04(_DAT_0825a6f8,uVar4,0);
        iVar3 = func_0x082807d2();
        uVar4 = _DAT_0825a748;
        if (iVar3 != 0) {
          iVar3 = func_0x082807dc();
          if (iVar3 == 0) {
            func_0x082807e4();
            return 0;
          }
          bStack_28 = 0xc1;
          uStack_27 = 0xfc;
          uStack_26 = 0;
          uStack_25 = 0;
          uStack_24 = 0;
          uStack_23 = 0;
          uStack_22 = 0;
          func_0x082593d8(&bStack_28,0,0);
LAB_0825a68c:
          func_0x082807e6();
          return 0;
        }
LAB_0825a6a0:
        func_0x081fbe04(_DAT_0825a6f8,uVar4,0);
        return 0;
      }
      uVar4 = _DAT_0825a74c;
      if (uVar12 == 0xfcc1) goto LAB_0825a6a0;
    }
    uVar12 = 0xc000000;
  }
  else {
    if (uVar11 == 0xf5) {
      uStack_22 = 0x41;
      bStack_28 = 0;
      uStack_27 = 0;
      uStack_26 = 0;
      uStack_25 = 0;
      uStack_24 = 0;
      uStack_23 = 0;
      func_0x0826f5fc(&bStack_28,_DAT_0825a948,6);
      func_0x08280c2c();
      return 0;
    }
    if (uVar11 < 0xf6) {
      if (uVar11 == 0xef) {
        func_0x0825b294(param_1);
        uStack_34 = uStack_34 | 0xef;
        uVar12 = _DAT_0825a724;
        goto LAB_0825a5b8;
      }
    }
    else {
      if (uVar11 == 0xfe) {
        func_0x081fbe04(_DAT_0825a910,_DAT_0825a90c,1,param_1[2]);
        func_0x081fbe04(_DAT_0825a910,_DAT_0825a914,1,param_1[3]);
        func_0x081fbe04(_DAT_0825a910,_DAT_0825a918,1,param_1[4]);
        func_0x081fbe04(_DAT_0825a910,_DAT_0825a91c,1,param_1[5]);
        func_0x081fbe04(_DAT_0825a910,_DAT_0825a920,1,*(undefined2 *)(param_1 + 6));
        uVar5 = _DAT_0825a924;
        uVar4 = _DAT_0825a910;
        pcVar9 = param_1 + 7;
        while ((int)(pcVar9 + (-7 - (int)param_1)) < (int)(uint)(byte)param_1[2]) {
          pcVar9 = pcVar9 + 1;
          func_0x081fbe04(uVar4,uVar5,1,*pcVar9);
        }
        return 0;
      }
      bVar14 = uVar11 == 0xff;
LAB_0825a58e:
      if (bVar14) {
        uStack_34 = uStack_34 | (uint)(byte)param_1[3] << 8;
      }
    }
LAB_0825a4ea:
    uStack_34 = uStack_34 | uVar11;
    uVar12 = _DAT_0825a724;
  }
LAB_0825a5b8:
  uVar12 = uVar12 | uStack_34;
  if (bVar13) {
    func_0x081fbe5c(_DAT_0825a6f8,_DAT_0825a728,2,param_1,*puVar2);
    func_0x0826eb24(uVar12);
    iVar3 = _DAT_0825a72c;
  }
  else {
    iVar3 = func_0x0826eb80(uVar12,param_1);
    if (iVar3 == _DAT_0825a94c) {
      func_0x081fbe04(_DAT_0825a910,_DAT_0825a950,1,iVar3);
      iVar3 = 0x49;
      for (puVar10 = _DAT_0825a954; (iVar3 = iVar3 + -1, iVar3 != 0 && (*puVar10 != uStack_34));
          puVar10 = puVar10 + 4) {
      }
      if (puVar10 == _DAT_0825a958) {
        func_0x081fbe30(_DAT_0825a910,_DAT_0825a96c,1,uVar11);
        return _DAT_0825a72c;
      }
      if (*(int *)(puVar10 + 2) == 0) {
        func_0x081fc2f0(0,_DAT_0825a95c + 0x46,_DAT_0825a95c,0x8e0);
      }
      iVar3 = (**(code **)(puVar10 + 2))(0,uVar12,0,param_1);
    }
    else {
      iVar7 = func_0x0826defe(_DAT_0825a974,_DAT_0825a970,&uStack_34);
      if (iVar7 != 0) {
        uVar1 = *(undefined2 *)(iVar7 + 0xc);
        bStack_28 = (byte)uVar1;
        uStack_27 = (undefined1)((ushort)uVar1 >> 8);
        uStack_26 = *(undefined1 *)(iVar7 + 0xe);
        iVar8 = iVar7 + 0xf;
        uStack_25 = (undefined1)iVar8;
        uStack_24 = (undefined1)((uint)iVar8 >> 8);
        uStack_23 = (undefined1)((uint)iVar8 >> 0x10);
        uStack_22 = (undefined1)((uint)iVar8 >> 0x18);
        func_0x081fbe04(_DAT_0825a910,_DAT_0825a978,1,uVar1);
        func_0x082593d8(&bStack_28,*(undefined4 *)(iVar7 + 4),*(undefined4 *)(iVar7 + 8));
        func_0x0826e494(0,iVar7,_DAT_0825a97c,0x8f2);
      }
    }
    if (iVar3 == _DAT_0825a960) {
      func_0x081fbe30(_DAT_0825a910,_DAT_0825a964,0);
      func_0x0827fd9c();
      func_0x0826de98(*_DAT_0825a968 + 0x20,param_1 + -0x13,0);
      func_0x0827fddc();
    }
  }
  return iVar3;
}

