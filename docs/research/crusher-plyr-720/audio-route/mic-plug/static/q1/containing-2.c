/* Functions containing given addresses. */

/* input 0825c13e function entry 0825c0c8 (created) */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0825c0c8(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  short asStack_42 [2];
  undefined1 *puStack_3e;
  undefined2 uStack_38;
  undefined2 uStack_36;
  int iStack_34;
  undefined1 uStack_30;
  short sStack_2f;
  undefined1 uStack_2d;
  undefined1 uStack_2c;
  undefined1 uStack_2b;
  undefined1 uStack_2a;
  
  uVar3 = 0;
  if (*(int *)(param_1 + 0x39) == _DAT_0825c188) {
    asStack_42[0] = 0;
    func_0x0826f5fc(asStack_42,(param_3 - 1U & 0x3fc) + param_2 + -1,2);
    uStack_36 = *(undefined2 *)(param_1 + 4);
    uStack_38 = (undefined2)param_3;
    iStack_34 = param_2;
    if (asStack_42[0] != -1) {
      sStack_2f = asStack_42[0] + 1;
      puStack_3e = &uStack_30;
      uStack_2d = 0xff;
      uStack_2c = 0xff;
      iVar2 = param_1 + 0x41;
      uStack_2a = 0x28;
      uStack_30 = 6;
      uStack_2b = 0;
      iVar1 = func_0x0826edb0(iVar2);
      if (iVar1 == 0) {
        asStack_42[1] = 0x10;
      }
      else {
        iVar2 = param_1 + 0x4d;
        asStack_42[1] = 2;
      }
      func_0x0826f5fc(puStack_3e + 7,iVar2);
      func_0x0825ba84(*(undefined2 *)(param_1 + 4),asStack_42 + 1);
      uVar3 = 0x81;
    }
    uVar3 = func_0x081fcf24(_DAT_0825c188,uVar3,&uStack_38);
  }
  return uVar3;
}


/* input 0825d954 function entry 0825d84c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0825d84c(int param_1,undefined1 *param_2)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 *puVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined1 auStack_124 [4];
  undefined2 uStack_120;
  undefined2 *puStack_11c;
  undefined1 uStack_10b;
  undefined1 auStack_ec [5];
  undefined2 uStack_e7;
  undefined2 uStack_a8;
  undefined2 uStack_a6;
  undefined4 uStack_a4;
  undefined1 uStack_24;
  
  func_0x081fbe04(_DAT_0825d970,_DAT_0825d96c,2,param_1,*param_2);
  if (param_1 == 0) {
    func_0x081fc2f0(0,_DAT_0825d974 + 0x53,_DAT_0825d974,0x5d);
  }
  puVar3 = puRam0825d980;
  iVar6 = *(int *)(param_1 + 0xc);
  switch(*param_2) {
  case 1:
    if (param_1 == 0) {
      return 0;
    }
    func_0x0826651c(param_1,0);
    break;
  case 2:
    if (0x2a0 < *(ushort *)(param_1 + 0x1a)) {
      *(undefined2 *)(param_1 + 0x1a) = 0x2a0;
    }
    uStack_a8 = *(undefined2 *)(iVar6 + 0x16);
    uStack_a6 = *(undefined2 *)(param_1 + 0x1a);
    uStack_a4 = func_0x082665c4(param_1);
    func_0x081fcf24(uRam0825d978,*(undefined4 *)(param_2 + 4),&uStack_a8);
    *(ushort *)(param_1 + 0x24) = *(ushort *)(param_1 + 0x24) | 2;
    break;
  case 3:
    uStack_a8 = *(undefined2 *)(iVar6 + 0x16);
    uStack_a4 = func_0x082665c4(param_1);
    func_0x082528d0(iVar6 + 0x44,0,0x29);
    if ((int)((uint)*(ushort *)(param_1 + 0x24) << 0x1f) < 0) {
      func_0x0825d798(param_1);
    }
    func_0x081fcf24(uRam0825d97c,0,&uStack_a8);
    break;
  case 4:
    iVar5 = *(int *)(param_2 + 8);
    uVar1 = *(ushort *)(iVar5 + 6);
    uVar2 = *(ushort *)(iVar5 + 4);
    *puRam0825d980 = 1;
    func_0x082528d0(auStack_124,0,0x7c);
    func_0x082528d0(&uStack_a8,0,0x84);
    uStack_24 = 0x10;
    uStack_120 = *(undefined2 *)(iVar6 + 0x16);
    func_0x082ee988(auStack_ec,iVar6 + 0x44,0x29);
    uStack_e7 = *(undefined2 *)(param_1 + 0x1a);
    uStack_10b = 6;
    puStack_11c = &uStack_a8;
    uVar4 = func_0x0825b6d4(auStack_124,iVar5 + (uint)uVar1,(uint)uVar2 - (uint)uVar1 & 0xffff);
    *puVar3 = 0;
    return uVar4;
  }
  return 0;
}


/* input 0825df08 : no PUSH {..,LR} found within 0x400 bytes */

/* input 082857e2 function entry 082857c0 (created) */

/* WARNING: Removing unreachable block (ram,0x082baa32) */
/* WARNING: Removing unreachable block (ram,0x082baa36) */
/* WARNING: Removing unreachable block (ram,0x082baa94) */
/* WARNING: Removing unreachable block (ram,0x082baa4a) */
/* WARNING: Removing unreachable block (ram,0x082baa5a) */
/* WARNING: Removing unreachable block (ram,0x082baa5c) */
/* WARNING: Removing unreachable block (ram,0x082baa6a) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_082857c0(ushort *param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  
  func_0x0828391c(param_3,3,param_1,param_4,param_4);
  uVar3 = (uint)*param_1;
  *(undefined1 *)((int)param_1 + uVar3) = 0x1e;
  *(byte *)((int)param_1 + uVar3 + 0x25) =
       (byte)(((uint)**(byte **)(param_2 + 0x138) << 0x1d) >> 0x1f);
  bVar1 = **(byte **)(param_2 + 0x138);
  if ((bVar1 & 4) == 0) {
    *(undefined1 *)((int)param_1 + uVar3 + 0x26) = 1;
    *(byte *)((int)param_1 + uVar3 + 0x27) = bVar1 & 4;
    iVar2 = _DAT_08285834;
    *(undefined1 *)((int)param_1 + uVar3 + 2) = *(undefined1 *)(*(int *)(param_2 + 0x138) + 1);
    *(undefined1 *)((int)param_1 + uVar3 + 3) =
         *(undefined1 *)((uint)*(byte *)(*(int *)(param_2 + 0x138) + 1) * 0x54 + iVar2 + 0x65);
  }
  else {
    *(byte *)((int)param_1 + uVar3 + 4) = (*(byte **)(param_2 + 0x138))[2];
    *(undefined1 *)((int)param_1 + uVar3 + 0x26) = 0;
    *(undefined1 *)((int)param_1 + uVar3 + 0x27) = 0;
  }
  *(undefined1 *)((int)param_1 + (*param_1 - 4)) = 0;
  *(undefined1 *)((int)param_1 + (*param_1 - 3)) = 0;
  func_0x082ef5f8(1,param_1);
  return;
}


/* input 08292b60 function entry 08292934 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08292934(ushort *param_1)

{
  ushort uVar1;
  ushort *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  byte *pbVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  byte bVar10;
  int iVar11;
  undefined1 uVar12;
  uint uVar13;
  uint uVar14;
  
  uVar14 = (uint)*param_1;
  puVar2 = (ushort *)func_0x0829381a(0x2069);
  iVar8 = _DAT_08292c38;
  if (puVar2 == (ushort *)0x0) {
    return 1;
  }
  uVar1 = *puVar2;
  if (((int)((uint)*(byte *)(_DAT_08292c38 + 3) << 0x19) < 0) &&
     (iVar3 = func_0x08291cd4(*(undefined1 *)((int)param_1 + uVar14 + 0x10)), iVar3 != 0)) {
    if (((((*(char *)((int)param_1 + uVar14 + 3) == -1) ||
          (((*(char *)((int)param_1 + uVar14 + 4) == -1 ||
            (0x1e < *(byte *)((int)param_1 + uVar14 + 5) - 1)) ||
           (0xf < *(byte *)((int)param_1 + uVar14 + 8))))) ||
         (((0xc80 < *(ushort *)((int)param_1 + uVar14 + 9) ||
           (uVar13 = (uint)*(byte *)((int)param_1 + uVar14 + 0xb), 0x1f < uVar13)) ||
          (0xfff < *(ushort *)((int)param_1 + uVar14 + 0xc))))) ||
        ((0xfb < *(ushort *)((int)param_1 + uVar14 + 0xe) ||
         (1 < *(byte *)((int)param_1 + uVar14 + 0x11))))) ||
       (((1 < *(byte *)((int)param_1 + uVar14 + 0x12) ||
         (((uVar9 = (uint)*(byte *)((int)param_1 + uVar14 + 0x13), 7 < uVar9 ||
           (0xf < *(byte *)((int)param_1 + uVar14 + 0x14))) ||
          (bVar10 = *(byte *)((int)param_1 + uVar14 + 0x15), 0xf < bVar10)))) ||
        (((uVar13 - uVar9 * (uVar13 / uVar9) & 0xff) != 0 ||
         (1 < *(byte *)((int)param_1 + uVar14 + 0x16))))))) {
      uVar12 = 0x12;
      goto LAB_08292a38;
    }
    if (bVar10 < 4) {
      iVar3 = func_0x0829f748();
      if (iVar3 != 0) {
        uVar12 = 0xc;
        goto LAB_08292a38;
      }
      iVar3 = func_0x082b9ac4(*(undefined1 *)((int)param_1 + uVar14 + 5));
      if (((iVar3 == 0) || (iVar3 = func_0x0829f748(0xff), iVar3 == 0)) ||
         (iVar3 = func_0x08297e88(1), iVar3 == 0)) {
        uVar12 = 0xd;
        goto LAB_08292a38;
      }
      uVar13 = (uint)*(byte *)((int)param_1 + uVar14 + 0x10);
      if ((((int)(uVar13 << 0x1e) < 0) && (-1 < (int)((uint)*(byte *)(iVar8 + 1) << 0x1f))) ||
         (((int)(uVar13 << 0x1d) < 0 && (-1 < (int)((uint)*(byte *)(iVar8 + 1) << 0x1c)))))
      goto LAB_08292a1e;
      iVar3 = func_0x08297ca0(*(undefined1 *)((int)param_1 + uVar14 + 4));
      iVar8 = _DAT_08292c3c;
      if (((iVar3 == 0xff) ||
          (iVar11 = iVar3 * 0x54 + _DAT_08292c3c, (*(byte *)(iVar11 + 100) & 0xe) != 0xe)) ||
         (iVar11 = *(byte *)(iVar11 + 0x65) + 0x20,
         (int)((uint)*(byte *)(_DAT_08292c3c + iVar11 * 0x10 + 8) << 0x1d) < 0)) {
        uVar12 = 0x42;
        goto LAB_08292a38;
      }
      iVar4 = func_0x08293922(*(char *)((int)param_1 + uVar14 + 5) * '\x02' + '\x13',0x1b);
      if (iVar4 == 0) goto LAB_08292c08;
      iVar5 = func_0x08283900(0xff,2,0x40);
      if (iVar5 == 0) {
LAB_08292bf8:
        if (iVar4 != 0) {
          func_0x082edc88(iVar4);
        }
        if (iVar5 != 0) {
          func_0x082edc88(iVar5);
        }
LAB_08292c08:
        func_0x082edc88(puVar2);
        return 1;
      }
      if (*(char *)((int)param_1 + uVar14 + 0x16) != '\0') {
        iVar7 = func_0x082ef4b8(0x30,1);
        *(int *)(iVar8 + 0x460) = iVar7;
        if (iVar7 == 0) goto LAB_08292bf8;
      }
      pbVar6 = (byte *)func_0x0829f668();
      iVar8 = _DAT_08292c3c;
      iVar11 = _DAT_08292c3c + iVar11 * 0x10;
      *(byte *)(iVar11 + 8) = *(byte *)(iVar11 + 8) | 4;
      *(undefined1 *)(iVar11 + 10) = *(undefined1 *)((int)param_1 + uVar14 + 3);
      *pbVar6 = *pbVar6 | 2;
      pbVar6[4] = 2;
      bVar10 = *(byte *)((int)param_1 + uVar14 + 3);
      pbVar6[7] = (byte)iVar3;
      pbVar6[3] = bVar10;
      pbVar6[8] = *(byte *)(iVar3 * 0x54 + iVar8 + 0x65);
      pbVar6[5] = 0;
      pbVar6[0x1c] = *(byte *)((int)param_1 + uVar14 + 5);
      *(uint *)(pbVar6 + 0x44) = (uint)*(uint3 *)((int)param_1 + uVar14 + 6);
      *(undefined2 *)(pbVar6 + 0x2a) = *(undefined2 *)((int)param_1 + uVar14 + 9);
      pbVar6[0x25] = *(byte *)((int)param_1 + uVar14 + 0xb);
      *(undefined2 *)(pbVar6 + 0x2c) = *(undefined2 *)((int)param_1 + uVar14 + 0xc);
      *(undefined2 *)(pbVar6 + 0x2e) = *(undefined2 *)((int)param_1 + uVar14 + 0xe);
      if ((*(byte *)((int)param_1 + uVar14 + 0x10) & 2) == 0) {
        bVar10 = 1;
      }
      else {
        bVar10 = 2;
      }
      pbVar6[0x1d] = bVar10;
      pbVar6[0x1e] = *(byte *)((int)param_1 + uVar14 + 0x11);
      pbVar6[0x1f] = *(byte *)((int)param_1 + uVar14 + 0x12);
      pbVar6[0x20] = *(byte *)((int)param_1 + uVar14 + 0x13);
      pbVar6[0x21] = *(byte *)((int)param_1 + uVar14 + 0x14);
      pbVar6[0x23] = *(byte *)((int)param_1 + uVar14 + 0x15);
      bVar10 = *(byte *)((int)param_1 + uVar14 + 0x16);
      pbVar6[0x27] = bVar10;
      if (bVar10 != 0) {
        func_0x082ee988(pbVar6 + 0x58,(int)param_1 + uVar14 + 0x17,0x10);
      }
      *(int *)(pbVar6 + 0xc) = iVar4;
      for (uVar13 = 0; uVar13 < *(byte *)((int)param_1 + uVar14 + 5); uVar13 = uVar13 + 1 & 0xff) {
        iVar8 = func_0x082b9a2c();
        *(int *)(pbVar6 + uVar13 * 4 + 0x14) = iVar8;
        *(byte **)(iVar8 + 0x14) = pbVar6;
        *(char *)(*(int *)(pbVar6 + uVar13 * 4 + 0x14) + 0x18) = (char)(uVar13 + 1);
      }
      func_0x0829fa48(pbVar6);
      func_0x08285220(iVar5,pbVar6);
      uVar12 = 0;
      goto LAB_08292a38;
    }
  }
LAB_08292a1e:
  uVar12 = 0x11;
LAB_08292a38:
  *(undefined1 *)((int)puVar2 + uVar1 + 2) = uVar12;
  func_0x082edc88(param_1);
  func_0x08293670(puVar2);
  return 0;
}


/* input 0829fb2c function entry 0829fa48 (created) */

/* WARNING: Possible PIC construction at 0x0829fd0e: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x0829fd12) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0829fa48(byte *param_1)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  byte *pbVar4;
  undefined2 uVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  byte bVar9;
  uint uVar10;
  uint uVar12;
  byte *pbVar13;
  uint uVar14;
  int iVar15;
  byte *pbStack_34;
  uint uVar11;
  
  iVar3 = _DAT_0829fe08;
  iVar8 = _DAT_0829fdf0;
  uVar14 = 0;
  uVar12 = 0;
  pbVar13 = param_1 + 0x1c;
  iVar15 = _DAT_0829fe08 + 0x43;
  do {
    uVar14 = uVar14 + 1;
    if ((int)((uint)*param_1 << 0x1e) < 0) {
      param_1[0x24] = param_1[0x25] / param_1[0x20];
      iVar6 = func_0x0829f944(pbVar13);
      *(int *)(param_1 + 0x38) = iVar6 + 0x96;
    }
    else {
      if (*(uint *)(param_1 + 0x44) % 0x4e2 == 0) {
        pbVar4 = (byte *)(uVar12 + 0x456 + iVar8);
        do {
          pbStack_34 = pbVar4;
          if (7 < uVar12) goto LAB_0829fd66;
          iVar6 = func_0x082a1ddc((uint)*(ushort *)(param_1 + 0x32) * 1000,
                                  *(undefined4 *)(param_1 + 0x44),(uint)*pbStack_34 * 0x4e2,
                                  (uint)*pbStack_34 * 0xfa,param_1[0x1f]);
          uVar12 = uVar12 + 1 & 0xff;
          pbVar4 = pbStack_34 + 1;
        } while (iVar6 == 0);
        *(ushort *)(param_1 + 0x2a) = (ushort)*pbStack_34;
LAB_0829fd66:
        if (uVar12 == 8) {
          func_0x082543c4(_DAT_0829fde8,_DAT_0829fde4,0x1f1);
          *(ushort *)(param_1 + 0x2a) = (ushort)*(byte *)(iVar8 + 0x457);
          param_1[0x1f] = 1;
        }
        func_0x082980b4((uint)*(ushort *)(param_1 + 0x2a) * 0x4e2,*(undefined4 *)(param_1 + 0x44));
      }
      else {
        *(ushort *)(param_1 + 0x2a) = (ushort)*(byte *)(iVar8 + 0x456);
        param_1[0x1f] = 1;
      }
      iVar6 = func_0x082a1d20((uint)*(ushort *)(param_1 + 0x2a) * 0x4e2,
                              *(undefined4 *)(param_1 + 0x44),*(undefined2 *)(param_1 + 0x2c),
                              param_1[0x1f],param_1[0x1d]);
      param_1[0x20] = (byte)iVar6;
      if (iVar6 != 0) {
        uVar5 = func_0x082a1d88((uint)*(ushort *)(param_1 + 0x2a) * 0x4e2,
                                *(undefined4 *)(param_1 + 0x44),*(undefined2 *)(param_1 + 0x2c),
                                iVar6,param_1[0x1f]);
        *(undefined2 *)(param_1 + 0x2e) = uVar5;
      }
      iVar6 = func_0x0829f944(pbVar13);
      *(int *)(param_1 + 0x38) = iVar6 + 0x96;
      uVar10 = ((uint)*(ushort *)(param_1 + 0x2a) * 50000) /
               ((uint)param_1[0x20] * (iVar6 + 0x96) * 100);
      uVar11 = uVar10 & 0xff;
      bVar9 = (byte)uVar10;
      bVar1 = param_1[0x22];
      uVar10 = (uint)bVar1;
      func_0x081fcd80(0,iVar3,1);
      if (uVar10 < uVar11) {
        param_1[0x21] = bVar1;
        if (uVar11 <= uVar10) {
          uVar10 = uVar11;
        }
        param_1[0x23] = 0;
        param_1[0x24] = (byte)uVar10;
        func_0x081fcd80(0,iVar15,3,0,uVar11,uVar10);
      }
      else {
        if (uVar11 == 0) {
          bVar9 = 1;
        }
        param_1[0x21] = bVar9;
        param_1[0x24] = bVar9;
        param_1[0x23] = 0;
      }
      param_1[0x25] = param_1[0x24] * param_1[0x20];
    }
    iVar6 = *(int *)(param_1 + 0x38);
    if (param_1[0x1e] == 0) {
      *(uint *)(param_1 + 0x40) = iVar6 * (uint)param_1[0x25];
    }
    else {
      *(int *)(param_1 + 0x40) = iVar6;
      iVar6 = (uint)param_1[0x1c] * iVar6;
    }
    *(int *)(param_1 + 0x3c) = iVar6;
    if ((param_1[0x1d] & 1) == 0) {
      uVar5 = 0xe2;
    }
    else {
      uVar5 = 0x126;
    }
    *(undefined2 *)(param_1 + 0x30) = uVar5;
    iVar6 = func_0x0829f986(pbVar13,0x96);
    *(int *)(param_1 + 0x4c) = iVar6;
    *(int *)(param_1 + 0x50) = iVar6 + 0x96;
    uVar7 = func_0x0829f9a2(pbVar13);
    *(undefined4 *)(param_1 + 0x48) = uVar7;
    if (99 < uVar14) {
      func_0x082543c4(_DAT_0829fde8,_DAT_0829fde4,0x256);
    }
    if (((int)((uint)*param_1 << 0x1e) < 0) ||
       (*(uint *)(param_1 + 0x48) <= (uint)*(ushort *)(param_1 + 0x32) * 1000)) {
      uVar5 = func_0x082ee578();
      *(undefined2 *)(param_1 + 0x34) = uVar5;
      if ((int)((uint)*param_1 << 0x1e) < 0) {
        *(undefined4 *)(param_1 + 0x54) = _DAT_0829fdf4;
      }
      else {
        uVar7 = func_0x0829f810();
        *(undefined4 *)(param_1 + 0x54) = uVar7;
      }
      if (param_1[0x27] != 0) {
        *(short *)(param_1 + 0x30) = (short)(0x20 / param_1[0x1d]) + *(short *)(param_1 + 0x30);
        func_0x08282120(param_1 + 0x68,8);
        uVar2 = _DAT_0829fe00;
        uVar7 = _DAT_0829fdf8;
        if ((int)((uint)*param_1 << 0x1e) < 0) {
          *(undefined4 *)(param_1 + 0x70) = _DAT_0829fdfc;
          *(undefined4 *)(param_1 + 0x74) = uVar7;
          uVar7 = _DAT_0829fe04;
          *(undefined4 *)(param_1 + 0x78) = uVar2;
          *(undefined4 *)(param_1 + 0x7c) = uVar7;
        }
        else {
          func_0x08282120(param_1 + 0x70,0x10);
        }
        func_0x0829f89c(param_1 + 0x58,param_1 + 0x70,param_1 + 0x80);
      }
      func_0x0829f9cc(param_1);
      param_1[6] = (byte)(((uint)(byte)(param_1[0x25] * param_1[0x1c]) * *(int *)(param_1 + 0x38) *
                           100 + (param_1[0x30] - 1) + (uint)*(ushort *)(param_1 + 0x2a) * 0x4e2) /
                         ((uint)*(ushort *)(param_1 + 0x2a) * 0x4e2));
      func_0x0829fa1a(pbVar13);
      *(uint *)(param_1 + 0xa0) =
           (uint)param_1[0x1c] << 0x1b | (*(ushort *)(param_1 + 0x2a) & 0xfff) << 0xf |
           *(uint *)(param_1 + 0xa0) & 0x7fff;
      *(uint *)(param_1 + 0xa4) =
           param_1[0x25] & 0x1f | (param_1[0x20] & 7) << 5 |
           _DAT_0829fdec & *(int *)(param_1 + 0x3c) << 8 | (uint)param_1[0x23] << 0x1c;
      *(uint *)(param_1 + 0xa8) =
           *(uint *)(param_1 + 0x40) & 0xfffff | (param_1[0x21] & 0xf) << 0x14 |
           *(uint *)(param_1 + 0xa8) & 0xff000000;
      param_1[0xab] = (byte)*(undefined2 *)(param_1 + 0x2e);
      *(undefined4 *)(param_1 + 0xad) = *(undefined4 *)(param_1 + 0x54);
      param_1[0xb1] = param_1[0x44];
      param_1[0xb2] = param_1[0x45];
      param_1[0xb3] = param_1[0x46] & 0xf | param_1[0x2c] << 4;
      param_1[0xb4] = (byte)(((uint)*(ushort *)(param_1 + 0x2c) << 0x14) >> 0x18);
      *(undefined2 *)(param_1 + 0xb5) = *(undefined2 *)(param_1 + 0x34);
      iVar8 = _DAT_0829fdf0;
      param_1[0xbb] = param_1[0xbb] & 0x1f | (param_1[0x1d] == 2) << 5;
      iVar8 = *(int *)(iVar8 + 0x10);
      *(undefined4 *)(param_1 + 0xb7) = *(undefined4 *)(iVar8 + 0x20);
      param_1[0xbb] = param_1[0xbb] & 0xe0 | *(byte *)(iVar8 + 0x24) & 0x1f;
      param_1[0xc0] = param_1[0xc0] & 0x7f | param_1[0x1f] << 7;
                    /* WARNING: Could not recover jumptable at 0x082ee990. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (*_DAT_082ee994)(param_1 + 0xc1,param_1 + 0x68,8);
      return;
    }
  } while( true );
}


/* input 0829feb2 function entry 0829fe60 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0829fe60(int param_1,byte *param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  short sVar5;
  uint uVar6;
  undefined4 unaff_r4;
  uint uVar7;
  int iVar8;
  uint uVar9;
  undefined4 unaff_lr;
  bool bVar10;
  
  if ((*param_2 != 0x22) && (*param_2 != 0x3a)) {
    func_0x082543c4(_DAT_082a004c,_DAT_082a0048,0x2a5);
  }
  func_0x082ee988(param_1 + 0xa0,param_2 + 2,*param_2 - 1);
  *(undefined1 *)(param_1 + 4) = 2;
  iVar8 = param_1 + 0x1c;
  *(ushort *)(param_1 + 0x2a) =
       (ushort)param_2[4] << 1 | (ushort)(param_2[3] >> 7) | (param_2[5] & 7) << 9;
  *(byte *)(param_1 + 0x25) = (byte)(((uint)param_2[6] << 0x1b) >> 0x1b);
  *(byte *)(param_1 + 0x20) = param_2[6] >> 5;
  uVar6 = (uint)*(ushort *)(param_2 + 7) | (param_2[9] & 0xf) << 0x10;
  *(uint *)(param_1 + 0x3c) = uVar6;
  *(byte *)(param_1 + 0x23) = param_2[9] >> 4;
  uVar7 = (uint)*(ushort *)(param_2 + 10) | (param_2[0xc] & 0xf) << 0x10;
  *(uint *)(param_1 + 0x40) = uVar7;
  *(byte *)(param_1 + 0x21) = param_2[0xc] >> 4;
  *(ushort *)(param_1 + 0x2e) = (ushort)param_2[0xd];
  *(undefined4 *)(param_1 + 0x54) = *(undefined4 *)(param_2 + 0xf);
  *(uint *)(param_1 + 0x44) = (uint)*(ushort *)(param_2 + 0x13) | (param_2[0x15] & 0xf) << 0x10;
  *(ushort *)(param_1 + 0x2c) = (ushort)param_2[0x16] << 4 | (ushort)(param_2[0x15] >> 4);
  *(undefined2 *)(param_1 + 0x34) = *(undefined2 *)(param_2 + 0x17);
  if ((param_2[0x1d] & 0xe0) == 0x20) {
    uVar9 = 2;
  }
  else {
    uVar9 = 1;
  }
  *(char *)(param_1 + 0x1d) = (char)uVar9;
  *(byte *)(param_1 + 0x1f) = param_2[0x22] >> 7;
  bVar10 = ((uint)*(ushort *)(param_2 + 10) | (param_2[0xc] & 0xf) << 0x10) <
           ((uint)*(ushort *)(param_2 + 7) | (param_2[9] & 0xf) << 0x10);
  *(bool *)(param_1 + 0x1e) = bVar10;
  bVar1 = param_2[6];
  if (!bVar10) {
    uVar7 = uVar6;
  }
  *(uint *)(param_1 + 0x38) = uVar7;
  *(char *)(param_1 + 0x24) = (char)((bVar1 & 0x1f) / (uint)(bVar1 >> 5));
  iVar3 = func_0x0829f944(iVar8);
  uVar7 = uVar7 - iVar3 & 0xffff;
  uVar2 = *(undefined1 *)(param_1 + 0x1c);
  *(byte *)(param_1 + 0x1c) = param_2[5] >> 3;
  iVar3 = func_0x0829f986(iVar8,uVar7);
  *(int *)(param_1 + 0x4c) = iVar3;
  *(uint *)(param_1 + 0x50) = iVar3 + uVar7;
  *(undefined1 *)(param_1 + 0x1c) = uVar2;
  uVar4 = func_0x0829f9a2(iVar8);
  if ((uVar9 & 1) == 0) {
    sVar5 = 0xe2;
  }
  else {
    sVar5 = 0x126;
  }
  *(undefined4 *)(param_1 + 0x48) = uVar4;
  *(short *)(param_1 + 0x30) = sVar5;
  if (*(char *)(param_1 + 0x27) != '\0') {
    *(short *)(param_1 + 0x30) = sVar5 + (short)(0x20 / uVar9);
    func_0x082ee988(param_1 + 0x68,param_2 + 0x23,8);
    func_0x082ee988(param_1 + 0x70,param_2 + 0x2b,0x10);
    func_0x0829f89c(param_1 + 0x58,param_1 + 0x70,param_1 + 0x80);
  }
  func_0x0829f9cc(param_1);
  uVar7 = (uint)*(ushort *)(param_1 + 0x2a) * 0x4e2;
  iVar8 = (*(byte *)(param_1 + 0x30) - 1) + uVar7;
  *(char *)(param_1 + 6) =
       (char)(((uint)(byte)(*(char *)(param_1 + 0x25) * *(char *)(param_1 + 0x1c)) *
               *(int *)(param_1 + 0x38) * 100 + iVar8) / uVar7);
  uVar7 = func_0x0829f84c(*(undefined4 *)(param_1 + 0x54),0,iVar8,param_4,unaff_r4,unaff_lr);
  *(uint *)(param_1 + 0x94) = uVar7;
  *(undefined2 *)(param_1 + 0x92) = *(undefined2 *)(param_1 + 0x34);
  *(undefined2 *)(param_1 + 0x90) = 0;
  if (*(char *)(param_1 + 0x27) != '\0') {
    *(uint *)(param_1 + 0x98) = uVar7 ^ *(uint *)(param_1 + 0x68);
    *(undefined4 *)(param_1 + 0x9c) = *(undefined4 *)(param_1 + 0x6c);
  }
  return;
}


/* input 082c086a function entry 082c07a0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_082c07a0(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  byte *pbVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  pbVar2 = _DAT_082c08a0;
  iVar8 = *(int *)(param_2 * (uint)*_DAT_082c08a0 + _DAT_082c08a4 + 0x5f4);
  func_0x082ef038(0xd);
  *(undefined4 *)(_DAT_082c08a8 + 0x184) = *(undefined4 *)(*(int *)(iVar8 + 0x1c) + 4);
  if (*(char *)(iVar8 + 10) == '\0') {
    *(short *)(_DAT_082c08ac + 4) = *(short *)(_DAT_082c08ac + 4) + 1;
  }
  func_0x082edde8();
  iVar9 = *(int *)(*(int *)(iVar8 + 0x1c) + 0xc);
  func_0x082ee388(iVar9 + 0x48);
  func_0x082edef8(*(undefined4 *)(iVar8 + 0x1c));
  iVar7 = *(int *)(*(int *)(iVar8 + 0x1c) + 4);
  bVar1 = *(byte *)(iVar7 + 8);
  *(byte *)(iVar7 + 8) = bVar1 & 0xef;
  iVar7 = *(int *)(*(int *)(iVar8 + 0x1c) + 4);
  *(byte *)(iVar7 + 8) = *(byte *)(iVar7 + 8) & 0xdf;
  if (*(char *)(iVar8 + 9) != '\0') {
    func_0x082543c4(_DAT_082c08b4,_DAT_082c08b0,0x6e,*(char *)(iVar8 + 9),param_4);
  }
  puVar3 = _DAT_082c08c0;
  if (*(char *)(iVar9 + 5) == '\0') {
    if (*(char *)(*(int *)(*(int *)(iVar8 + 0x1c) + 4) + 10) != '\a') {
      func_0x082c0700(iVar8);
    }
    func_0x082ef578(*(undefined2 *)(*(int *)(iVar8 + 0x1c) + 0x114));
    iVar7 = _DAT_082c08a8;
    *(undefined4 *)(_DAT_082c08a8 + 0x1a0) = 0xeb61;
    *(undefined1 *)(iVar7 + 0x1a4) = 1;
    uVar4 = func_0x082ee958();
    *puVar3 = uVar4;
    iVar7 = func_0x082ee958();
    uVar4 = _DAT_082c08b8;
    puVar3[1] = iVar7 + 2U & 0xfffffff;
    *(undefined4 *)(pbVar2 + 0x14) = uVar4;
  }
  else {
    uVar5 = func_0x082ee878();
    iVar7 = _DAT_082c08a8;
    *(undefined4 *)(_DAT_082c08a8 + 0x1a0) = 0xe3;
    *(undefined1 *)(iVar7 + 0x1a4) = 1;
    uVar6 = func_0x082ee958();
    uVar4 = _DAT_082c08bc;
    puVar3[1] = uVar6;
    *(undefined4 *)(pbVar2 + 0x14) = uVar4;
    func_0x082ef4a8(uVar5,0);
  }
  pbVar2[0x24] = (byte)(((uint)bVar1 << 0x1b) >> 0x1f);
  pbVar2[0x1c] = 6;
  pbVar2[0x1d] = 0;
  pbVar2[0x1e] = 0;
  pbVar2[0x1f] = 0;
  pbVar2[0x25] = (byte)(((uint)bVar1 << 0x1a) >> 0x1f);
  *(int *)(pbVar2 + 0x20) = iVar8;
  return;
}


/* input 082c6a66 function entry 082c69c8 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_082c69c8(undefined1 *param_1,undefined1 *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  
  uVar1 = _DAT_082c6a98;
  *param_2 = *param_1;
  param_2[1] = param_1[2];
  *(undefined2 *)(param_2 + 2) = *(undefined2 *)(param_1 + 0x94);
  *(undefined2 *)(param_2 + 4) = *(undefined2 *)(param_1 + 0x96);
  iVar2 = *(int *)(param_1 + 0x10);
  puStack_20 = param_1;
  puStack_1c = param_2;
  uStack_18 = param_3;
  func_0x082eea68(param_1 + 0x38,iVar2 + 0x40,&puStack_20);
  func_0x082ee398(&puStack_20,uVar1,param_2 + 6);
  *(undefined4 *)(param_2 + 0xe) = *(undefined4 *)(param_1 + 0x84);
  *(undefined2 *)(param_2 + 0x12) = *(undefined2 *)(param_1 + 0x8c);
  *(undefined2 *)(param_2 + 0x14) = *(undefined2 *)(param_1 + 0x8e);
  *(undefined2 *)(param_2 + 0x16) = *(undefined2 *)(param_1 + 0x90);
  param_2[0x18] = param_1[0x9a];
  param_2[0x19] = param_1[0x9b];
  param_2[0x1a] = param_1[0xa4];
  func_0x082eea68(param_1 + 100,iVar2 + 0x40,&puStack_20);
  func_0x082ee398(&puStack_20,uVar1,param_2 + 0x1b);
  param_2[0x23] = param_1[0xa7];
  *(undefined2 *)(param_2 + 0x4a) = *(undefined2 *)(param_1 + 0xf8);
  *(undefined2 *)(param_2 + 0x4c) = *(undefined2 *)(param_1 + 0xfa);
  param_2[0x24] = param_1[0xb0];
  param_2[0x25] = param_1[0xb1];
  param_2[0x26] = param_1[0xb2];
  param_2[0x27] = param_1[0xb3];
  param_2[0x28] = param_1[0xb4];
  param_2[0x29] = param_1[0xb5];
  *(undefined4 *)(param_2 + 0x2a) = *(undefined4 *)(param_1 + 0xb8);
  return;
}


/* input 082c761a function entry 082c75a4 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_082c75a4(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  int iVar6;
  ushort *puVar7;
  undefined4 uVar8;
  byte *pbVar9;
  undefined2 *puVar10;
  uint uVar11;
  undefined4 uVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  char cVar16;
  byte bVar17;
  
  uVar11 = func_0x082eead8();
  puVar7 = _DAT_082c77b8;
  iVar6 = _DAT_082c77b4;
  if ((*(byte *)(_DAT_082c77b4 + 0x154) & 6) == 0) {
    uVar1 = *_DAT_082c77b8;
    if (uVar1 < uVar11) {
      func_0x081fcdac(1,_DAT_082c77bc);
      if (0x22 < (uVar11 - uVar1 & 0xffff)) {
        func_0x081fcd80(1,_DAT_082c77c0);
      }
    }
    *puVar7 = (ushort)uVar11;
  }
  iVar13 = _DAT_082c7804;
  pbVar9 = _DAT_082c77d0;
  uVar8 = _DAT_082c77c8;
  cVar16 = '\x05';
  iVar15 = _DAT_082c77c4;
  while( true ) {
    puVar7 = _DAT_082c77fc;
    cVar16 = cVar16 + -1;
    if (cVar16 == '\0') break;
    if ((*(byte *)(iVar15 + 0xb) & 5) != 0) {
      func_0x081fcd80(1,uVar8,3,*(undefined1 *)(iVar15 + 8),
                      (int)*(char *)((uint)*(byte *)(iVar15 + 0x125) + iVar15 + 0x128),
                      (int)*(char *)(iVar6 + 0x322));
      iVar14 = *(int *)(iVar6 + 0xe5c);
      if ((iVar14 != 0) && (*(char *)(iVar14 + 0x25) != '\0')) {
        *(undefined1 *)(iVar14 + 0x25) =
             *(undefined1 *)((uint)*(byte *)(iVar15 + 0x125) + iVar15 + 0x128);
      }
      if (-1 < (int)((uint)*pbVar9 << 0x1f)) {
        bVar17 = *(byte *)(iVar15 + 8);
        uVar3 = *(undefined2 *)(iVar15 + 0x1e);
        uVar4 = *(undefined2 *)(iVar15 + 0x22);
        uVar12 = func_0x082ee2a8(_DAT_082c77e8 + (uint)bVar17 * 0xc);
        func_0x081fcd80(1,_DAT_082c77ec,5,(uint)bVar17,uVar3,uVar4,uVar12,
                        *(undefined1 *)(iVar15 + 0xb));
      }
      if ((*(int *)(iVar6 + 0x228) != 0) && (*(short *)(iVar13 + 6) == 0)) {
        func_0x081fcd80(1,_DAT_082c77f0,3,*(undefined1 *)(iVar15 + 0x41),
                        *(undefined2 *)(iVar15 + 0x1e),*(undefined2 *)(iVar15 + 0x22));
      }
    }
    iVar15 = iVar15 + 0x1b4;
  }
  if (*(char *)(iVar6 + 0x154) == '\b') {
    if (*(int *)(iVar6 + 0x228) != 0) {
      if (*(char *)(*(int *)(iVar6 + 0xe5c) + 0x25) != '\0') {
        *(undefined1 *)(*(int *)(iVar6 + 0xe5c) + 0x25) =
             *(undefined1 *)(*(int *)(iVar6 + 0x228) + 0x120);
      }
      func_0x081fcd80(1,_DAT_082c77cc,2,(int)*(char *)(*(int *)(iVar6 + 0x228) + 0x120),
                      (int)*(char *)(iVar6 + 0x322));
    }
  }
  else if (*_DAT_082c77f4 != '\0') {
    if ((byte)(*_DAT_082c77f8 + 1) < 0x14) {
      *_DAT_082c77f8 = *_DAT_082c77f8 + 1;
    }
    else {
      *_DAT_082c77f8 = 0;
      uVar1 = puVar7[2];
      puVar7[2] = uVar1 + 1;
      uVar2 = *puVar7;
      *puVar7 = uVar2 + 1;
      uVar5 = puVar7[4];
      *(char *)(puVar7 + 4) = (char)uVar5 + '\x01';
      func_0x081fcd80(1,_DAT_082c7800,2,(uint)uVar2 + (uint)uVar1,(char)uVar5);
      func_0x082528d0(puVar7,0,10);
    }
  }
  pbVar9 = _DAT_082c77d8;
  puVar10 = _DAT_082c77d4;
  bVar17 = *_DAT_082c77d0 & 1;
  if ((*_DAT_082c77d0 & 1) == 0) {
    func_0x081fcd80(1,_DAT_082c77e0,8,_DAT_082c77d4[0x19],_DAT_082c77d4[0x1e],_DAT_082c77d4[0x20],
                    _DAT_082c77d4[0x23],_DAT_082c77d4[0x25],*_DAT_082c77d8,*_DAT_082c77dc,
                    *_DAT_082c77d4);
    func_0x082528d0(puVar10,bVar17,0x50);
    iVar13 = *(int *)(iVar6 + 0x228);
    *pbVar9 = bVar17;
    if (iVar13 != 0) {
      func_0x081fcd80(1,_DAT_082c77e4,9,*(undefined1 *)(iVar13 + 3),*(undefined4 *)(iVar6 + 0x220),
                      *(undefined2 *)(iVar13 + 0xc0),*(undefined4 *)(iVar13 + 0xb0),
                      *(undefined4 *)(iVar6 + 0x170),*(undefined4 *)(iVar6 + 0x16c),
                      *(undefined1 *)(iVar6 + 0x31a),*(undefined1 *)(iVar6 + 0x2b8),
                      *(undefined1 *)(iVar6 + 0x17c));
    }
  }
  return;
}


/* input 082c7704 function entry 082c75a4 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_082c75a4(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  int iVar6;
  ushort *puVar7;
  undefined4 uVar8;
  byte *pbVar9;
  undefined2 *puVar10;
  uint uVar11;
  undefined4 uVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  char cVar16;
  byte bVar17;
  
  uVar11 = func_0x082eead8();
  puVar7 = _DAT_082c77b8;
  iVar6 = _DAT_082c77b4;
  if ((*(byte *)(_DAT_082c77b4 + 0x154) & 6) == 0) {
    uVar1 = *_DAT_082c77b8;
    if (uVar1 < uVar11) {
      func_0x081fcdac(1,_DAT_082c77bc);
      if (0x22 < (uVar11 - uVar1 & 0xffff)) {
        func_0x081fcd80(1,_DAT_082c77c0);
      }
    }
    *puVar7 = (ushort)uVar11;
  }
  iVar13 = _DAT_082c7804;
  pbVar9 = _DAT_082c77d0;
  uVar8 = _DAT_082c77c8;
  cVar16 = '\x05';
  iVar15 = _DAT_082c77c4;
  while( true ) {
    puVar7 = _DAT_082c77fc;
    cVar16 = cVar16 + -1;
    if (cVar16 == '\0') break;
    if ((*(byte *)(iVar15 + 0xb) & 5) != 0) {
      func_0x081fcd80(1,uVar8,3,*(undefined1 *)(iVar15 + 8),
                      (int)*(char *)((uint)*(byte *)(iVar15 + 0x125) + iVar15 + 0x128),
                      (int)*(char *)(iVar6 + 0x322));
      iVar14 = *(int *)(iVar6 + 0xe5c);
      if ((iVar14 != 0) && (*(char *)(iVar14 + 0x25) != '\0')) {
        *(undefined1 *)(iVar14 + 0x25) =
             *(undefined1 *)((uint)*(byte *)(iVar15 + 0x125) + iVar15 + 0x128);
      }
      if (-1 < (int)((uint)*pbVar9 << 0x1f)) {
        bVar17 = *(byte *)(iVar15 + 8);
        uVar3 = *(undefined2 *)(iVar15 + 0x1e);
        uVar4 = *(undefined2 *)(iVar15 + 0x22);
        uVar12 = func_0x082ee2a8(_DAT_082c77e8 + (uint)bVar17 * 0xc);
        func_0x081fcd80(1,_DAT_082c77ec,5,(uint)bVar17,uVar3,uVar4,uVar12,
                        *(undefined1 *)(iVar15 + 0xb));
      }
      if ((*(int *)(iVar6 + 0x228) != 0) && (*(short *)(iVar13 + 6) == 0)) {
        func_0x081fcd80(1,_DAT_082c77f0,3,*(undefined1 *)(iVar15 + 0x41),
                        *(undefined2 *)(iVar15 + 0x1e),*(undefined2 *)(iVar15 + 0x22));
      }
    }
    iVar15 = iVar15 + 0x1b4;
  }
  if (*(char *)(iVar6 + 0x154) == '\b') {
    if (*(int *)(iVar6 + 0x228) != 0) {
      if (*(char *)(*(int *)(iVar6 + 0xe5c) + 0x25) != '\0') {
        *(undefined1 *)(*(int *)(iVar6 + 0xe5c) + 0x25) =
             *(undefined1 *)(*(int *)(iVar6 + 0x228) + 0x120);
      }
      func_0x081fcd80(1,_DAT_082c77cc,2,(int)*(char *)(*(int *)(iVar6 + 0x228) + 0x120),
                      (int)*(char *)(iVar6 + 0x322));
    }
  }
  else if (*_DAT_082c77f4 != '\0') {
    if ((byte)(*_DAT_082c77f8 + 1) < 0x14) {
      *_DAT_082c77f8 = *_DAT_082c77f8 + 1;
    }
    else {
      *_DAT_082c77f8 = 0;
      uVar1 = puVar7[2];
      puVar7[2] = uVar1 + 1;
      uVar2 = *puVar7;
      *puVar7 = uVar2 + 1;
      uVar5 = puVar7[4];
      *(char *)(puVar7 + 4) = (char)uVar5 + '\x01';
      func_0x081fcd80(1,_DAT_082c7800,2,(uint)uVar2 + (uint)uVar1,(char)uVar5);
      func_0x082528d0(puVar7,0,10);
    }
  }
  pbVar9 = _DAT_082c77d8;
  puVar10 = _DAT_082c77d4;
  bVar17 = *_DAT_082c77d0 & 1;
  if ((*_DAT_082c77d0 & 1) == 0) {
    func_0x081fcd80(1,_DAT_082c77e0,8,_DAT_082c77d4[0x19],_DAT_082c77d4[0x1e],_DAT_082c77d4[0x20],
                    _DAT_082c77d4[0x23],_DAT_082c77d4[0x25],*_DAT_082c77d8,*_DAT_082c77dc,
                    *_DAT_082c77d4);
    func_0x082528d0(puVar10,bVar17,0x50);
    iVar13 = *(int *)(iVar6 + 0x228);
    *pbVar9 = bVar17;
    if (iVar13 != 0) {
      func_0x081fcd80(1,_DAT_082c77e4,9,*(undefined1 *)(iVar13 + 3),*(undefined4 *)(iVar6 + 0x220),
                      *(undefined2 *)(iVar13 + 0xc0),*(undefined4 *)(iVar13 + 0xb0),
                      *(undefined4 *)(iVar6 + 0x170),*(undefined4 *)(iVar6 + 0x16c),
                      *(undefined1 *)(iVar6 + 0x31a),*(undefined1 *)(iVar6 + 0x2b8),
                      *(undefined1 *)(iVar6 + 0x17c));
    }
  }
  return;
}


/* input 082c9c4e function entry 082c9adc (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_082c9adc(ushort *param_1)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  int iVar11;
  int iVar12;
  undefined1 auStack_30 [12];
  
  uVar3 = *param_1;
  iVar12 = (int)param_1 + uVar3 + 0xd;
  cVar1 = *(char *)((int)param_1 + uVar3 + 0xc);
  func_0x082ee988(auStack_30,iVar12,6);
  iVar5 = _DAT_082c9d50;
  func_0x081fcd80(1,_DAT_082c9d54,2,cVar1,*_DAT_082c9d4c);
  if (-1 < (int)((uint)*(byte *)(iVar5 + 0x154) << 0x1f)) {
    iVar6 = func_0x082ef5a8(auStack_30,_DAT_082c9d58);
    if (iVar6 == 0) {
      puVar7 = (undefined1 *)func_0x082ee758(iVar12);
      if (puVar7 == (undefined1 *)0x0) {
        bVar4 = false;
      }
      else {
        *(undefined1 *)(iVar5 + 0x294) = *puVar7;
        bVar4 = false;
      }
    }
    else {
      bVar4 = true;
    }
    puVar7 = (undefined1 *)func_0x082ee758(auStack_30);
    *(undefined1 **)(iVar5 + 0x228) = puVar7;
    if ((bVar4 || cVar1 != '\0') || (puVar7 != (undefined1 *)0x0)) {
      *_DAT_082c9d5c = 0;
      puVar8 = (undefined1 *)func_0x082eddd8(0x80);
      if (puVar8 == (undefined1 *)0x0) {
        func_0x081fcd80(1,_DAT_082c9d7c,0);
        func_0x082543c4(_DAT_082c9d84,_DAT_082c9d80,0xba8);
        uVar10 = 0;
      }
      else {
        iVar6 = func_0x082ef4b8(0x154,1);
        if (iVar6 == 0) {
          func_0x081fcd80(1,_DAT_082c9d60,0);
          func_0x082eea98(puVar8);
          func_0x082edc88(*(undefined4 *)((int)param_1 + uVar3 + 4));
          uVar10 = 7;
        }
        else {
          func_0x081fcd80(1,_DAT_082c9d68,0);
          **(undefined4 **)(puVar8 + 4) = *(undefined4 *)(puVar8 + 0xc);
          *(undefined1 **)(iVar5 + 0x1a4) = puVar8;
          *(int *)(puVar8 + 0xfc) = iVar6;
          *(undefined1 *)(iVar5 + 0x154) = 0x11;
          func_0x082c4ed8();
          *(undefined2 *)(iVar5 + 0x218) = 0x58;
          *(uint *)(iVar5 + 0x19c) = *(uint *)(_DAT_082c9d6c + 0x104) & 0xffffffc;
          *(undefined1 *)(iVar5 + 0x160) = 1;
          *(undefined2 *)(iVar5 + 0x15a) = 0x28;
          *(undefined2 *)(iVar5 + 0x15e) = 0x14;
          uVar10 = _DAT_082c9d58;
          *(undefined4 *)(iVar5 + 0x1a8) = *(undefined4 *)((int)param_1 + uVar3 + 4);
          *(undefined2 *)(iVar5 + 0x2b0) = *(undefined2 *)((int)param_1 + uVar3 + 8);
          *(undefined2 *)(iVar5 + 0x2b2) = *(undefined2 *)((int)param_1 + uVar3 + 10);
          *(undefined4 *)(iVar5 + 0x1a0) = 0xffffffff;
          uVar9 = _DAT_082c9d70;
          *(undefined2 *)(iVar5 + 0x21a) = 0;
          func_0x082ee198(puVar8,7,uVar10,uVar9);
          if (bVar4) {
            *(undefined1 **)(iVar5 + 0x228) = puVar8;
            *(byte *)(*(int *)(puVar8 + 0xc) + 0x25) = *(byte *)(*(int *)(puVar8 + 0xc) + 0x25) | 1;
            func_0x082528d0(*(int *)(puVar8 + 0xc) + 0x26,0xff,10);
            *(undefined1 *)(*(int *)(puVar8 + 0xc) + 0x2f) = 0x7f;
            func_0x082528d0(puVar8 + 0x6c,0xff,10);
            puVar8[0x75] = 0x7f;
            puVar8[0x65] = 1;
            *(byte *)(iVar5 + 0x154) = *(byte *)(iVar5 + 0x154) | 0x20;
            *(undefined4 *)(puVar8 + 0xb0) = 0xffffffff;
            puVar7 = puVar8;
          }
          uVar9 = func_0x082ee288(*puVar7);
          uVar10 = 0;
          *(undefined4 *)(iVar5 + 0x198) = uVar9;
          *(undefined4 *)(iVar5 + 0x16c) = uVar9;
          *(undefined4 *)(iVar5 + 0x348) = uVar9;
          uVar9 = _DAT_082c9d78;
          iVar6 = _DAT_082c9d74;
          *(undefined4 *)(_DAT_082c9d74 + 0x354) = *(undefined4 *)(puVar7 + 0xc);
          uVar2 = *(undefined1 *)(*(int *)(puVar7 + 4) + 9);
          *(undefined1 *)(iVar6 + 0x361) = 0;
          *(undefined1 *)(iVar6 + 0x35d) = uVar2;
          *(byte *)(iVar6 + 0x35c) = *(byte *)(iVar6 + 0x35c) & 0xcf | 0x30;
          iVar11 = *(int *)(puVar8 + 0xc);
          *(undefined1 *)(iVar11 + 0x24) = 0xd;
          iVar6 = func_0x0828cee4(uVar9);
          iVar11 = iVar11 + 0x14;
          if (iVar6 == 0) {
            func_0x082528d0(iVar11,0xab,0x10);
            uVar10 = 0;
          }
          else {
            func_0x082ee988(iVar11,iVar6);
          }
        }
      }
      if (puVar7 != (undefined1 *)0x0) {
        uVar2 = *puVar7;
        func_0x081fcd80(1,_DAT_082c9d64,1,puVar7);
        func_0x082cfc9c(param_1,uVar10,*puVar7,auStack_30,uVar2);
        return;
      }
      goto LAB_082c9d0e;
    }
  }
  func_0x082edc88(*(undefined4 *)((int)param_1 + uVar3 + 4));
LAB_082c9d0e:
  iVar12 = func_0x082ee658(iVar12);
  if (iVar12 == 0) {
    func_0x081fcd80(1,_DAT_082c9d90,0);
    func_0x082543c4(_DAT_082c9d84,_DAT_082c9d80,0xbca);
  }
  else {
    func_0x081fcd80(1,_DAT_082c9d88,1,iVar12);
    *(int *)(iVar5 + 0x228) = iVar12;
  }
  func_0x081fcd80(1,_DAT_082c9d8c,0);
  return;
}


/* input 082cacce function entry 082cab0c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_082cab0c(ushort *param_1)

{
  char cVar1;
  ushort uVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  undefined4 uVar6;
  int iVar7;
  undefined1 *puVar8;
  undefined4 *puVar9;
  int iVar10;
  undefined1 uVar11;
  undefined4 uVar12;
  byte bVar13;
  int iVar14;
  undefined4 uVar15;
  uint uVar16;
  undefined1 *puVar17;
  int iVar18;
  int iVar19;
  uint uVar20;
  byte bVar21;
  uint uVar22;
  int iVar23;
  int iVar24;
  uint uStack_54;
  undefined4 uStack_44;
  undefined2 uStack_40;
  int iStack_3c;
  short sStack_38;
  undefined4 uStack_34;
  uint uStack_30;
  undefined2 uStack_2c;
  
  iVar4 = _DAT_082cb1c0;
  uVar2 = *param_1;
  cVar1 = *(char *)((int)param_1 + uVar2 + 1);
  if (cVar1 == 'A') {
    bVar21 = *(byte *)((int)param_1 + uVar2 + 2);
    uVar11 = 0;
    if (bVar21 != 0) {
      iVar14 = *(int *)(_DAT_082cb1c0 + 0x228);
      if (1 < bVar21) {
        func_0x082543c4(_DAT_082cb1c8,_DAT_082cb1c4,0x1368);
      }
      *(undefined1 *)(iVar4 + 0x30d) = *(undefined1 *)((int)param_1 + uVar2 + 2);
      for (bVar21 = 0; uVar20 = (uint)bVar21, uVar20 < *(byte *)((int)param_1 + uVar2 + 2);
          bVar21 = bVar21 + 1) {
        iVar7 = func_0x082ee7c8(0x40);
        iVar18 = *(int *)(iVar7 + 0xc);
        iVar23 = *(int *)(iVar7 + 0x10);
        iVar19 = uVar20 * 0x8f;
        iVar10 = iVar19 + (uint)uVar2;
        *(undefined1 *)(iVar18 + 8) = *(undefined1 *)((int)param_1 + iVar10 + 3);
        iVar24 = (int)param_1 + iVar19 + 8 + (uint)uVar2;
        *(undefined1 *)(iVar18 + 9) = *(undefined1 *)((int)param_1 + iVar10 + 4);
        *(undefined1 *)(iVar18 + 10) = *(undefined1 *)((int)param_1 + iVar10 + 5);
        *(undefined1 *)(iVar18 + 0xb) = *(undefined1 *)((int)param_1 + iVar10 + 6);
        *(undefined1 *)(iVar18 + 0xc) = *(undefined1 *)((int)param_1 + iVar10 + 7);
        func_0x082c6b14(iVar7,iVar24);
        func_0x082c6bfe(iVar23,(int)param_1 + iVar19 + 0x56 + (uint)uVar2);
        func_0x082c6d78(iVar7,iVar24);
        sStack_38 = *(short *)(*(int *)(iVar14 + 0xc) + 0x48);
        *(short *)(iVar23 + 0x40) = sStack_38;
        iStack_3c = *(int *)(*(int *)(iVar14 + 0xc) + 0x4c);
        *(int *)(iVar23 + 0x44) = iStack_3c;
        func_0x082ee1b8(*(ushort *)(iVar7 + 0x3c) >> 1,&uStack_44,&iStack_3c);
        *(uint *)(iVar7 + 0x38) = *(uint *)(iVar7 + 0x38) & 0xffffffc;
        *(undefined2 *)(iVar7 + 0x3c) = 0;
        *(undefined4 *)(iVar23 + 0x44) = uStack_44;
        *(undefined2 *)(iVar23 + 0x40) = uStack_40;
        func_0x082eedd8((undefined2 *)(iVar23 + 0x40),&uStack_34);
        uVar22 = (uint)*(ushort *)(iVar23 + 10);
        uVar16 = (*(byte *)(*(int *)(iVar7 + 0xc) + 8) & 3) >> 1;
        puVar9 = (undefined4 *)(iVar7 + 0x38);
        func_0x081fcd80(1,_DAT_082cb1cc,7,uStack_34,uStack_30 & 0xffff,*puVar9,
                        *(undefined2 *)(iVar7 + 0x3c),*(byte *)(*(int *)(iVar7 + 0xc) + 8) & 1,
                        uVar16,uVar22);
        while( true ) {
          iVar10 = func_0x082ee598(puVar9,&uStack_34);
          if (iVar10 == 0) break;
          func_0x082eed98(*(int *)(iVar7 + 0x84) * 0x4e2,puVar9,puVar9);
          *(short *)(iVar23 + 10) = *(short *)(iVar23 + 10) + 1;
          bVar13 = *(char *)(iVar23 + 8) + *(char *)(iVar23 + 9);
          if (0x24 < bVar13) {
            bVar13 = bVar13 - 0x25;
          }
          *(byte *)(iVar23 + 8) = bVar13;
          func_0x081fcd80(1,_DAT_082cb1d4,5,uStack_34,uStack_30 & 0xffff,
                          *(undefined4 *)(iVar7 + 0x38),*(undefined2 *)(iVar7 + 0x3c),
                          *(undefined4 *)(iVar7 + 0x84),uVar16,uVar22);
        }
        func_0x082eed98(*(int *)(iVar7 + 0x84) * 0x4e2,puVar9,puVar9);
        *(short *)(iVar23 + 10) = *(short *)(iVar23 + 10) + 1;
        bVar13 = *(char *)(iVar23 + 8) + *(char *)(iVar23 + 9);
        if (0x24 < bVar13) {
          bVar13 = bVar13 - 0x25;
        }
        *(byte *)(iVar23 + 8) = bVar13;
        func_0x081fcd80(1,_DAT_082cb1d0,5,uStack_34,uStack_30 & 0xffff,*(undefined4 *)(iVar7 + 0x38)
                        ,*(undefined2 *)(iVar7 + 0x3c),*(undefined4 *)(iVar7 + 0x84),uVar16,uVar22);
        func_0x082eed98((uint)*(ushort *)(iVar7 + 0x8e) * 10000,puVar9,iVar7 + 0x74);
        *(undefined4 *)(iVar7 + 0x6c) = uStack_34;
        *(undefined2 *)(iVar7 + 0x70) = (undefined2)uStack_30;
        *(int *)(iVar4 + uVar20 * 4 + 0x2e4) = iVar7;
      }
      uVar11 = 9;
    }
  }
  else {
    if (cVar1 == -0x79) {
      if (*(char *)(_DAT_082cb1c0 + 0x2fe) == '\x01') {
        uVar11 = 2;
        *(undefined1 *)(_DAT_082cb1c0 + 0x2fe) = 0;
        goto LAB_082caba2;
      }
      func_0x082ee988(_DAT_082cb1c0 + 0x2f5,(int)param_1 + uVar2 + 2,6);
      iVar14 = _DAT_082cb1d8;
      iVar10 = *(int *)(*(int *)(iVar4 + 0x2dc) + 4);
      *(undefined1 *)(_DAT_082cb1d8 + 0x35c) = *(undefined1 *)(iVar10 + 8);
      *(undefined1 *)(iVar14 + 0x35d) = *(undefined1 *)(iVar10 + 9);
      *(undefined1 *)(iVar14 + 0x35e) = *(undefined1 *)(iVar10 + 10);
      *(undefined1 *)(iVar14 + 0x35f) = *(undefined1 *)(iVar10 + 0xb);
      *(undefined1 *)(iVar14 + 0x360) = *(undefined1 *)(iVar10 + 0xc);
      *(undefined1 *)(iVar14 + 0x362) = *(undefined1 *)(iVar10 + 0xe);
      *(undefined1 *)(iVar14 + 0x363) = *(undefined1 *)(iVar10 + 0xf);
      *(undefined1 *)(iVar14 + 0x364) = *(undefined1 *)(iVar10 + 0x10);
      if ((*(byte *)(iVar4 + 0x30c) != 0) &&
         (*(undefined1 *)(iVar4 + 0x2d8) = *(undefined1 *)((int)param_1 + uVar2 + 8),
         1 < *(byte *)(iVar4 + 0x30c))) {
        *(undefined1 *)(iVar4 + 0x2d9) = *(undefined1 *)((int)param_1 + uVar2 + 9);
      }
      *(undefined1 *)(iVar4 + 0x2f4) = 6;
    }
    else if (cVar1 == '@') {
      if ((*(char *)((int)param_1 + uVar2 + 2) == '\0') &&
         (*(char *)((int)param_1 + uVar2 + 3) != '\0')) {
        func_0x082543c4(_DAT_082cae7c,_DAT_082cae78,0x12cf);
      }
      bVar21 = *(byte *)((int)param_1 + uVar2 + 2);
      if (bVar21 != 0) {
        if (2 < bVar21) {
          func_0x082543c4(_DAT_082cae7c,_DAT_082cae78,0x12d4);
        }
        iVar4 = _DAT_082cae80;
        func_0x082ee228(**(undefined1 **)(_DAT_082cae80 + 0x228),&iStack_3c);
        *(undefined1 *)(iVar4 + 0x30c) = *(undefined1 *)((int)param_1 + uVar2 + 2);
        for (bVar21 = 0; uVar3 = _DAT_082cae7c, uVar12 = _DAT_082cae78, uVar20 = (uint)bVar21,
            uVar20 < *(byte *)((int)param_1 + uVar2 + 2); bVar21 = bVar21 + 1) {
          iVar10 = func_0x082eddd8(2);
          iVar18 = uVar20 * 0x99;
          iVar14 = iVar18 + (uint)uVar2;
          *(undefined1 *)(iVar10 + 0xf2) = *(undefined1 *)((int)param_1 + iVar14 + 0x5b);
          *(undefined1 *)(iVar10 + 0x102) = *(undefined1 *)((int)param_1 + iVar14 + 0x5c);
          *(undefined1 *)(iVar10 + 0x103) = *(undefined1 *)((int)param_1 + iVar14 + 0x5d);
          *(undefined1 *)(iVar10 + 0x104) = *(undefined1 *)((int)param_1 + iVar14 + 0x5e);
          *(undefined1 *)(iVar10 + 0x105) = *(undefined1 *)((int)param_1 + iVar14 + 0x5f);
          *(undefined1 *)(iVar10 + 0x106) = *(undefined1 *)((int)param_1 + iVar14 + 0x60);
          *(undefined1 *)(iVar10 + 0x107) = *(undefined1 *)((int)param_1 + iVar14 + 0x61);
          func_0x082ee988(iVar10 + 0x108,(int)param_1 + iVar18 + 0x62 + (uint)uVar2,0xc);
          *(undefined2 *)(iVar10 + 0x114) = *(undefined2 *)((int)param_1 + iVar14 + 0x6e);
          *(undefined2 *)(iVar10 + 0x116) = *(undefined2 *)((int)param_1 + iVar14 + 0x70);
          iVar7 = *(int *)(iVar10 + 4);
          *(undefined1 *)(iVar7 + 8) = *(undefined1 *)((int)param_1 + iVar14 + 4);
          *(undefined1 *)(iVar7 + 9) = *(undefined1 *)((int)param_1 + iVar14 + 5);
          *(undefined1 *)(iVar7 + 10) = *(undefined1 *)((int)param_1 + iVar14 + 6);
          *(undefined1 *)(iVar7 + 0xb) = *(undefined1 *)((int)param_1 + iVar14 + 7);
          *(undefined1 *)(iVar7 + 0xc) = *(undefined1 *)((int)param_1 + iVar14 + 8);
          *(undefined1 *)(iVar7 + 0xe) = *(undefined1 *)((int)param_1 + iVar14 + 9);
          *(undefined1 *)(iVar7 + 0xf) = *(undefined1 *)((int)param_1 + iVar14 + 10);
          *(undefined1 *)(iVar7 + 0x10) = *(undefined1 *)((int)param_1 + iVar14 + 0xb);
          *(undefined1 *)(iVar7 + 0xd) = *(undefined1 *)((int)param_1 + iVar14 + 0xc);
          *(undefined1 *)(iVar7 + 0x11) = *(undefined1 *)((int)param_1 + iVar14 + 0xd);
          *(undefined4 *)(iVar10 + 0xb0) = *(undefined4 *)((int)param_1 + iVar14 + 0x72);
          *(undefined2 *)(iVar10 + 0xbc) = *(undefined2 *)((int)param_1 + iVar14 + 0x76);
          *(undefined2 *)(iVar10 + 0xbe) = *(undefined2 *)((int)param_1 + iVar14 + 0x78);
          *(undefined2 *)(iVar10 + 0xc0) = *(undefined2 *)((int)param_1 + iVar14 + 0x7a);
          iVar23 = *(int *)(iVar10 + 0xc);
          uStack_34 = 0;
          uStack_30 = 0;
          uStack_2c = 0;
          func_0x082ee988(iVar23,(int)param_1 + iVar18 + 0xe + (uint)uVar2,5);
          func_0x082ee988(iVar23 + 6,(int)param_1 + iVar18 + 0x14 + (uint)uVar2);
          func_0x082ee988(iVar23 + 0x14,(int)param_1 + iVar18 + 0x1a + (uint)uVar2,0x10);
          iVar7 = (int)param_1 + iVar18 + 0x2a + (uint)uVar2;
          iVar14 = func_0x082ea724(&uStack_34,iVar7,10);
          if (iVar14 != 0) {
            func_0x082ee988(iVar23 + 0x26,iVar7,10);
            *(byte *)(iVar23 + 0x25) = *(byte *)(iVar23 + 0x25) | 1;
          }
          iVar14 = uVar20 * 0x99 + (uint)uVar2;
          *(undefined1 *)(iVar23 + 5) = *(undefined1 *)((int)param_1 + iVar14 + 0x13);
          *(undefined4 *)(iVar23 + 0x4c) = *(undefined4 *)((int)param_1 + iVar14 + 0x38);
          *(undefined2 *)(iVar23 + 0x48) = *(undefined2 *)((int)param_1 + iVar14 + 0x34);
          *(undefined4 *)(iVar23 + 0x50) = *(undefined4 *)((int)param_1 + iVar14 + 0x3c);
          *(undefined4 *)(iVar23 + 0x5c) = *(undefined4 *)((int)param_1 + iVar14 + 0x40);
          *(undefined4 *)(iVar23 + 0x60) = *(undefined4 *)((int)param_1 + iVar14 + 0x44);
          *(undefined1 *)(iVar23 + 0x24) = *(undefined1 *)((int)param_1 + iVar14 + 0x52);
          *(undefined4 *)(iVar23 + 0x30) = *(undefined4 *)((int)param_1 + iVar14 + 0x48);
          *(undefined1 *)(iVar23 + 0x34) = *(undefined1 *)((int)param_1 + iVar14 + 0x4c);
          *(undefined4 *)(iVar23 + 0x38) = *(undefined4 *)((int)param_1 + iVar14 + 0x4d);
          *(undefined1 *)(iVar23 + 0x3c) = *(undefined1 *)((int)param_1 + iVar14 + 0x51);
          func_0x082ee988(iVar23 + 0xc,(int)param_1 + iVar18 + 0x53 + (uint)uVar2,8);
          uVar22 = (uint)*(byte *)(iVar23 + 0x34);
          uVar12 = *(undefined4 *)(iVar23 + 0x30);
          func_0x081fcd80(1,_DAT_082cae8c,4,*(undefined4 *)(iVar23 + 0x38),
                          *(undefined1 *)(iVar23 + 0x3c),uVar12,uVar22);
          *(undefined1 *)(iVar10 + 100) = *(undefined1 *)((int)param_1 + iVar14 + 0x7c);
          *(undefined1 *)(iVar10 + 0x65) = *(undefined1 *)((int)param_1 + iVar14 + 0x7d);
          *(undefined4 *)(iVar10 + 0x68) = *(undefined4 *)((int)param_1 + iVar14 + 0x80);
          func_0x082ee988(iVar10 + 0x6c,(int)param_1 + iVar18 + 0x84 + (uint)uVar2,10);
          func_0x082ee988(iVar10 + 0x14c,(int)param_1 + iVar18 + 0x90 + (uint)uVar2,6);
          iVar7 = *(int *)(iVar10 + 0xc);
          *(undefined2 *)(iVar10 + 0x1a2) = *(undefined2 *)((int)param_1 + iVar14 + 0x9a);
          *(undefined1 *)(iVar10 + 0x1a4) = *(undefined1 *)((int)param_1 + iVar14 + 0x9c);
          *(undefined4 *)(iVar10 + 0x58) = *(undefined4 *)((int)param_1 + iVar14 + 0x96);
          *(undefined1 *)(iVar10 + 200) = 0;
          if (uVar20 == 0) {
            *(int *)(iVar7 + 0x4c) = iStack_3c;
            piVar5 = _DAT_082cae90;
            *(short *)(*(int *)(iVar10 + 0xc) + 0x48) = sStack_38;
            uVar11 = *(undefined1 *)(*(int *)(iVar10 + 0xc) + 0x3c);
            iVar14 = *(int *)(*(int *)(iVar10 + 0xc) + 0x38) + -1;
            *piVar5 = iVar14;
            *_DAT_082cae94 = uVar11;
            func_0x081fcd80(1,_DAT_082cae98,2,iVar14,uVar11,uVar12,uVar22);
          }
          else {
            *(uint *)(iVar7 + 0x4c) = *(int *)(iVar7 + 0x4c) + iStack_3c & 0xfffffff;
            *(short *)(*(int *)(iVar10 + 0xc) + 0x48) =
                 *(short *)(*(int *)(iVar10 + 0xc) + 0x48) + sStack_38;
            iVar14 = *(int *)(iVar10 + 0xc);
            if (0x9c3 < *(ushort *)(iVar14 + 0x48)) {
              *(uint *)(iVar14 + 0x4c) = *(int *)(iVar14 + 0x4c) + 4U & 0xfffffff;
              *(short *)(*(int *)(iVar10 + 0xc) + 0x48) =
                   *(short *)(*(int *)(iVar10 + 0xc) + 0x48) + -0x9c4;
            }
            iVar14 = *(int *)(_DAT_082cae9c + uVar20 * 4 + 100);
            *(undefined4 *)(iVar14 + 0xb4) = *(undefined4 *)(*(int *)(iVar10 + 0xc) + 0x4c);
            *(undefined2 *)(iVar14 + 0xb8) = *(undefined2 *)(*(int *)(iVar10 + 0xc) + 0x48);
          }
          *(int *)(iVar4 + uVar20 * 4 + 0x2dc) = iVar10;
        }
        uStack_54 = 0;
        while( true ) {
          uVar20 = (uint)*(byte *)((int)param_1 + uVar2 + 3);
          uVar22 = uStack_54 & 0xff;
          if (uVar20 <= uVar22) break;
          if (2 < uVar20) {
            func_0x082543c4(uVar3,uVar12,0x132e);
          }
          iVar14 = uVar22 * 0x2f;
          if ((*(int *)(iVar4 + 0x2dc) == 0) ||
             (iVar7 = func_0x082ea724(*(int *)(iVar4 + 0x2dc) + 0x14c,
                                      (int)param_1 + iVar14 + 0x15f + (uint)uVar2,6), iVar10 = 0,
             iVar7 != 0)) {
            if ((*(int *)(iVar4 + 0x2e0) != 0) &&
               (iVar10 = func_0x082ea724(*(int *)(iVar4 + 0x2e0) + 0x14c,
                                         (int)param_1 + iVar14 + 0x15f + (uint)uVar2,6), iVar10 == 0
               )) {
              iVar10 = 1;
              goto LAB_082caeb6;
            }
            puVar17 = (undefined1 *)0x0;
LAB_082cae6a:
            func_0x082543c4(uVar3,uVar12,0x133a);
          }
          else {
LAB_082caeb6:
            puVar17 = *(undefined1 **)(iVar4 + (iVar10 + 0xb4) * 4 + 0xc);
            if (puVar17 == (undefined1 *)0x0) goto LAB_082cae6a;
          }
          puVar8 = (undefined1 *)func_0x082ee2f8(puVar17);
          puVar9 = (undefined4 *)func_0x082ef568();
          if (puVar8 == (undefined1 *)0x0) {
            func_0x082543c4(uVar3,uVar12,0x133d);
          }
          if (puVar9 == (undefined4 *)0x0) {
            func_0x082543c4(uVar3,uVar12,0x133e);
          }
          func_0x082ee988(puVar9,(int)param_1 + iVar14 + 0x136 + (uint)uVar2,0x20);
          iVar14 = uVar22 * 0x2f + (uint)uVar2;
          puVar9[5] = *(undefined4 *)(puVar17 + 4);
          uVar6 = _DAT_082cb1bc;
          *puVar9 = *(undefined4 *)(puVar17 + 0xc);
          *(undefined4 **)(puVar8 + 4) = puVar9;
          uVar15 = *(undefined4 *)((int)param_1 + iVar14 + 0x157);
          *(undefined4 *)(puVar8 + 0x10) = uVar15;
          *(undefined4 *)(puVar8 + 0x2c) = uVar15;
          puVar8[0x16] = *(undefined1 *)((int)param_1 + iVar14 + 0x15d);
          puVar8[8] = *(undefined1 *)((int)param_1 + iVar14 + 0x156);
          puVar8[0x39] = *(undefined1 *)((int)param_1 + iVar14 + 0x15e);
          puVar8[0x14] = *(undefined1 *)((int)param_1 + iVar14 + 0x15b);
          uVar11 = *(undefined1 *)((int)param_1 + iVar14 + 0x15c);
          *puVar8 = 1;
          puVar8[0x15] = uVar11;
          *(undefined2 *)(puVar17 + 0x16) = 0x1e;
          *(undefined1 **)(puVar17 + 0x98) = puVar8;
          *(undefined2 *)(puVar17 + 0x1a) = 0x14;
          *(char *)(iVar4 + 0xe4d) = *(char *)(iVar4 + 0xe4d) + '\x01';
          func_0x081fcd80(1,uVar6,1,*puVar17);
          uStack_54 = uStack_54 + 1;
        }
      }
      func_0x081fcd80(1,_DAT_082cae84,2,*(undefined1 *)((int)param_1 + uVar2 + 2),
                      *(undefined1 *)((int)param_1 + uVar2 + 3));
      uVar11 = 8;
      goto LAB_082caba2;
    }
    uVar11 = 0;
  }
LAB_082caba2:
  func_0x082eedc8(param_1,uVar11);
  func_0x081fcd80(1,_DAT_082cae88,1,*(undefined1 *)((int)param_1 + uVar2 + 1));
  return;
}


/* input 082e40ce function entry 082e4024 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_082e4024(uint param_1)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  byte *pbVar8;
  undefined1 uStack_1c;
  undefined1 uStack_1b;
  
  iVar3 = _DAT_082e40f4;
  if (((param_1 == 5) && (*(char *)(_DAT_082e40f4 + 2) != '\x02')) &&
     (*(code **)(_DAT_082e40f4 + 4) != (code *)0x0)) {
    (**(code **)(_DAT_082e40f4 + 4))(6);
  }
  iVar7 = 0;
  uVar6 = (uint)*(byte *)(iVar3 + 2);
  pbVar8 = _DAT_082e40f8;
  do {
    if (iVar7 == 0x16) {
      pbVar8 = (byte *)0x0;
LAB_082e4060:
      iVar5 = uVar6 * 0xf + _DAT_082e4108;
      iVar7 = _DAT_082e40fc + param_1 * 0x14;
      if (pbVar8 == (byte *)0x0) {
        func_0x08231910(3,_DAT_082e4100,4,uVar6,iVar5,param_1,iVar7);
      }
      else {
        bVar1 = pbVar8[2];
        func_0x08231910(1,_DAT_082e4104,8,uVar6,iVar5,(uint)bVar1,(uint)bVar1 * 0xf + _DAT_082e4108,
                        param_1,iVar7,*(undefined4 *)(pbVar8 + 4),*(undefined4 *)(pbVar8 + 8));
        if (*(code **)(pbVar8 + 4) != (code *)0x0) {
          (**(code **)(pbVar8 + 4))();
        }
        uVar2 = *(undefined1 *)(iVar3 + 2);
        *(byte *)(iVar3 + 2) = bVar1;
        *(undefined1 *)(iVar3 + 1) = uVar2;
        iVar7 = func_0x082e3ad0();
        if (iVar7 != 0) {
          uStack_1c = *(undefined1 *)(iVar3 + 1);
          uStack_1b = *(undefined1 *)(iVar3 + 2);
          iVar3 = func_0x082e3ae8();
          if (iVar3 == 1) {
            uVar4 = 2;
          }
          else {
            uVar4 = 1;
          }
          func_0x082e9698(uVar4,7,&uStack_1c);
        }
        if (*(code **)(pbVar8 + 8) != (code *)0x0) {
          (**(code **)(pbVar8 + 8))();
        }
      }
      return;
    }
    if ((*pbVar8 == uVar6) && (pbVar8[1] == param_1)) {
      pbVar8 = _DAT_082e40f8 + iVar7 * 0xc;
      goto LAB_082e4060;
    }
    iVar7 = iVar7 + 1;
    pbVar8 = pbVar8 + 0xc;
  } while( true );
}


/* input 082e59be function entry 082e5958 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_082e5958(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined2 param_5)

{
  int iVar1;
  int iVar2;
  undefined2 uStack_32;
  undefined4 uStack_30;
  undefined1 uStack_2c;
  undefined1 uStack_2b;
  undefined1 uStack_2a;
  undefined1 uStack_29;
  undefined1 uStack_28;
  undefined1 uStack_27;
  undefined1 uStack_26;
  undefined1 uStack_25;
  undefined1 uStack_24;
  
  uStack_32 = 0;
  uStack_30 = 0;
  func_0x08231910(1,_DAT_082e5a14,5,param_1,param_2,param_3,param_4,param_5);
  uStack_28 = (undefined1)((uint)param_4 >> 8);
  uStack_27 = (undefined1)((uint)param_4 >> 0x10);
  uStack_29 = (undefined1)param_4;
  uStack_25 = (undefined1)param_5;
  uStack_2c = 0;
  uStack_2b = (undefined1)param_2;
  uStack_2a = (undefined1)param_3;
  uStack_26 = (undefined1)((uint)param_4 >> 0x18);
  uStack_24 = (undefined1)((ushort)param_5 >> 8);
  iVar1 = func_0x082e4a98(1,0,0,param_1,9,0,&uStack_2c,&uStack_32,&uStack_30);
  func_0x08231910(1,_DAT_082e5a18,2,uStack_32,uStack_30);
  if (iVar1 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = func_0x082e470c(iVar1,uStack_32);
    if (iVar2 == 0) {
      func_0x08231910(3,_DAT_082e5a1c,0);
    }
    func_0x082eebb8(iVar1);
  }
  return iVar2;
}


/* input 08321894 function entry 08321686 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08321686(int param_1)

{
  char *pcVar1;
  undefined4 *puVar2;
  uint *puVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  char cVar8;
  short sVar9;
  undefined1 *puVar10;
  uint uVar11;
  char in_ZR;
  
  puVar10 = _DAT_08321994;
  if (in_ZR == '\0') {
    if (param_1 == 2) {
      cVar8 = *_DAT_08321998;
      goto LAB_0832169a;
    }
    puVar10 = _DAT_08321968;
    if (param_1 != 0) {
      return 0;
    }
  }
  cVar8 = puVar10[4];
LAB_0832169a:
  if (cVar8 != '\0') {
    return 0;
  }
  func_0x08321600(0x58);
  pcVar1 = _DAT_08321998;
  puVar4 = _DAT_08321994;
  puVar10 = _DAT_08321968;
  if (param_1 == 1) {
    _DAT_08321994[3] = 1;
    *puVar4 = 1;
    func_0x083208cc(5);
    pcVar1 = _DAT_0832196c;
    puVar4[1] = 0;
    cVar8 = pcVar1[1];
    iVar5 = _DAT_08321974;
    if (cVar8 != '\0') {
      iVar5 = _DAT_08321970;
    }
    iVar6 = _DAT_08321970 + -2;
    *(int *)(puVar4 + 0x28) = iVar5;
    iVar5 = _DAT_08321978;
    if (cVar8 != '\0') {
      iVar5 = iVar6;
    }
    *(int *)(puVar4 + 0x38) = iVar5;
    puVar4[5] = 1;
    *(undefined2 *)(puVar4 + 0x42) = 1;
    puVar4[0x14] = 2;
    puVar4[0x15] = 0;
    puVar4[0x17] = 1;
    puVar4[0x24] = 0xc4;
    *_DAT_0832197c = 0x20;
    puVar4[0x2c] = 1;
    puVar4[4] = 1;
    func_0x083208cc(0x32);
    puVar2 = _DAT_08321980;
    *_DAT_08321980 = 8;
    puVar4[0x1d] = 1;
    func_0x083208cc(10);
    while (uVar11 = puVar2[1], (uVar11 & 8) == 0) {
      if (-1 < (int)(uVar11 << 0x1e)) {
        if ((uVar11 & 4) == 0) {
          func_0x08325304(_DAT_0832198c,_DAT_083219bc);
          uVar7 = 0x5d7;
          iVar5 = _DAT_083219c0;
        }
        else {
          if (puVar4[0x1a] != '\0') {
            cVar8 = puVar4[0x1a] + -1;
            goto LAB_08321844;
          }
          func_0x08325304(_DAT_0832198c,_DAT_083219b4,0);
          uVar7 = 0x5cf;
          iVar5 = _DAT_083219b8;
        }
LAB_0832182c:
        func_0x08346ac0(iVar5 + 0x32,iVar5,uVar7);
        break;
      }
      if (puVar4[0x1a] == '\x0f') {
        func_0x08325304(_DAT_0832198c,_DAT_083219ac);
        uVar7 = 0x5c5;
        iVar5 = _DAT_083219b0;
        goto LAB_0832182c;
      }
      cVar8 = puVar4[0x1a] + '\x01';
LAB_08321844:
      puVar4[0x1a] = cVar8;
      func_0x083208cc(0x32);
    }
    *puVar2 = 0;
    puVar4[0x1d] = 0;
    *(undefined4 *)(puVar4 + 0x34) = 1;
  }
  else if (param_1 == 2) {
    _DAT_08321998[0x20] = '\x01';
    func_0x083208cc(5);
    pcVar1[0x1c] = '\x01';
    pcVar1[0x25] = '\x01';
    pcVar1[1] = '\0';
    pcVar1[4] = '\x18';
    pcVar1[2] = '\x01';
    pcVar1[3] = '\0';
    *pcVar1 = '\x01';
    pcVar1[6] = '\x01';
    pcVar1[7] = '\x01';
    func_0x083208cc(0x14);
    iVar5 = _DAT_083219c4;
    *(undefined1 *)(_DAT_083219c4 + 7) = 1;
    if ((*(uint *)(iVar5 + 0x70408) & 1) == 0) {
      func_0x08325304(_DAT_0832198c,_DAT_083219c8);
      iVar5 = _DAT_083219cc;
      *(undefined2 *)(_DAT_083219cc + 4) = 0x16;
      pcVar1[0x1a] = '\x01';
      func_0x083208cc(10);
      puVar3 = _DAT_083219d0;
      while (uVar11 = *puVar3, (uVar11 & 4) == 0) {
        if (-1 < (int)(uVar11 << 0x1e)) {
          if ((uVar11 & 1) == 0) {
            func_0x08325304(_DAT_0832198c,_DAT_083219e4);
            uVar7 = 0x636;
            iVar6 = _DAT_083219e8;
          }
          else {
            if (*(short *)(pcVar1 + 0x1e) != 0) {
              sVar9 = *(short *)(pcVar1 + 0x1e) + -1;
              goto LAB_08321926;
            }
            func_0x08325304(_DAT_0832198c,_DAT_083219dc);
            uVar7 = 0x62e;
            iVar6 = _DAT_083219e0;
          }
LAB_08321912:
          func_0x08346ac0(iVar6 + 0x32,iVar6,uVar7);
          break;
        }
        if (*(short *)(pcVar1 + 0x1e) == 0xf) {
          func_0x08325304(_DAT_0832198c,_DAT_083219d4);
          uVar7 = 0x625;
          iVar6 = _DAT_083219d8;
          goto LAB_08321912;
        }
        sVar9 = *(short *)(pcVar1 + 0x1e) + 1;
LAB_08321926:
        *(short *)(pcVar1 + 0x1e) = sVar9;
        func_0x083208cc(0x32);
      }
      *(undefined2 *)(iVar5 + 4) = 0;
      pcVar1[0x1a] = '\0';
    }
    else {
      *(ushort *)(pcVar1 + 0x1e) = (ushort)((uint)(*(int *)(iVar5 + 0x70408) << 0x1b) >> 0x1c);
      pcVar1[0x28] = (byte)*(undefined4 *)(iVar5 + 0x70408) >> 5;
    }
  }
  else if (param_1 == 0) {
    _DAT_08321968[3] = 1;
    *puVar10 = 1;
    func_0x083208cc(5);
    pcVar1 = _DAT_0832196c;
    puVar10[1] = 0;
    cVar8 = *pcVar1;
    iVar5 = _DAT_08321974;
    if (cVar8 != '\0') {
      iVar5 = _DAT_08321970;
    }
    iVar6 = _DAT_08321970 + -2;
    *(int *)(puVar10 + 0x28) = iVar5;
    iVar5 = _DAT_08321978;
    if (cVar8 != '\0') {
      iVar5 = iVar6;
    }
    *(int *)(puVar10 + 0x38) = iVar5;
    puVar10[5] = 1;
    *(undefined2 *)(puVar10 + 0x42) = 1;
    puVar10[0x14] = 2;
    puVar10[0x15] = 0;
    puVar10[0x17] = 1;
    puVar10[0x24] = 0xc4;
    puVar2 = _DAT_08321980;
    *_DAT_0832197c = 0x20;
    puVar10[0x2c] = 1;
    puVar10[4] = 1;
    func_0x083208cc(0x32);
    *puVar2 = 1;
    puVar10[0x1d] = 1;
    func_0x083208cc(10);
    puVar3 = _DAT_08321984;
    while (uVar11 = *puVar3, (uVar11 & 8) == 0) {
      if (-1 < (int)(uVar11 << 0x1e)) {
        if ((uVar11 & 4) == 0) {
          func_0x08325304(_DAT_0832198c,_DAT_083219a4);
          uVar7 = 0x606;
          iVar5 = _DAT_083219a8;
        }
        else {
          if (puVar10[0x1a] != '\0') {
            cVar8 = puVar10[0x1a] + -1;
            goto LAB_08321768;
          }
          func_0x08325304(_DAT_0832198c,_DAT_0832199c,0);
          uVar7 = 0x5fd;
          iVar5 = _DAT_083219a0;
        }
LAB_08321736:
        func_0x08346ac0(iVar5 + 0x32,iVar5,uVar7);
        break;
      }
      if (puVar10[0x1a] == '\x0f') {
        func_0x08325304(_DAT_0832198c,_DAT_08321988);
        uVar7 = 0x5f3;
        iVar5 = _DAT_08321990;
        goto LAB_08321736;
      }
      cVar8 = puVar10[0x1a] + '\x01';
LAB_08321768:
      puVar10[0x1a] = cVar8;
      func_0x083208cc(0x32);
    }
    puVar10 = _DAT_08321968;
    *puVar2 = 0;
    puVar10[0x1d] = 0;
    *(undefined4 *)(puVar10 + 0x34) = 1;
  }
  func_0x083208cc(0x14);
  func_0x083214e0(0x58);
  return 1;
}


/* input 08333508 function entry 083334b4 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_083334b4(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  byte bVar2;
  byte bVar3;
  int *piVar4;
  byte bVar5;
  undefined4 uVar6;
  ushort uVar7;
  char cVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  
  piVar4 = _DAT_08333674;
  iVar15 = *(int *)(param_1 + 0xc);
  func_0x0832a3d4(*param_1);
  if ((char)piVar4[6] != '\0') goto LAB_08333556;
  if (((*(char *)((int)piVar4 + 0xb) == '\0') || (*(char *)((int)piVar4 + 0xf) != '\0')) &&
     ((char)piVar4[3] == '\0')) {
    uVar12 = (uint)*(ushort *)(param_1 + 0x14);
    if (uVar12 == 1) {
      if ((char)(param_1[0x24] + -2) < '\x01') {
        param_1[0x24] = (char)*(ushort *)(param_1 + 0x14);
      }
      else {
        param_1[0x24] = param_1[0x24] + -2;
      }
    }
    else if (uVar12 == 2) {
      cVar8 = param_1[0x25] + -2;
      if (cVar8 < '\x01') {
        cVar8 = '\x01';
      }
      param_1[0x25] = cVar8;
    }
    else if (uVar12 == 3) {
      cVar8 = param_1[0x26] + -2;
      if (cVar8 < '\x01') {
        cVar8 = '\x01';
      }
      param_1[0x26] = cVar8;
    }
    uVar13 = (uint)*(ushort *)(param_1 + 0x16);
    uVar12 = (uVar12 & 0x7fff) << 1;
    uVar7 = (ushort)uVar12;
    if (uVar13 <= uVar12) {
      uVar7 = *(ushort *)(param_1 + 0x16);
    }
    *(ushort *)(param_1 + 0x14) = uVar7;
    if (*(char *)((int)piVar4 + 0xf) == '\0') goto LAB_08333556;
    if (param_1[0x39] == '\x02') {
      iVar11 = (uVar13 & 0x3f) << 2;
      if (param_1[0x14b] != '\0') {
        iVar11 = (uVar13 & 0x3f) << 1;
      }
    }
    else {
      iVar11 = 0xa0;
    }
    iVar14 = *(int *)(*(int *)(param_1 + 0xc) + 0x50);
    uVar6 = func_0x0833f620();
    iVar11 = func_0x08329b08(iVar11 + iVar14 & 0xfffffff,uVar6);
    if (iVar11 == 0) goto LAB_08333556;
LAB_08333552:
    uVar10 = 1;
  }
  else {
    if (*(int *)(iVar15 + 0x58) == *(int *)(iVar15 + 0x54)) {
      sVar1 = *(short *)(param_1 + 0x14);
      if (sVar1 == 1) {
        cVar8 = param_1[0x24] + '\x05';
        if ('\x14' < cVar8) {
          cVar8 = '\x14';
        }
        param_1[0x24] = cVar8;
        cVar8 = param_1[0x25] + -5;
        if (cVar8 < '\x01') {
          cVar8 = '\x01';
        }
      }
      else {
        if (sVar1 != 2) {
          if (sVar1 == 3) {
            cVar8 = param_1[0x26] + '\x05';
            goto LAB_0833357c;
          }
          func_0x08346b20(_DAT_0833367c,_DAT_08333678,0xb65,sVar1,param_4);
          goto LAB_08333522;
        }
        cVar8 = param_1[0x25] + '\x05';
        if ('\x14' < cVar8) {
          cVar8 = '\x14';
        }
      }
      param_1[0x25] = cVar8;
      cVar8 = param_1[0x26];
      param_1[0x26] = cVar8 + -5;
      if ((char)(cVar8 + -5) < '\x01') {
        uVar9 = 1;
LAB_0833351e:
        param_1[0x26] = uVar9;
      }
    }
    else {
      uVar12 = *piVar4 - *(int *)(iVar15 + 0x58) & 0xfffffff;
      if ((uVar12 == 0xc) || (uVar12 == 0x18)) {
        cVar8 = param_1[0x24] + -7;
        if (cVar8 < '\x01') {
          cVar8 = '\x01';
        }
        param_1[0x24] = cVar8;
        cVar8 = param_1[0x25] + -7;
        if (cVar8 < '\x01') {
          cVar8 = '\x01';
        }
        param_1[0x25] = cVar8;
        cVar8 = param_1[0x26] + '\a';
LAB_0833357c:
        param_1[0x26] = cVar8;
        if ('\x14' < cVar8) {
          uVar9 = 0x14;
          goto LAB_0833351e;
        }
      }
    }
LAB_08333522:
    *(int *)(iVar15 + 0x58) = *piVar4;
    bVar2 = param_1[0x24];
    bVar3 = param_1[0x26];
    uVar12 = (uint)(byte)param_1[0x25] + (uint)bVar2;
    bVar5 = func_0x083267f0();
    uVar13 = (uint)bVar3 + (uVar12 & 0xff) & 0xff;
    uVar13 = (uint)bVar5 - uVar13 * (bVar5 / uVar13) & 0xff;
    if (uVar13 < bVar2) goto LAB_08333552;
    if (uVar13 < (uVar12 & 0xff)) {
      uVar10 = 2;
    }
    else {
      uVar10 = 3;
    }
  }
  *(undefined2 *)(param_1 + 0x14) = uVar10;
LAB_08333556:
  *(int *)(iVar15 + 0x54) = *piVar4;
  return;
}


/* input 083335c8 function entry 083334b4 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_083334b4(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  byte bVar2;
  byte bVar3;
  int *piVar4;
  byte bVar5;
  undefined4 uVar6;
  ushort uVar7;
  char cVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  
  piVar4 = _DAT_08333674;
  iVar15 = *(int *)(param_1 + 0xc);
  func_0x0832a3d4(*param_1);
  if ((char)piVar4[6] != '\0') goto LAB_08333556;
  if (((*(char *)((int)piVar4 + 0xb) == '\0') || (*(char *)((int)piVar4 + 0xf) != '\0')) &&
     ((char)piVar4[3] == '\0')) {
    uVar12 = (uint)*(ushort *)(param_1 + 0x14);
    if (uVar12 == 1) {
      if ((char)(param_1[0x24] + -2) < '\x01') {
        param_1[0x24] = (char)*(ushort *)(param_1 + 0x14);
      }
      else {
        param_1[0x24] = param_1[0x24] + -2;
      }
    }
    else if (uVar12 == 2) {
      cVar8 = param_1[0x25] + -2;
      if (cVar8 < '\x01') {
        cVar8 = '\x01';
      }
      param_1[0x25] = cVar8;
    }
    else if (uVar12 == 3) {
      cVar8 = param_1[0x26] + -2;
      if (cVar8 < '\x01') {
        cVar8 = '\x01';
      }
      param_1[0x26] = cVar8;
    }
    uVar13 = (uint)*(ushort *)(param_1 + 0x16);
    uVar12 = (uVar12 & 0x7fff) << 1;
    uVar7 = (ushort)uVar12;
    if (uVar13 <= uVar12) {
      uVar7 = *(ushort *)(param_1 + 0x16);
    }
    *(ushort *)(param_1 + 0x14) = uVar7;
    if (*(char *)((int)piVar4 + 0xf) == '\0') goto LAB_08333556;
    if (param_1[0x39] == '\x02') {
      iVar11 = (uVar13 & 0x3f) << 2;
      if (param_1[0x14b] != '\0') {
        iVar11 = (uVar13 & 0x3f) << 1;
      }
    }
    else {
      iVar11 = 0xa0;
    }
    iVar14 = *(int *)(*(int *)(param_1 + 0xc) + 0x50);
    uVar6 = func_0x0833f620();
    iVar11 = func_0x08329b08(iVar11 + iVar14 & 0xfffffff,uVar6);
    if (iVar11 == 0) goto LAB_08333556;
LAB_08333552:
    uVar10 = 1;
  }
  else {
    if (*(int *)(iVar15 + 0x58) == *(int *)(iVar15 + 0x54)) {
      sVar1 = *(short *)(param_1 + 0x14);
      if (sVar1 == 1) {
        cVar8 = param_1[0x24] + '\x05';
        if ('\x14' < cVar8) {
          cVar8 = '\x14';
        }
        param_1[0x24] = cVar8;
        cVar8 = param_1[0x25] + -5;
        if (cVar8 < '\x01') {
          cVar8 = '\x01';
        }
      }
      else {
        if (sVar1 != 2) {
          if (sVar1 == 3) {
            cVar8 = param_1[0x26] + '\x05';
            goto LAB_0833357c;
          }
          func_0x08346b20(_DAT_0833367c,_DAT_08333678,0xb65,sVar1,param_4);
          goto LAB_08333522;
        }
        cVar8 = param_1[0x25] + '\x05';
        if ('\x14' < cVar8) {
          cVar8 = '\x14';
        }
      }
      param_1[0x25] = cVar8;
      cVar8 = param_1[0x26];
      param_1[0x26] = cVar8 + -5;
      if ((char)(cVar8 + -5) < '\x01') {
        uVar9 = 1;
LAB_0833351e:
        param_1[0x26] = uVar9;
      }
    }
    else {
      uVar12 = *piVar4 - *(int *)(iVar15 + 0x58) & 0xfffffff;
      if ((uVar12 == 0xc) || (uVar12 == 0x18)) {
        cVar8 = param_1[0x24] + -7;
        if (cVar8 < '\x01') {
          cVar8 = '\x01';
        }
        param_1[0x24] = cVar8;
        cVar8 = param_1[0x25] + -7;
        if (cVar8 < '\x01') {
          cVar8 = '\x01';
        }
        param_1[0x25] = cVar8;
        cVar8 = param_1[0x26] + '\a';
LAB_0833357c:
        param_1[0x26] = cVar8;
        if ('\x14' < cVar8) {
          uVar9 = 0x14;
          goto LAB_0833351e;
        }
      }
    }
LAB_08333522:
    *(int *)(iVar15 + 0x58) = *piVar4;
    bVar2 = param_1[0x24];
    bVar3 = param_1[0x26];
    uVar12 = (uint)(byte)param_1[0x25] + (uint)bVar2;
    bVar5 = func_0x083267f0();
    uVar13 = (uint)bVar3 + (uVar12 & 0xff) & 0xff;
    uVar13 = (uint)bVar5 - uVar13 * (bVar5 / uVar13) & 0xff;
    if (uVar13 < bVar2) goto LAB_08333552;
    if (uVar13 < (uVar12 & 0xff)) {
      uVar10 = 2;
    }
    else {
      uVar10 = 3;
    }
  }
  *(undefined2 *)(param_1 + 0x14) = uVar10;
LAB_08333556:
  *(int *)(iVar15 + 0x54) = *piVar4;
  return;
}


/* input 08333650 function entry 083334b4 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_083334b4(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  short sVar1;
  byte bVar2;
  byte bVar3;
  int *piVar4;
  byte bVar5;
  undefined4 uVar6;
  ushort uVar7;
  char cVar8;
  undefined1 uVar9;
  undefined2 uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  
  piVar4 = _DAT_08333674;
  iVar15 = *(int *)(param_1 + 0xc);
  func_0x0832a3d4(*param_1);
  if ((char)piVar4[6] != '\0') goto LAB_08333556;
  if (((*(char *)((int)piVar4 + 0xb) == '\0') || (*(char *)((int)piVar4 + 0xf) != '\0')) &&
     ((char)piVar4[3] == '\0')) {
    uVar12 = (uint)*(ushort *)(param_1 + 0x14);
    if (uVar12 == 1) {
      if ((char)(param_1[0x24] + -2) < '\x01') {
        param_1[0x24] = (char)*(ushort *)(param_1 + 0x14);
      }
      else {
        param_1[0x24] = param_1[0x24] + -2;
      }
    }
    else if (uVar12 == 2) {
      cVar8 = param_1[0x25] + -2;
      if (cVar8 < '\x01') {
        cVar8 = '\x01';
      }
      param_1[0x25] = cVar8;
    }
    else if (uVar12 == 3) {
      cVar8 = param_1[0x26] + -2;
      if (cVar8 < '\x01') {
        cVar8 = '\x01';
      }
      param_1[0x26] = cVar8;
    }
    uVar13 = (uint)*(ushort *)(param_1 + 0x16);
    uVar12 = (uVar12 & 0x7fff) << 1;
    uVar7 = (ushort)uVar12;
    if (uVar13 <= uVar12) {
      uVar7 = *(ushort *)(param_1 + 0x16);
    }
    *(ushort *)(param_1 + 0x14) = uVar7;
    if (*(char *)((int)piVar4 + 0xf) == '\0') goto LAB_08333556;
    if (param_1[0x39] == '\x02') {
      iVar11 = (uVar13 & 0x3f) << 2;
      if (param_1[0x14b] != '\0') {
        iVar11 = (uVar13 & 0x3f) << 1;
      }
    }
    else {
      iVar11 = 0xa0;
    }
    iVar14 = *(int *)(*(int *)(param_1 + 0xc) + 0x50);
    uVar6 = func_0x0833f620();
    iVar11 = func_0x08329b08(iVar11 + iVar14 & 0xfffffff,uVar6);
    if (iVar11 == 0) goto LAB_08333556;
LAB_08333552:
    uVar10 = 1;
  }
  else {
    if (*(int *)(iVar15 + 0x58) == *(int *)(iVar15 + 0x54)) {
      sVar1 = *(short *)(param_1 + 0x14);
      if (sVar1 == 1) {
        cVar8 = param_1[0x24] + '\x05';
        if ('\x14' < cVar8) {
          cVar8 = '\x14';
        }
        param_1[0x24] = cVar8;
        cVar8 = param_1[0x25] + -5;
        if (cVar8 < '\x01') {
          cVar8 = '\x01';
        }
      }
      else {
        if (sVar1 != 2) {
          if (sVar1 == 3) {
            cVar8 = param_1[0x26] + '\x05';
            goto LAB_0833357c;
          }
          func_0x08346b20(_DAT_0833367c,_DAT_08333678,0xb65,sVar1,param_4);
          goto LAB_08333522;
        }
        cVar8 = param_1[0x25] + '\x05';
        if ('\x14' < cVar8) {
          cVar8 = '\x14';
        }
      }
      param_1[0x25] = cVar8;
      cVar8 = param_1[0x26];
      param_1[0x26] = cVar8 + -5;
      if ((char)(cVar8 + -5) < '\x01') {
        uVar9 = 1;
LAB_0833351e:
        param_1[0x26] = uVar9;
      }
    }
    else {
      uVar12 = *piVar4 - *(int *)(iVar15 + 0x58) & 0xfffffff;
      if ((uVar12 == 0xc) || (uVar12 == 0x18)) {
        cVar8 = param_1[0x24] + -7;
        if (cVar8 < '\x01') {
          cVar8 = '\x01';
        }
        param_1[0x24] = cVar8;
        cVar8 = param_1[0x25] + -7;
        if (cVar8 < '\x01') {
          cVar8 = '\x01';
        }
        param_1[0x25] = cVar8;
        cVar8 = param_1[0x26] + '\a';
LAB_0833357c:
        param_1[0x26] = cVar8;
        if ('\x14' < cVar8) {
          uVar9 = 0x14;
          goto LAB_0833351e;
        }
      }
    }
LAB_08333522:
    *(int *)(iVar15 + 0x58) = *piVar4;
    bVar2 = param_1[0x24];
    bVar3 = param_1[0x26];
    uVar12 = (uint)(byte)param_1[0x25] + (uint)bVar2;
    bVar5 = func_0x083267f0();
    uVar13 = (uint)bVar3 + (uVar12 & 0xff) & 0xff;
    uVar13 = (uint)bVar5 - uVar13 * (bVar5 / uVar13) & 0xff;
    if (uVar13 < bVar2) goto LAB_08333552;
    if (uVar13 < (uVar12 & 0xff)) {
      uVar10 = 2;
    }
    else {
      uVar10 = 3;
    }
  }
  *(undefined2 *)(param_1 + 0x14) = uVar10;
LAB_08333556:
  *(int *)(iVar15 + 0x54) = *piVar4;
  return;
}


/* input 0833a2b0 function entry 0833a180 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0833a180(void)

{
  byte bVar1;
  ushort uVar2;
  byte *pbVar3;
  uint uVar4;
  int iVar5;
  undefined4 in_r3;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar5 = _DAT_0833a2d8;
  iVar8 = _DAT_0833a2d4;
  pbVar3 = _DAT_0833a2d0;
  if (_DAT_0833a2d0[0x20] == 0) {
    iVar8 = (uint)*_DAT_0833a2d0 * 0x1b4 + _DAT_0833a2d4;
    iVar7 = *(int *)(iVar8 + 0x568);
    *(uint *)(_DAT_0833a2d8 + 0x1b4) =
         *(uint *)(_DAT_0833a2d8 + 0x1b4) & 0xf000ffff |
         (*(uint *)(_DAT_0833a2d0 + 0x24) & 0xfff) << 0x10;
    if ((*(ushort *)(iVar5 + 0x600) & 0x1831) != 0) {
      uVar2 = *(ushort *)(iVar5 + 0x610);
      bVar1 = *(byte *)(iVar8 + 0x6ce);
      func_0x0833f660(*(int *)(iVar8 + 0x568) + 0x48,*(undefined1 *)(iVar8 + 0x55c),
                      *(ushort *)(iVar5 + 0x600),iVar5,in_r3);
      *(undefined1 *)(iVar8 + 0x5be) = 0;
      uVar4 = func_0x0833f4f4();
      uVar6 = *(undefined4 *)(_DAT_0833a2dc + 4);
      *(uint *)(iVar8 + 0x5b4) = uVar4 & 0xffffffc;
      *(undefined4 *)(iVar7 + 0x50) = uVar6;
      *(char *)(iVar8 + 0x6cd) = *(char *)(iVar8 + 0x6cd) + '\x01';
      if ((uint)bVar1 != (uVar2 & 0x3ff) >> 9) {
        *(byte *)(iVar8 + 0x6ce) = (byte)(((uint)uVar2 << 0x16) >> 0x1f);
        *(char *)(iVar8 + 0x6cf) = *(char *)(iVar8 + 0x6cf) + '\x01';
      }
    }
    func_0x0833fbec();
    iVar8 = _DAT_0833a2d8;
    *(uint *)(_DAT_0833a2d8 + 0x668) = *(uint *)(_DAT_0833a2d8 + 0x668) & 0xfffff000 | 0x4e2;
    *(undefined4 *)(iVar8 + 0x1a0) = 0xeb;
    *(undefined1 *)(iVar8 + 0x1a4) = 1;
    pbVar3[0x20] = 1;
  }
  else if (_DAT_0833a2d0[0x20] == 1) {
    bVar1 = *_DAT_0833a2d0;
    iVar7 = (uint)bVar1 * 0x1b4 + _DAT_0833a2d4;
    iVar9 = *(int *)(iVar7 + 0x568);
    *(uint *)(_DAT_0833a2d8 + 0x668) = *(uint *)(_DAT_0833a2d8 + 0x668) & 0xfffff000;
    uVar6 = _DAT_0833a2e4;
    if (((*(ushort *)(iVar5 + 0x600) & 0x1831) == 0) && (*(byte *)(iVar7 + 0x6cf) < 2)) {
      if (10 < *(byte *)(iVar7 + 0x6cd)) {
        *(byte *)(iVar7 + 0x6cc) = (byte)*(ushort *)(iVar5 + 0x600) & 0x31;
        func_0x08346e70(1,uVar6);
      }
    }
    else {
      iVar8 = (uint)bVar1 * 0x1b4 + iVar8;
      iVar5 = func_0x08342d58(*(undefined1 *)(iVar8 + 0x55c),0,1);
      if (iVar5 != 0) {
        func_0x08346e70(1,_DAT_0833a2e0,0);
        *(undefined1 *)(iVar8 + 0x55f) = 0x10;
        func_0x08342c2c(iVar5);
        *(undefined1 *)(iVar8 + 0x6cc) = 0;
      }
    }
    func_0x0833fbec();
    *(byte *)(iVar9 + 0x25) = *(byte *)(iVar9 + 0x25) & 0xfe | pbVar3[0x28] & 1;
    pbVar3[0x1c] = 0xff;
    pbVar3[0x1d] = 0;
    pbVar3[0x1e] = 0;
    pbVar3[0x1f] = 0;
  }
  return;
}


/* input 0833ad2e function entry 0833abd0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0833abd0(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  byte *pbVar5;
  int iVar6;
  undefined1 *puVar7;
  int iVar8;
  undefined4 uVar9;
  int in_r3;
  int iVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined2 uStack_2c;
  
  iVar6 = _DAT_0833ae2c;
  pbVar5 = _DAT_0833ae28;
  uVar11 = (uint)*_DAT_0833ae28;
  iVar10 = *(int *)(in_r3 * uVar11 + _DAT_0833ae2c + 0x568);
  iVar13 = iVar10 + 0x48;
  func_0x0833f68c(iVar13);
  uVar3 = *(ushort *)(_DAT_0833ae30 + 0x600);
  *_DAT_0833ae34 = *(undefined1 *)(_DAT_0833ae30 + 0x19e);
  if ((int)((uint)uVar3 << 0x1b) < 0) {
    *_DAT_0833ae38 = *_DAT_0833ae38 + 1;
  }
  if (((int)((uint)uVar3 << 0x1f) < 0) && ((*(ushort *)(_DAT_0833ae30 + 0x608) & 0xc3) == 0)) {
    iVar8 = func_0x0833fa98();
    *(int *)(iVar6 + 0x204) = iVar8;
    *(undefined1 *)(iVar6 + 0x235) = 1;
    func_0x083261fc(*(undefined4 *)(iVar6 + 0x208));
    func_0x08320148(iVar10 + 6,iVar8 + 0x28,6);
    func_0x08347020(*(undefined4 *)(iVar10 + 6));
    uVar1 = *(undefined1 *)(iVar8 + 0x26);
    *(undefined1 *)(_DAT_0833ae3c + 0x35d) = uVar1;
    *(undefined1 *)(*(int *)(uVar11 * 0x1b4 + iVar6 + 0x560) + 9) = uVar1;
    func_0x0833f638(*(undefined4 *)(iVar8 + 0x22),iVar10 + 0x4c,iVar13);
    sVar4 = *(short *)(iVar10 + 0x48);
    if ((ushort)(sVar4 + 0x271U) < 0x9c4) {
      *(short *)(iVar10 + 0x48) = sVar4 + 0x271;
    }
    else {
      *(short *)(iVar10 + 0x48) = sVar4 + -0x753;
      *(int *)(iVar10 + 0x4c) = *(int *)(iVar10 + 0x4c) + 4;
    }
    func_0x0833f68c(iVar13);
    *(undefined1 *)(iVar10 + 5) = 1;
    func_0x083258ac(iVar10,iVar10 + 6);
    func_0x08320148(iVar10 + 0x14,iVar8 + 0x36,0x10);
    puVar7 = _DAT_0833ae40;
    uVar1 = *(undefined1 *)(iVar8 + 0x27);
    *(undefined1 *)(iVar10 + 0x24) = uVar1;
    *puVar7 = uVar1;
    *(undefined4 *)(iVar10 + 0x38) = *(undefined4 *)(iVar8 + 0x62);
    *(undefined1 *)(iVar10 + 0x3c) = *(undefined1 *)(iVar8 + 0x66);
    func_0x08320148(iVar10 + 0xc,iVar8 + 0x67,8);
    iVar14 = iVar8 + 0x54;
    uStack_34 = 0;
    uStack_30 = 0;
    uStack_2c = 0;
    iVar13 = func_0x08347130(&uStack_34,iVar14,10);
    iVar15 = uVar11 * 0x1b4 + 0x5c8;
    if (iVar13 != 0) {
      iVar13 = func_0x08347130(&uStack_34,iVar8 + 0x46,10);
      if (iVar13 != 0) {
        *(byte *)(iVar10 + 0x25) = *(byte *)(iVar10 + 0x25) | 1;
        func_0x08320148(iVar10 + 0x26,iVar8 + 0x46,10);
      }
      *(undefined2 *)(_DAT_0833ae44 + uVar11 * 0x1b4 + 8) = 0x101;
      *(undefined4 *)(uVar11 * 0x1b4 + iVar6 + 0x5c4) = *(undefined4 *)(iVar8 + 0x50);
      func_0x08320148(iVar6 + iVar15,iVar14,10);
    }
    iVar12 = uVar11 * 0x1b4 + iVar6;
    *(undefined4 *)(iVar10 + 0x60) = *(undefined4 *)(iVar8 + 0x5e);
    *(undefined4 *)(iVar12 + 0x5c4) = *(undefined4 *)(iVar8 + 0x50);
    func_0x08320148(iVar6 + iVar15,iVar14,10);
    *(byte *)(iVar6 + 0x154) = *(byte *)(iVar6 + 0x154) & 0xfb | 8;
    uVar9 = func_0x0833f620();
    *(undefined4 *)(iVar6 + 0x220) = uVar9;
    iVar13 = func_0x08347130(_DAT_0833ae48,iVar8 + 0x28,6);
    *(undefined1 *)(iVar6 + 0x341) = 1;
    iVar14 = *(int *)(iVar12 + 0x560);
    *(bool *)(iVar6 + 0x33f) = iVar13 == 0;
    *(undefined4 *)(iVar12 + 0x5b4) = *(undefined4 *)(iVar6 + 0x220);
    *(byte *)(iVar14 + 8) = *(byte *)(iVar14 + 8) | 0x20;
    *(undefined4 *)(iVar8 + 0x22) = *(undefined4 *)(iVar10 + 0x4c);
    func_0x0833ab78();
    func_0x08342b10(uVar11 * 0x1b4 + 0x55c + iVar6);
    func_0x083470c0(_DAT_0833ae4c,0,0x6c);
    *(undefined1 *)(_DAT_0833ae30 + 0x680) = 0;
    pbVar5[0x14] = 0;
    pbVar5[0x15] = 0;
    pbVar5[0x16] = 0;
    pbVar5[0x17] = 0;
    pbVar5[0x1c] = 0xff;
    pbVar5[0x1d] = 0;
    pbVar5[0x1e] = 0;
    pbVar5[0x1f] = 0;
  }
  else {
    func_0x0833fbec();
    func_0x0833fb7c();
    *(undefined1 *)(_DAT_0833ae30 + 0x680) = 0;
    func_0x0833a7d4();
    bVar2 = *(byte *)(iVar6 + 0x154);
    pbVar5[0x14] = 0;
    pbVar5[0x15] = 0;
    pbVar5[0x16] = 0;
    pbVar5[0x17] = 0;
    *(byte *)(iVar6 + 0x154) = bVar2 & 0xfb | 2;
    pbVar5[0x1c] = 0xff;
    pbVar5[0x1d] = 0;
    pbVar5[0x1e] = 0;
    pbVar5[0x1f] = 0;
  }
  return;
}


/* input 0833b73c function entry 0833b62c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0833b62c(void)

{
  char cVar1;
  ushort uVar2;
  bool bVar3;
  byte *pbVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  ushort *puVar10;
  char *pcVar11;
  undefined2 *puVar12;
  uint uVar13;
  undefined1 uVar14;
  byte bVar15;
  undefined1 *puVar16;
  undefined4 uVar17;
  ushort uVar18;
  int iVar19;
  uint uVar20;
  bool bVar21;
  uint uStack_30;
  uint uStack_2c;
  
  pbVar4 = _DAT_0833b8fc;
  puVar16 = *(undefined1 **)(_DAT_0833b8fc + 0x228);
  iVar19 = *(int *)(puVar16 + 0xc);
  if (((*(short *)(puVar16 + 0xc0) == 0) || (_DAT_0833b8fc[0x33f] != 0)) ||
     (_DAT_0833b8fc[0x2b9] != 2)) {
    bVar21 = false;
    bVar3 = bVar21;
  }
  else {
    uVar17 = *(undefined4 *)(puVar16 + 0xb4);
    uVar5 = func_0x0833f620();
    iVar6 = func_0x08329b08(uVar17,uVar5);
    if (iVar6 != 0) {
      uVar17 = *(undefined4 *)(pbVar4 + 0x170);
      uVar5 = func_0x0833f620();
      iVar6 = func_0x08329b08(uVar17,uVar5);
      if (iVar6 == 0) {
        bVar21 = true;
        bVar3 = false;
        goto LAB_0833b668;
      }
    }
    bVar21 = false;
    bVar3 = true;
  }
LAB_0833b668:
  iVar8 = iRam0833bf14;
  iVar7 = iRam0833bbb4;
  iVar6 = _DAT_0833b900;
  switch(*(undefined1 *)(_DAT_0833b900 + 0x24)) {
  case 0:
    func_0x08343cf0(puVar16);
    uVar9 = (*(uint *)(iRam0833b904 + 0x1b4) & 0xfffffff) >> 0x10;
    if (((pbVar4[0x2b9] == 4) || (pbVar4[0x31c] != 0 || puVar16[0x62] != '\0')) ||
       (uVar13 = func_0x0833f500(), 0x5aa < uVar13)) {
      bVar15 = 0;
    }
    else {
      bVar15 = *(byte *)(iVar19 + 0x25) & 1;
    }
    if ((bVar15 != 0) && (!bVar21)) {
      func_0x0833f708(iVar19 + 0x48,&uStack_30);
      uStack_30 = uStack_30 & 0xffffffc;
      func_0x08343f64(iVar19);
      pbVar4[0x31c] = 1;
    }
    iVar7 = iRam0833b904;
    if (pbVar4[0x31c] == 0) {
      *(uint *)(iRam0833b904 + 0x700) = *(uint *)(iRam0833b904 + 0x700) & 0xffffff7f;
      bVar15 = pbVar4[0x2b9];
      *(undefined1 *)(iVar6 + 0x25) = 0;
      if (bVar15 != 4) {
        *(undefined4 *)(iVar7 + 0x184) = *(undefined4 *)(puVar16 + 4);
        if (puVar16[0x62] == '\0') {
          uVar13 = (uint)*(ushort *)(puVar16 + 0x60);
          if (pbVar4[800] == 1) {
            if (*(short *)(puVar16 + 0xc0) == 0) {
              uVar20 = 100;
            }
            else {
              uVar20 = func_0x0832d188(uVar9);
            }
            if ((100 < *(ushort *)(puVar16 + 0x60)) || (*(int *)(puVar16 + 0x5c) != 0)) {
              uVar13 = uVar20;
            }
            if (bVar3) {
              uVar13 = 5;
            }
            else {
              uVar13 = uVar13 + uVar9 & 0xfff;
            }
          }
          else {
            if ((0x32 < uVar13) || (*(int *)(puVar16 + 0x5c) != 0)) {
              if (bVar3) {
                uVar13 = 0;
              }
              else {
                uVar13 = func_0x0832d188(uVar9,0);
              }
            }
            uVar13 = uVar13 + uVar9;
          }
          uVar13 = *(uint *)(iRam0833b904 + 0x1b4) & 0xf000ffff | (uVar13 & 0xfff) << 0x10;
code_r0x0833b7ee:
          iVar19 = iRam0833b904;
          *(uint *)(iRam0833b904 + 0x1b4) = uVar13;
          *(undefined4 *)(iVar19 + 0x184) = *(undefined4 *)(puVar16 + 4);
        }
        else {
          puVar16[0x62] = 0;
          uVar17 = *(undefined4 *)(puVar16 + 0xb8);
          *(undefined1 *)(iVar6 + 0x25) = 1;
          uVar5 = func_0x0833f620();
          iVar19 = func_0x08329b08(uVar17,uVar5);
          if (((iVar19 == 0) && (*(short *)(puVar16 + 0xc0) != 0)) &&
             ((*(int *)(puVar16 + 0x5c) != 0 || (*(short *)(puVar16 + 0x60) != 0)))) {
            func_0x08326a70(puVar16);
            goto code_r0x0833b842;
          }
          uVar13 = (uint)*(ushort *)(puVar16 + 0x60);
          if ((1999 < uVar13) || (*(int *)(puVar16 + 0x5c) != 0)) {
            uVar13 = func_0x0832d188(uVar9,1);
          }
          iVar19 = iRam0833b904;
          *(uint *)(iRam0833b904 + 0x1b4) =
               *(uint *)(iRam0833b904 + 0x1b4) & 0xf000ffff | (uVar13 + uVar9 & 0xfff) << 0x10;
        }
        *(undefined4 *)(iVar19 + 0x1a0) = 0xe3;
        *(undefined1 *)(iVar19 + 0x1a4) = 1;
code_r0x0833b842:
        *(undefined4 *)(iVar6 + 0x1c) = 6;
        pcVar11 = pcRam0833b908;
        *(undefined1 *)(iVar6 + 0x24) = 1;
        cVar1 = *pcVar11;
        *(uint *)(iVar6 + 0x20) = uVar9;
        if (cVar1 == '\0') {
          return;
        }
        func_0x08325988(0xe,uRam0833b90c);
        return;
      }
      uVar13 = func_0x0833f620();
      cVar1 = puVar16[0x62];
      *(uint *)(iVar6 + 0x20) = uVar9;
      if (cVar1 != '\0') {
        uVar20 = uVar13 + 0x50 & 0xfffffff;
        puVar16[0x62] = 0;
        *(undefined1 *)(iVar6 + 0x25) = 0;
        iVar7 = func_0x08329b08(*(undefined4 *)(pbVar4 + 699),uVar20);
        if (iVar7 == 0) {
          uVar13 = uVar20;
        }
        *(uint *)(pbVar4 + 0x310) = uVar13;
      }
      func_0x08347010();
      if (pbVar4[0x2b9] != 4) goto code_r0x0833b784;
      uVar13 = func_0x0833f500();
      if ((0x271 < uVar13) &&
         (iVar7 = func_0x0833f500(),
         (int)(((*(uint *)(iRam0833b904 + 0x1b4) & 0xfffffff) >> 0x10) +
               (uint)*(ushort *)(iRam0833b904 + 0x15e) + 0x14) < 0x9c4 - iVar7)) {
        uVar13 = *(uint *)(iRam0833b904 + 0x1b4) & 0xf000ffff | 0x50000;
        goto code_r0x0833b7ee;
      }
      if (pbVar4[0x31d] == 0) {
        uVar9 = func_0x0833f500();
        if (uVar9 < 0x272) {
          uVar9 = func_0x0833f4f4();
          uVar9 = uVar9 & 0xffffffc;
        }
        else {
          uVar9 = func_0x0833f620();
        }
        func_0x08343f64(iVar19,uVar9);
      }
    }
    else {
      *(uint *)(iVar6 + 0x20) = uVar9;
    }
    goto code_r0x0833b6fc;
  case 1:
    *(uint *)(iRam0833bbb4 + 0x1b4) =
         *(uint *)(iRam0833bbb4 + 0x1b4) & 0xf000ffff |
         (*(uint *)(_DAT_0833b900 + 0x20) & 0xfff) << 0x10;
    func_0x0832593c(0xe);
    func_0x08326704(0xc4,0xaa);
    *(uint *)(iVar7 + 0xac) = *(uint *)(iVar7 + 0xac) & 0xfffffff7;
    if (pbVar4[0x29c] == 0) {
      uVar18 = *(ushort *)(iVar7 + 0x600);
      func_0x08331ee4(puVar16,uVar18);
    }
    else {
      uVar18 = 0;
      func_0x0833f660(*(int *)(puVar16 + 0xc) + 0x48,*puVar16);
      func_0x083455c8(puVar16 + 0x118);
      pbVar4[800] = 0;
      *(undefined4 *)(puVar16 + 0x58) = *(undefined4 *)(pbVar4 + 0x198);
      func_0x0833fbec();
      pbVar4[0x29c] = 0;
    }
    if (((*(char *)(iVar6 + 0x25) != '\0') && (*(short *)(puVar16 + 0xc0) != 0)) &&
       ((uVar18 & 0xc) != 0)) {
      pbVar4[800] = 1;
    }
    uVar9 = (uint)*pbVar4;
    if ((((uVar9 != 0xff) &&
         (pcVar11 = *(char **)(pbVar4 + uVar9 * 0x1b4 + 0x5f4), pcVar11 != (char *)0x0)) &&
        (*pcVar11 != '\0')) &&
       ((pcVar11[0x21] != '\0' || ((*(uint *)(pbVar4 + 0xd10) < 4 && (pbVar4[0xd1d] == uVar9)))))) {
      func_0x08347010();
      func_0x08320148(iVar19 + 6,uRam0833bbb8);
      func_0x08320148(iVar19,uRam0833bbbc,5);
code_r0x0833b784:
      *(undefined4 *)(iVar6 + 0x1c) = 0xff;
      *(undefined4 *)(iVar6 + 0x14) = 0;
      return;
    }
    if ((bVar21) && ((pbVar4[800] != 0 || (puVar16[0x62] != '\0')))) {
      uVar14 = 0;
      goto code_r0x0833b6fe;
    }
    func_0x0833fb7c();
    iVar7 = func_0x08326c7c();
    if ((iVar7 == 0) && (iVar7 = func_0x08347030(), iVar7 != 0)) {
      return;
    }
  case 7:
    iVar7 = func_0x08326c7c();
    if (((iVar7 == 0) || (puVar16[0x187] == '\0')) ||
       ((iVar7 = func_0x0832636c(uRam0833bbc0), iVar7 == 0 &&
        (((iVar7 = func_0x0832636c(uRam0833bbc4), iVar7 == 0 &&
          (iVar7 = func_0x0832636c(uRam0833bbc8), iVar7 == 0)) && (*(int *)(pbVar4 + 0x2ac) == 0))))
       )) {
code_r0x0833ba60:
      iVar8 = func_0x08326c7c();
      iVar7 = iRam0833bbb4;
      if (iVar8 != 0) {
        *(uint *)(iRam0833bbb4 + 0x668) = *(uint *)(iRam0833bbb4 + 0x668) & 0xfffff000;
        iVar8 = iRam0833bbd8;
        if ((((*(ushort *)(iVar7 + 0x600) & 0x1831) != 0) &&
            ((int)((uint)*(ushort *)(iVar7 + 0x608) << 0x19) < 0)) &&
           (((int)((uint)*(ushort *)(iVar7 + 0x610) << 0x17) < 0 &&
            (*(char *)(iRam0833bbcc + 0x11) == '\x01')))) {
          *(int *)(iVar7 + 0x184) = iRam0833bbd8;
          uVar9 = func_0x0833b3d8(puVar16);
          if (uVar9 == 0x60) {
            pbVar4[0x29a] = pbVar4[0x29a] + 1;
            *(undefined4 *)(iVar8 + 4) = *(undefined4 *)(pbVar4 + 0x2ac);
            func_0x08346fb0();
          }
          else {
            func_0x08346348(*(undefined2 *)(puVar16 + 0x114));
          }
          *(undefined1 *)(iVar8 + 0xd) = 0;
          func_0x08320148(iVar19 + 6,uRam0833bbd0);
          func_0x08320148(iVar19,uRam0833bbd4,5);
          *(undefined1 *)(iVar19 + 0x24) = 0xd;
          iVar19 = iRam0833bbb4;
          *(uint *)(iRam0833bbb4 + 0x1a0) = uVar9 & 0xff | 0xf;
          *(undefined1 *)(iVar19 + 0x1a4) = 1;
          *(undefined4 *)(iVar6 + 0x1c) = 6;
          *(undefined1 *)(iVar6 + 0x24) = 3;
          func_0x0833fbec();
          return;
        }
        func_0x0833fbec();
      }
code_r0x0833bb1a:
      iVar19 = func_0x08347030();
      if (iVar19 != 0) {
        return;
      }
code_r0x0833b6fc:
      uVar14 = 3;
code_r0x0833b6fe:
      *(undefined1 *)(iVar6 + 0x24) = uVar14;
      aux_0833b62c();
      return;
    }
    puVar16[0x187] = 0;
    iVar19 = iRam0833bbb4;
    *(uint *)(iRam0833bbb4 + 0x668) = *(uint *)(iRam0833bbb4 + 0x668) & 0xfffff000 | 0x4e2;
    *(undefined4 *)(iVar19 + 0x1a0) = 0xeb;
    *(undefined1 *)(iVar19 + 0x1a4) = 1;
    uVar14 = 6;
    *(undefined4 *)(iVar6 + 0x1c) = 6;
code_r0x0833ba3e:
    *(undefined1 *)(iVar6 + 0x24) = uVar14;
    break;
  case 2:
    goto code_r0x0833bb1a;
  case 3:
    func_0x08320148(iVar19 + 6,uRam0833bbd0);
    func_0x08320148(iVar19,uRam0833bbd4,5);
    if (*(short *)(puVar16 + 0xc0) != 0) {
      if (pbVar4[0x2b9] == 4) {
        if (*(ushort *)(puVar16 + 0x60) < 0x191) {
          uVar9 = *(int *)(iVar6 + 0x20) + (uint)*(ushort *)(puVar16 + 0x60);
        }
        else {
          uVar9 = *(int *)(iVar6 + 0x20) + 400;
        }
      }
      else {
        if (((pbVar4[0x2b9] != 2) || (pbVar4[800] == 0)) || (!bVar3)) goto code_r0x0833bb6a;
        uVar9 = *(int *)(iVar6 + 0x20) + 0x55;
      }
      *(uint *)(iRam0833bbb4 + 0x1b4) =
           *(uint *)(iRam0833bbb4 + 0x1b4) & 0xf000ffff | (uVar9 & 0xfff) << 0x10;
    }
code_r0x0833bb6a:
    *(undefined1 *)(*(int *)(puVar16 + 0xc) + 0x24) = 0xd;
    iVar19 = iRam0833bbb4;
    *(uint *)(iRam0833bbb4 + 0x668) = *(uint *)(iRam0833bbb4 + 0x668) & 0xfffff000 | 0x753;
    *(int *)(iVar19 + 0x184) = iRam0833bbd8;
    *(undefined4 *)(iVar19 + 0x1a0) = 0xef;
    *(undefined1 *)(iVar19 + 0x1a4) = 1;
    *(undefined4 *)(iVar6 + 0x1c) = 6;
    uVar14 = 4;
    goto code_r0x0833ba3e;
  case 4:
    if ((pbVar4[0x2b9] == 4) || (pbVar4[0x2b9] == 2)) {
      *(uint *)(iRam0833beec + 0x1b4) =
           *(uint *)(iRam0833beec + 0x1b4) & 0xf000ffff |
           (*(uint *)(_DAT_0833b900 + 0x20) & 0xfff) << 0x10;
    }
    iVar7 = iRam0833beec;
    *(uint *)(iRam0833beec + 0x668) = *(uint *)(iRam0833beec + 0x668) & 0xfffff000;
    puVar12 = puRam0833bef0;
    *(undefined4 *)(puRam0833bef0 + 2) = *(undefined4 *)(iVar19 + 0x4c);
    *puVar12 = *(undefined2 *)(iVar19 + 0x48);
    uVar18 = *(ushort *)(iVar7 + 0x600);
    uVar9 = uVar18 & 1;
    bVar21 = (uVar18 & 1) != 0;
    if (bVar21) {
      puVar12 = (undefined2 *)(uint)*(ushort *)(iVar7 + 0x608);
    }
    uVar2 = *(ushort *)(iVar7 + 0x610);
    if (bVar21) {
      uVar9 = ((uint)puVar12 & 7) >> 2;
    }
    *puRam0833bef4 = 0;
    if ((uVar2 & 0x200) != 0) {
      if ((*pcRam0833bef8 != '\0') && (uVar9 != 0)) {
        iVar7 = func_0x08326c7c();
        if (iVar7 == 0) {
          func_0x08326c9c();
        }
        puVar10 = (ushort *)func_0x0833fb34();
        pcVar11 = pcRam0833befc;
        iVar7 = iRam0833beec;
        iVar8 = (uint)*puVar10 + (int)puVar10;
        uVar5 = uRam0833bf00;
        if (*pcRam0833befc == '\x1d') {
          *(undefined4 *)(iVar19 + 0x38) = *(undefined4 *)(iVar8 + 8);
          uVar5 = uRam0833bf00;
          *(undefined1 *)(iVar19 + 0x3c) = *(undefined1 *)(iVar8 + 0xc);
        }
        *(uint *)(iVar7 + 0x700) = *(uint *)(iVar7 + 0x700) & 0xffffff7f;
        func_0x08320148(iVar19 + 6,uVar5);
        func_0x08320148(iVar19,uRam0833bf04,5);
        pbVar4[0x31c] = 0;
        *(undefined4 *)(iVar6 + 0x1c) = 6;
        *(undefined1 *)(iVar6 + 0x24) = 1;
        *(undefined4 *)(iVar7 + 0x184) = *(undefined4 *)(puVar16 + 4);
        *(char *)(*(int *)(puVar16 + 0xc) + 0x24) = *pcVar11;
        *(undefined4 *)(iVar7 + 0x1a0) = 0xe3;
        *(undefined1 *)(iVar7 + 0x1a4) = 1;
        func_0x08320148(&uStack_30,iVar8,8);
        func_0x0833fbec();
        if ((uVar18 & 1) == 0) {
          return;
        }
        if (*pcRam0833bf08 == '\0') {
          func_0x0832f9a4();
        }
        func_0x0832e3e8(uStack_30,uStack_2c,0);
        return;
      }
      if ((uVar2 & 0x200) != 0) {
        uVar18 = 4;
        *(short *)(iRam0833bf0c + 0x10) = *(short *)(iRam0833bf0c + 0x10) + 1;
        *(undefined1 *)(iRam0833bf10 + 0x11) = 0;
      }
    }
    if ((uVar18 & 0x1831) == 0) {
      pbVar4[0x31c] = 0;
      pbVar4[0x31d] = 0;
    }
    else {
      pbVar4[0x31c] = 1;
      pbVar4[0x31d] = 1;
      if (pbVar4[0x2b9] == 4) {
        func_0x0833f660(*(int *)(puVar16 + 0xc) + 0x48,*puVar16);
      }
      if (pbVar4[0x341] != 0) {
        *(undefined4 *)(*(int *)(*(int *)(pbVar4 + 0x228) + 0xc) + 0x60) = 16000;
        pbVar4[0x341] = 0;
        pbVar4[0x342] = 1;
      }
    }
    func_0x083320e8(puVar16,uVar18);
    iVar7 = iRam0833bf10;
    if (((*(char *)(iRam0833bf10 + 0xe) != '\0') || (2 < *(uint *)(pbVar4 + 0x330))) &&
       (pbVar4[0xe4f] == 1)) {
      pbVar4[0xe4f] = 0;
    }
    bVar15 = *(byte *)(iVar7 + 0x11);
    if ((bVar15 & 2) == 0) {
      func_0x08347010();
      func_0x08320148(iVar19 + 6,uRam0833bf00);
      func_0x08320148(iVar19,uRam0833bf04,5);
      *(uint *)(iVar6 + 0x14) = bVar15 & 2;
      *(undefined4 *)(iVar6 + 0x1c) = 0xff;
    }
    else {
      uVar9 = func_0x0833b0f8(puVar16);
      if (uVar9 == 0x60) {
        pbVar4[0x29a] = pbVar4[0x29a] + 1;
        *(undefined4 *)(iRam0833bf14 + 0x358) = *(undefined4 *)(pbVar4 + 0x2ac);
        if (pbVar4[0xe4e] != 0) {
          pbVar4[0xe4f] = 1;
        }
      }
      func_0x08346fb0(uVar9);
      iVar19 = iRam0833beec;
      *(uint *)(iRam0833beec + 0x1a0) = uVar9 & 0xff | 7;
      *(undefined1 *)(iVar19 + 0x1a4) = 1;
      *(undefined1 *)(iVar6 + 0x24) = 5;
      pcVar11 = pcRam0833bf18;
      if (*pcRam0833bf18 != '\0') {
        func_0x08320148(*puRam0833bf24,*puRam0833bf20,*puRam0833bf1c);
        *pcVar11 = '\0';
      }
      pcVar11 = pcRam0833bf28;
      if (*pcRam0833bf28 != '\0') {
        puVar10 = *(ushort **)(pbVar4 + 0x238);
        func_0x08330988(puVar16,puVar10,(uint)*puVar10 + (int)puVar10);
        pbVar4[0x238] = 0;
        pbVar4[0x239] = 0;
        pbVar4[0x23a] = 0;
        pbVar4[0x23b] = 0;
        *pcVar11 = '\0';
      }
      if (pbVar4[0x296] != 0) {
        iVar19 = func_0x08324d92();
        func_0x0833f510(&uStack_30);
        uVar9 = uStack_2c & 0xffff;
        uVar13 = (uint)*(ushort *)(piRam0833bf2c + 1);
        uStack_30 = uStack_30 & 0xffffffc;
        if (uVar9 < uVar13) {
          uStack_30 = uStack_30 - 4;
          uVar9 = (uStack_30 - *piRam0833bf2c) * 0x271 + (0x9c4 - uVar13) + uVar9;
        }
        else {
          uVar9 = (uStack_30 - *piRam0833bf2c) * 0x271 + (uVar9 - uVar13);
        }
        pbVar4[0x296] = 0;
        iVar6 = iVar19 - (uVar9 >> 1);
        func_0x0833b058(uRam0833bf30,iVar6);
        func_0x08346e70(1,uRam0833bf34,4,uStack_30,uStack_2c & 0xffff,iVar19,iVar6);
      }
    }
    break;
  case 5:
    if (*(char *)(iRam0833bf14 + 0x361) != '\0') {
      if (*pcRam0833bf38 == '\x05') {
        uVar5 = 0;
        *pcRam0833bf38 = '\a';
      }
      else {
        if (*pcRam0833bf38 != '\t') goto code_r0x0833bec2;
        uVar5 = 2;
        *pcRam0833bf38 = '\a';
      }
      func_0x08342c38(uVar5);
    }
code_r0x0833bec2:
    *(undefined4 *)(iVar8 + 0x358) = 0;
    func_0x08347010();
    func_0x08320148(iVar19 + 6,uRam0833bf00);
    func_0x08320148(iVar19,uRam0833bf04,5);
    *(undefined4 *)(iVar6 + 0x14) = 0;
    *(undefined4 *)(iVar6 + 0x1c) = 0xff;
    break;
  case 6:
    goto code_r0x0833ba60;
  }
  return;
}


/* input 0833b760 function entry 0833b62c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0833b62c(void)

{
  char cVar1;
  ushort uVar2;
  bool bVar3;
  byte *pbVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  ushort *puVar10;
  char *pcVar11;
  undefined2 *puVar12;
  uint uVar13;
  undefined1 uVar14;
  byte bVar15;
  undefined1 *puVar16;
  undefined4 uVar17;
  ushort uVar18;
  int iVar19;
  uint uVar20;
  bool bVar21;
  uint uStack_30;
  uint uStack_2c;
  
  pbVar4 = _DAT_0833b8fc;
  puVar16 = *(undefined1 **)(_DAT_0833b8fc + 0x228);
  iVar19 = *(int *)(puVar16 + 0xc);
  if (((*(short *)(puVar16 + 0xc0) == 0) || (_DAT_0833b8fc[0x33f] != 0)) ||
     (_DAT_0833b8fc[0x2b9] != 2)) {
    bVar21 = false;
    bVar3 = bVar21;
  }
  else {
    uVar17 = *(undefined4 *)(puVar16 + 0xb4);
    uVar5 = func_0x0833f620();
    iVar6 = func_0x08329b08(uVar17,uVar5);
    if (iVar6 != 0) {
      uVar17 = *(undefined4 *)(pbVar4 + 0x170);
      uVar5 = func_0x0833f620();
      iVar6 = func_0x08329b08(uVar17,uVar5);
      if (iVar6 == 0) {
        bVar21 = true;
        bVar3 = false;
        goto LAB_0833b668;
      }
    }
    bVar21 = false;
    bVar3 = true;
  }
LAB_0833b668:
  iVar8 = iRam0833bf14;
  iVar7 = iRam0833bbb4;
  iVar6 = _DAT_0833b900;
  switch(*(undefined1 *)(_DAT_0833b900 + 0x24)) {
  case 0:
    func_0x08343cf0(puVar16);
    uVar9 = (*(uint *)(iRam0833b904 + 0x1b4) & 0xfffffff) >> 0x10;
    if (((pbVar4[0x2b9] == 4) || (pbVar4[0x31c] != 0 || puVar16[0x62] != '\0')) ||
       (uVar13 = func_0x0833f500(), 0x5aa < uVar13)) {
      bVar15 = 0;
    }
    else {
      bVar15 = *(byte *)(iVar19 + 0x25) & 1;
    }
    if ((bVar15 != 0) && (!bVar21)) {
      func_0x0833f708(iVar19 + 0x48,&uStack_30);
      uStack_30 = uStack_30 & 0xffffffc;
      func_0x08343f64(iVar19);
      pbVar4[0x31c] = 1;
    }
    iVar7 = iRam0833b904;
    if (pbVar4[0x31c] == 0) {
      *(uint *)(iRam0833b904 + 0x700) = *(uint *)(iRam0833b904 + 0x700) & 0xffffff7f;
      bVar15 = pbVar4[0x2b9];
      *(undefined1 *)(iVar6 + 0x25) = 0;
      if (bVar15 != 4) {
        *(undefined4 *)(iVar7 + 0x184) = *(undefined4 *)(puVar16 + 4);
        if (puVar16[0x62] == '\0') {
          uVar13 = (uint)*(ushort *)(puVar16 + 0x60);
          if (pbVar4[800] == 1) {
            if (*(short *)(puVar16 + 0xc0) == 0) {
              uVar20 = 100;
            }
            else {
              uVar20 = func_0x0832d188(uVar9);
            }
            if ((100 < *(ushort *)(puVar16 + 0x60)) || (*(int *)(puVar16 + 0x5c) != 0)) {
              uVar13 = uVar20;
            }
            if (bVar3) {
              uVar13 = 5;
            }
            else {
              uVar13 = uVar13 + uVar9 & 0xfff;
            }
          }
          else {
            if ((0x32 < uVar13) || (*(int *)(puVar16 + 0x5c) != 0)) {
              if (bVar3) {
                uVar13 = 0;
              }
              else {
                uVar13 = func_0x0832d188(uVar9,0);
              }
            }
            uVar13 = uVar13 + uVar9;
          }
          uVar13 = *(uint *)(iRam0833b904 + 0x1b4) & 0xf000ffff | (uVar13 & 0xfff) << 0x10;
code_r0x0833b7ee:
          iVar19 = iRam0833b904;
          *(uint *)(iRam0833b904 + 0x1b4) = uVar13;
          *(undefined4 *)(iVar19 + 0x184) = *(undefined4 *)(puVar16 + 4);
        }
        else {
          puVar16[0x62] = 0;
          uVar17 = *(undefined4 *)(puVar16 + 0xb8);
          *(undefined1 *)(iVar6 + 0x25) = 1;
          uVar5 = func_0x0833f620();
          iVar19 = func_0x08329b08(uVar17,uVar5);
          if (((iVar19 == 0) && (*(short *)(puVar16 + 0xc0) != 0)) &&
             ((*(int *)(puVar16 + 0x5c) != 0 || (*(short *)(puVar16 + 0x60) != 0)))) {
            func_0x08326a70(puVar16);
            goto code_r0x0833b842;
          }
          uVar13 = (uint)*(ushort *)(puVar16 + 0x60);
          if ((1999 < uVar13) || (*(int *)(puVar16 + 0x5c) != 0)) {
            uVar13 = func_0x0832d188(uVar9,1);
          }
          iVar19 = iRam0833b904;
          *(uint *)(iRam0833b904 + 0x1b4) =
               *(uint *)(iRam0833b904 + 0x1b4) & 0xf000ffff | (uVar13 + uVar9 & 0xfff) << 0x10;
        }
        *(undefined4 *)(iVar19 + 0x1a0) = 0xe3;
        *(undefined1 *)(iVar19 + 0x1a4) = 1;
code_r0x0833b842:
        *(undefined4 *)(iVar6 + 0x1c) = 6;
        pcVar11 = pcRam0833b908;
        *(undefined1 *)(iVar6 + 0x24) = 1;
        cVar1 = *pcVar11;
        *(uint *)(iVar6 + 0x20) = uVar9;
        if (cVar1 == '\0') {
          return;
        }
        func_0x08325988(0xe,uRam0833b90c);
        return;
      }
      uVar13 = func_0x0833f620();
      cVar1 = puVar16[0x62];
      *(uint *)(iVar6 + 0x20) = uVar9;
      if (cVar1 != '\0') {
        uVar20 = uVar13 + 0x50 & 0xfffffff;
        puVar16[0x62] = 0;
        *(undefined1 *)(iVar6 + 0x25) = 0;
        iVar7 = func_0x08329b08(*(undefined4 *)(pbVar4 + 699),uVar20);
        if (iVar7 == 0) {
          uVar13 = uVar20;
        }
        *(uint *)(pbVar4 + 0x310) = uVar13;
      }
      func_0x08347010();
      if (pbVar4[0x2b9] != 4) goto code_r0x0833b784;
      uVar13 = func_0x0833f500();
      if ((0x271 < uVar13) &&
         (iVar7 = func_0x0833f500(),
         (int)(((*(uint *)(iRam0833b904 + 0x1b4) & 0xfffffff) >> 0x10) +
               (uint)*(ushort *)(iRam0833b904 + 0x15e) + 0x14) < 0x9c4 - iVar7)) {
        uVar13 = *(uint *)(iRam0833b904 + 0x1b4) & 0xf000ffff | 0x50000;
        goto code_r0x0833b7ee;
      }
      if (pbVar4[0x31d] == 0) {
        uVar9 = func_0x0833f500();
        if (uVar9 < 0x272) {
          uVar9 = func_0x0833f4f4();
          uVar9 = uVar9 & 0xffffffc;
        }
        else {
          uVar9 = func_0x0833f620();
        }
        func_0x08343f64(iVar19,uVar9);
      }
    }
    else {
      *(uint *)(iVar6 + 0x20) = uVar9;
    }
    goto code_r0x0833b6fc;
  case 1:
    *(uint *)(iRam0833bbb4 + 0x1b4) =
         *(uint *)(iRam0833bbb4 + 0x1b4) & 0xf000ffff |
         (*(uint *)(_DAT_0833b900 + 0x20) & 0xfff) << 0x10;
    func_0x0832593c(0xe);
    func_0x08326704(0xc4,0xaa);
    *(uint *)(iVar7 + 0xac) = *(uint *)(iVar7 + 0xac) & 0xfffffff7;
    if (pbVar4[0x29c] == 0) {
      uVar18 = *(ushort *)(iVar7 + 0x600);
      func_0x08331ee4(puVar16,uVar18);
    }
    else {
      uVar18 = 0;
      func_0x0833f660(*(int *)(puVar16 + 0xc) + 0x48,*puVar16);
      func_0x083455c8(puVar16 + 0x118);
      pbVar4[800] = 0;
      *(undefined4 *)(puVar16 + 0x58) = *(undefined4 *)(pbVar4 + 0x198);
      func_0x0833fbec();
      pbVar4[0x29c] = 0;
    }
    if (((*(char *)(iVar6 + 0x25) != '\0') && (*(short *)(puVar16 + 0xc0) != 0)) &&
       ((uVar18 & 0xc) != 0)) {
      pbVar4[800] = 1;
    }
    uVar9 = (uint)*pbVar4;
    if ((((uVar9 != 0xff) &&
         (pcVar11 = *(char **)(pbVar4 + uVar9 * 0x1b4 + 0x5f4), pcVar11 != (char *)0x0)) &&
        (*pcVar11 != '\0')) &&
       ((pcVar11[0x21] != '\0' || ((*(uint *)(pbVar4 + 0xd10) < 4 && (pbVar4[0xd1d] == uVar9)))))) {
      func_0x08347010();
      func_0x08320148(iVar19 + 6,uRam0833bbb8);
      func_0x08320148(iVar19,uRam0833bbbc,5);
code_r0x0833b784:
      *(undefined4 *)(iVar6 + 0x1c) = 0xff;
      *(undefined4 *)(iVar6 + 0x14) = 0;
      return;
    }
    if ((bVar21) && ((pbVar4[800] != 0 || (puVar16[0x62] != '\0')))) {
      uVar14 = 0;
      goto code_r0x0833b6fe;
    }
    func_0x0833fb7c();
    iVar7 = func_0x08326c7c();
    if ((iVar7 == 0) && (iVar7 = func_0x08347030(), iVar7 != 0)) {
      return;
    }
  case 7:
    iVar7 = func_0x08326c7c();
    if (((iVar7 == 0) || (puVar16[0x187] == '\0')) ||
       ((iVar7 = func_0x0832636c(uRam0833bbc0), iVar7 == 0 &&
        (((iVar7 = func_0x0832636c(uRam0833bbc4), iVar7 == 0 &&
          (iVar7 = func_0x0832636c(uRam0833bbc8), iVar7 == 0)) && (*(int *)(pbVar4 + 0x2ac) == 0))))
       )) {
code_r0x0833ba60:
      iVar8 = func_0x08326c7c();
      iVar7 = iRam0833bbb4;
      if (iVar8 != 0) {
        *(uint *)(iRam0833bbb4 + 0x668) = *(uint *)(iRam0833bbb4 + 0x668) & 0xfffff000;
        iVar8 = iRam0833bbd8;
        if ((((*(ushort *)(iVar7 + 0x600) & 0x1831) != 0) &&
            ((int)((uint)*(ushort *)(iVar7 + 0x608) << 0x19) < 0)) &&
           (((int)((uint)*(ushort *)(iVar7 + 0x610) << 0x17) < 0 &&
            (*(char *)(iRam0833bbcc + 0x11) == '\x01')))) {
          *(int *)(iVar7 + 0x184) = iRam0833bbd8;
          uVar9 = func_0x0833b3d8(puVar16);
          if (uVar9 == 0x60) {
            pbVar4[0x29a] = pbVar4[0x29a] + 1;
            *(undefined4 *)(iVar8 + 4) = *(undefined4 *)(pbVar4 + 0x2ac);
            func_0x08346fb0();
          }
          else {
            func_0x08346348(*(undefined2 *)(puVar16 + 0x114));
          }
          *(undefined1 *)(iVar8 + 0xd) = 0;
          func_0x08320148(iVar19 + 6,uRam0833bbd0);
          func_0x08320148(iVar19,uRam0833bbd4,5);
          *(undefined1 *)(iVar19 + 0x24) = 0xd;
          iVar19 = iRam0833bbb4;
          *(uint *)(iRam0833bbb4 + 0x1a0) = uVar9 & 0xff | 0xf;
          *(undefined1 *)(iVar19 + 0x1a4) = 1;
          *(undefined4 *)(iVar6 + 0x1c) = 6;
          *(undefined1 *)(iVar6 + 0x24) = 3;
          func_0x0833fbec();
          return;
        }
        func_0x0833fbec();
      }
code_r0x0833bb1a:
      iVar19 = func_0x08347030();
      if (iVar19 != 0) {
        return;
      }
code_r0x0833b6fc:
      uVar14 = 3;
code_r0x0833b6fe:
      *(undefined1 *)(iVar6 + 0x24) = uVar14;
      aux_0833b62c();
      return;
    }
    puVar16[0x187] = 0;
    iVar19 = iRam0833bbb4;
    *(uint *)(iRam0833bbb4 + 0x668) = *(uint *)(iRam0833bbb4 + 0x668) & 0xfffff000 | 0x4e2;
    *(undefined4 *)(iVar19 + 0x1a0) = 0xeb;
    *(undefined1 *)(iVar19 + 0x1a4) = 1;
    uVar14 = 6;
    *(undefined4 *)(iVar6 + 0x1c) = 6;
code_r0x0833ba3e:
    *(undefined1 *)(iVar6 + 0x24) = uVar14;
    break;
  case 2:
    goto code_r0x0833bb1a;
  case 3:
    func_0x08320148(iVar19 + 6,uRam0833bbd0);
    func_0x08320148(iVar19,uRam0833bbd4,5);
    if (*(short *)(puVar16 + 0xc0) != 0) {
      if (pbVar4[0x2b9] == 4) {
        if (*(ushort *)(puVar16 + 0x60) < 0x191) {
          uVar9 = *(int *)(iVar6 + 0x20) + (uint)*(ushort *)(puVar16 + 0x60);
        }
        else {
          uVar9 = *(int *)(iVar6 + 0x20) + 400;
        }
      }
      else {
        if (((pbVar4[0x2b9] != 2) || (pbVar4[800] == 0)) || (!bVar3)) goto code_r0x0833bb6a;
        uVar9 = *(int *)(iVar6 + 0x20) + 0x55;
      }
      *(uint *)(iRam0833bbb4 + 0x1b4) =
           *(uint *)(iRam0833bbb4 + 0x1b4) & 0xf000ffff | (uVar9 & 0xfff) << 0x10;
    }
code_r0x0833bb6a:
    *(undefined1 *)(*(int *)(puVar16 + 0xc) + 0x24) = 0xd;
    iVar19 = iRam0833bbb4;
    *(uint *)(iRam0833bbb4 + 0x668) = *(uint *)(iRam0833bbb4 + 0x668) & 0xfffff000 | 0x753;
    *(int *)(iVar19 + 0x184) = iRam0833bbd8;
    *(undefined4 *)(iVar19 + 0x1a0) = 0xef;
    *(undefined1 *)(iVar19 + 0x1a4) = 1;
    *(undefined4 *)(iVar6 + 0x1c) = 6;
    uVar14 = 4;
    goto code_r0x0833ba3e;
  case 4:
    if ((pbVar4[0x2b9] == 4) || (pbVar4[0x2b9] == 2)) {
      *(uint *)(iRam0833beec + 0x1b4) =
           *(uint *)(iRam0833beec + 0x1b4) & 0xf000ffff |
           (*(uint *)(_DAT_0833b900 + 0x20) & 0xfff) << 0x10;
    }
    iVar7 = iRam0833beec;
    *(uint *)(iRam0833beec + 0x668) = *(uint *)(iRam0833beec + 0x668) & 0xfffff000;
    puVar12 = puRam0833bef0;
    *(undefined4 *)(puRam0833bef0 + 2) = *(undefined4 *)(iVar19 + 0x4c);
    *puVar12 = *(undefined2 *)(iVar19 + 0x48);
    uVar18 = *(ushort *)(iVar7 + 0x600);
    uVar9 = uVar18 & 1;
    bVar21 = (uVar18 & 1) != 0;
    if (bVar21) {
      puVar12 = (undefined2 *)(uint)*(ushort *)(iVar7 + 0x608);
    }
    uVar2 = *(ushort *)(iVar7 + 0x610);
    if (bVar21) {
      uVar9 = ((uint)puVar12 & 7) >> 2;
    }
    *puRam0833bef4 = 0;
    if ((uVar2 & 0x200) != 0) {
      if ((*pcRam0833bef8 != '\0') && (uVar9 != 0)) {
        iVar7 = func_0x08326c7c();
        if (iVar7 == 0) {
          func_0x08326c9c();
        }
        puVar10 = (ushort *)func_0x0833fb34();
        pcVar11 = pcRam0833befc;
        iVar7 = iRam0833beec;
        iVar8 = (uint)*puVar10 + (int)puVar10;
        uVar5 = uRam0833bf00;
        if (*pcRam0833befc == '\x1d') {
          *(undefined4 *)(iVar19 + 0x38) = *(undefined4 *)(iVar8 + 8);
          uVar5 = uRam0833bf00;
          *(undefined1 *)(iVar19 + 0x3c) = *(undefined1 *)(iVar8 + 0xc);
        }
        *(uint *)(iVar7 + 0x700) = *(uint *)(iVar7 + 0x700) & 0xffffff7f;
        func_0x08320148(iVar19 + 6,uVar5);
        func_0x08320148(iVar19,uRam0833bf04,5);
        pbVar4[0x31c] = 0;
        *(undefined4 *)(iVar6 + 0x1c) = 6;
        *(undefined1 *)(iVar6 + 0x24) = 1;
        *(undefined4 *)(iVar7 + 0x184) = *(undefined4 *)(puVar16 + 4);
        *(char *)(*(int *)(puVar16 + 0xc) + 0x24) = *pcVar11;
        *(undefined4 *)(iVar7 + 0x1a0) = 0xe3;
        *(undefined1 *)(iVar7 + 0x1a4) = 1;
        func_0x08320148(&uStack_30,iVar8,8);
        func_0x0833fbec();
        if ((uVar18 & 1) == 0) {
          return;
        }
        if (*pcRam0833bf08 == '\0') {
          func_0x0832f9a4();
        }
        func_0x0832e3e8(uStack_30,uStack_2c,0);
        return;
      }
      if ((uVar2 & 0x200) != 0) {
        uVar18 = 4;
        *(short *)(iRam0833bf0c + 0x10) = *(short *)(iRam0833bf0c + 0x10) + 1;
        *(undefined1 *)(iRam0833bf10 + 0x11) = 0;
      }
    }
    if ((uVar18 & 0x1831) == 0) {
      pbVar4[0x31c] = 0;
      pbVar4[0x31d] = 0;
    }
    else {
      pbVar4[0x31c] = 1;
      pbVar4[0x31d] = 1;
      if (pbVar4[0x2b9] == 4) {
        func_0x0833f660(*(int *)(puVar16 + 0xc) + 0x48,*puVar16);
      }
      if (pbVar4[0x341] != 0) {
        *(undefined4 *)(*(int *)(*(int *)(pbVar4 + 0x228) + 0xc) + 0x60) = 16000;
        pbVar4[0x341] = 0;
        pbVar4[0x342] = 1;
      }
    }
    func_0x083320e8(puVar16,uVar18);
    iVar7 = iRam0833bf10;
    if (((*(char *)(iRam0833bf10 + 0xe) != '\0') || (2 < *(uint *)(pbVar4 + 0x330))) &&
       (pbVar4[0xe4f] == 1)) {
      pbVar4[0xe4f] = 0;
    }
    bVar15 = *(byte *)(iVar7 + 0x11);
    if ((bVar15 & 2) == 0) {
      func_0x08347010();
      func_0x08320148(iVar19 + 6,uRam0833bf00);
      func_0x08320148(iVar19,uRam0833bf04,5);
      *(uint *)(iVar6 + 0x14) = bVar15 & 2;
      *(undefined4 *)(iVar6 + 0x1c) = 0xff;
    }
    else {
      uVar9 = func_0x0833b0f8(puVar16);
      if (uVar9 == 0x60) {
        pbVar4[0x29a] = pbVar4[0x29a] + 1;
        *(undefined4 *)(iRam0833bf14 + 0x358) = *(undefined4 *)(pbVar4 + 0x2ac);
        if (pbVar4[0xe4e] != 0) {
          pbVar4[0xe4f] = 1;
        }
      }
      func_0x08346fb0(uVar9);
      iVar19 = iRam0833beec;
      *(uint *)(iRam0833beec + 0x1a0) = uVar9 & 0xff | 7;
      *(undefined1 *)(iVar19 + 0x1a4) = 1;
      *(undefined1 *)(iVar6 + 0x24) = 5;
      pcVar11 = pcRam0833bf18;
      if (*pcRam0833bf18 != '\0') {
        func_0x08320148(*puRam0833bf24,*puRam0833bf20,*puRam0833bf1c);
        *pcVar11 = '\0';
      }
      pcVar11 = pcRam0833bf28;
      if (*pcRam0833bf28 != '\0') {
        puVar10 = *(ushort **)(pbVar4 + 0x238);
        func_0x08330988(puVar16,puVar10,(uint)*puVar10 + (int)puVar10);
        pbVar4[0x238] = 0;
        pbVar4[0x239] = 0;
        pbVar4[0x23a] = 0;
        pbVar4[0x23b] = 0;
        *pcVar11 = '\0';
      }
      if (pbVar4[0x296] != 0) {
        iVar19 = func_0x08324d92();
        func_0x0833f510(&uStack_30);
        uVar9 = uStack_2c & 0xffff;
        uVar13 = (uint)*(ushort *)(piRam0833bf2c + 1);
        uStack_30 = uStack_30 & 0xffffffc;
        if (uVar9 < uVar13) {
          uStack_30 = uStack_30 - 4;
          uVar9 = (uStack_30 - *piRam0833bf2c) * 0x271 + (0x9c4 - uVar13) + uVar9;
        }
        else {
          uVar9 = (uStack_30 - *piRam0833bf2c) * 0x271 + (uVar9 - uVar13);
        }
        pbVar4[0x296] = 0;
        iVar6 = iVar19 - (uVar9 >> 1);
        func_0x0833b058(uRam0833bf30,iVar6);
        func_0x08346e70(1,uRam0833bf34,4,uStack_30,uStack_2c & 0xffff,iVar19,iVar6);
      }
    }
    break;
  case 5:
    if (*(char *)(iRam0833bf14 + 0x361) != '\0') {
      if (*pcRam0833bf38 == '\x05') {
        uVar5 = 0;
        *pcRam0833bf38 = '\a';
      }
      else {
        if (*pcRam0833bf38 != '\t') goto code_r0x0833bec2;
        uVar5 = 2;
        *pcRam0833bf38 = '\a';
      }
      func_0x08342c38(uVar5);
    }
code_r0x0833bec2:
    *(undefined4 *)(iVar8 + 0x358) = 0;
    func_0x08347010();
    func_0x08320148(iVar19 + 6,uRam0833bf00);
    func_0x08320148(iVar19,uRam0833bf04,5);
    *(undefined4 *)(iVar6 + 0x14) = 0;
    *(undefined4 *)(iVar6 + 0x1c) = 0xff;
    break;
  case 6:
    goto code_r0x0833ba60;
  }
  return;
}


/* input 0833b81a function entry 0833b62c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0833b62c(void)

{
  char cVar1;
  ushort uVar2;
  bool bVar3;
  byte *pbVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  ushort *puVar10;
  char *pcVar11;
  undefined2 *puVar12;
  uint uVar13;
  undefined1 uVar14;
  byte bVar15;
  undefined1 *puVar16;
  undefined4 uVar17;
  ushort uVar18;
  int iVar19;
  uint uVar20;
  bool bVar21;
  uint uStack_30;
  uint uStack_2c;
  
  pbVar4 = _DAT_0833b8fc;
  puVar16 = *(undefined1 **)(_DAT_0833b8fc + 0x228);
  iVar19 = *(int *)(puVar16 + 0xc);
  if (((*(short *)(puVar16 + 0xc0) == 0) || (_DAT_0833b8fc[0x33f] != 0)) ||
     (_DAT_0833b8fc[0x2b9] != 2)) {
    bVar21 = false;
    bVar3 = bVar21;
  }
  else {
    uVar17 = *(undefined4 *)(puVar16 + 0xb4);
    uVar5 = func_0x0833f620();
    iVar6 = func_0x08329b08(uVar17,uVar5);
    if (iVar6 != 0) {
      uVar17 = *(undefined4 *)(pbVar4 + 0x170);
      uVar5 = func_0x0833f620();
      iVar6 = func_0x08329b08(uVar17,uVar5);
      if (iVar6 == 0) {
        bVar21 = true;
        bVar3 = false;
        goto LAB_0833b668;
      }
    }
    bVar21 = false;
    bVar3 = true;
  }
LAB_0833b668:
  iVar8 = iRam0833bf14;
  iVar7 = iRam0833bbb4;
  iVar6 = _DAT_0833b900;
  switch(*(undefined1 *)(_DAT_0833b900 + 0x24)) {
  case 0:
    func_0x08343cf0(puVar16);
    uVar9 = (*(uint *)(iRam0833b904 + 0x1b4) & 0xfffffff) >> 0x10;
    if (((pbVar4[0x2b9] == 4) || (pbVar4[0x31c] != 0 || puVar16[0x62] != '\0')) ||
       (uVar13 = func_0x0833f500(), 0x5aa < uVar13)) {
      bVar15 = 0;
    }
    else {
      bVar15 = *(byte *)(iVar19 + 0x25) & 1;
    }
    if ((bVar15 != 0) && (!bVar21)) {
      func_0x0833f708(iVar19 + 0x48,&uStack_30);
      uStack_30 = uStack_30 & 0xffffffc;
      func_0x08343f64(iVar19);
      pbVar4[0x31c] = 1;
    }
    iVar7 = iRam0833b904;
    if (pbVar4[0x31c] == 0) {
      *(uint *)(iRam0833b904 + 0x700) = *(uint *)(iRam0833b904 + 0x700) & 0xffffff7f;
      bVar15 = pbVar4[0x2b9];
      *(undefined1 *)(iVar6 + 0x25) = 0;
      if (bVar15 != 4) {
        *(undefined4 *)(iVar7 + 0x184) = *(undefined4 *)(puVar16 + 4);
        if (puVar16[0x62] == '\0') {
          uVar13 = (uint)*(ushort *)(puVar16 + 0x60);
          if (pbVar4[800] == 1) {
            if (*(short *)(puVar16 + 0xc0) == 0) {
              uVar20 = 100;
            }
            else {
              uVar20 = func_0x0832d188(uVar9);
            }
            if ((100 < *(ushort *)(puVar16 + 0x60)) || (*(int *)(puVar16 + 0x5c) != 0)) {
              uVar13 = uVar20;
            }
            if (bVar3) {
              uVar13 = 5;
            }
            else {
              uVar13 = uVar13 + uVar9 & 0xfff;
            }
          }
          else {
            if ((0x32 < uVar13) || (*(int *)(puVar16 + 0x5c) != 0)) {
              if (bVar3) {
                uVar13 = 0;
              }
              else {
                uVar13 = func_0x0832d188(uVar9,0);
              }
            }
            uVar13 = uVar13 + uVar9;
          }
          uVar13 = *(uint *)(iRam0833b904 + 0x1b4) & 0xf000ffff | (uVar13 & 0xfff) << 0x10;
code_r0x0833b7ee:
          iVar19 = iRam0833b904;
          *(uint *)(iRam0833b904 + 0x1b4) = uVar13;
          *(undefined4 *)(iVar19 + 0x184) = *(undefined4 *)(puVar16 + 4);
        }
        else {
          puVar16[0x62] = 0;
          uVar17 = *(undefined4 *)(puVar16 + 0xb8);
          *(undefined1 *)(iVar6 + 0x25) = 1;
          uVar5 = func_0x0833f620();
          iVar19 = func_0x08329b08(uVar17,uVar5);
          if (((iVar19 == 0) && (*(short *)(puVar16 + 0xc0) != 0)) &&
             ((*(int *)(puVar16 + 0x5c) != 0 || (*(short *)(puVar16 + 0x60) != 0)))) {
            func_0x08326a70(puVar16);
            goto code_r0x0833b842;
          }
          uVar13 = (uint)*(ushort *)(puVar16 + 0x60);
          if ((1999 < uVar13) || (*(int *)(puVar16 + 0x5c) != 0)) {
            uVar13 = func_0x0832d188(uVar9,1);
          }
          iVar19 = iRam0833b904;
          *(uint *)(iRam0833b904 + 0x1b4) =
               *(uint *)(iRam0833b904 + 0x1b4) & 0xf000ffff | (uVar13 + uVar9 & 0xfff) << 0x10;
        }
        *(undefined4 *)(iVar19 + 0x1a0) = 0xe3;
        *(undefined1 *)(iVar19 + 0x1a4) = 1;
code_r0x0833b842:
        *(undefined4 *)(iVar6 + 0x1c) = 6;
        pcVar11 = pcRam0833b908;
        *(undefined1 *)(iVar6 + 0x24) = 1;
        cVar1 = *pcVar11;
        *(uint *)(iVar6 + 0x20) = uVar9;
        if (cVar1 == '\0') {
          return;
        }
        func_0x08325988(0xe,uRam0833b90c);
        return;
      }
      uVar13 = func_0x0833f620();
      cVar1 = puVar16[0x62];
      *(uint *)(iVar6 + 0x20) = uVar9;
      if (cVar1 != '\0') {
        uVar20 = uVar13 + 0x50 & 0xfffffff;
        puVar16[0x62] = 0;
        *(undefined1 *)(iVar6 + 0x25) = 0;
        iVar7 = func_0x08329b08(*(undefined4 *)(pbVar4 + 699),uVar20);
        if (iVar7 == 0) {
          uVar13 = uVar20;
        }
        *(uint *)(pbVar4 + 0x310) = uVar13;
      }
      func_0x08347010();
      if (pbVar4[0x2b9] != 4) goto code_r0x0833b784;
      uVar13 = func_0x0833f500();
      if ((0x271 < uVar13) &&
         (iVar7 = func_0x0833f500(),
         (int)(((*(uint *)(iRam0833b904 + 0x1b4) & 0xfffffff) >> 0x10) +
               (uint)*(ushort *)(iRam0833b904 + 0x15e) + 0x14) < 0x9c4 - iVar7)) {
        uVar13 = *(uint *)(iRam0833b904 + 0x1b4) & 0xf000ffff | 0x50000;
        goto code_r0x0833b7ee;
      }
      if (pbVar4[0x31d] == 0) {
        uVar9 = func_0x0833f500();
        if (uVar9 < 0x272) {
          uVar9 = func_0x0833f4f4();
          uVar9 = uVar9 & 0xffffffc;
        }
        else {
          uVar9 = func_0x0833f620();
        }
        func_0x08343f64(iVar19,uVar9);
      }
    }
    else {
      *(uint *)(iVar6 + 0x20) = uVar9;
    }
    goto code_r0x0833b6fc;
  case 1:
    *(uint *)(iRam0833bbb4 + 0x1b4) =
         *(uint *)(iRam0833bbb4 + 0x1b4) & 0xf000ffff |
         (*(uint *)(_DAT_0833b900 + 0x20) & 0xfff) << 0x10;
    func_0x0832593c(0xe);
    func_0x08326704(0xc4,0xaa);
    *(uint *)(iVar7 + 0xac) = *(uint *)(iVar7 + 0xac) & 0xfffffff7;
    if (pbVar4[0x29c] == 0) {
      uVar18 = *(ushort *)(iVar7 + 0x600);
      func_0x08331ee4(puVar16,uVar18);
    }
    else {
      uVar18 = 0;
      func_0x0833f660(*(int *)(puVar16 + 0xc) + 0x48,*puVar16);
      func_0x083455c8(puVar16 + 0x118);
      pbVar4[800] = 0;
      *(undefined4 *)(puVar16 + 0x58) = *(undefined4 *)(pbVar4 + 0x198);
      func_0x0833fbec();
      pbVar4[0x29c] = 0;
    }
    if (((*(char *)(iVar6 + 0x25) != '\0') && (*(short *)(puVar16 + 0xc0) != 0)) &&
       ((uVar18 & 0xc) != 0)) {
      pbVar4[800] = 1;
    }
    uVar9 = (uint)*pbVar4;
    if ((((uVar9 != 0xff) &&
         (pcVar11 = *(char **)(pbVar4 + uVar9 * 0x1b4 + 0x5f4), pcVar11 != (char *)0x0)) &&
        (*pcVar11 != '\0')) &&
       ((pcVar11[0x21] != '\0' || ((*(uint *)(pbVar4 + 0xd10) < 4 && (pbVar4[0xd1d] == uVar9)))))) {
      func_0x08347010();
      func_0x08320148(iVar19 + 6,uRam0833bbb8);
      func_0x08320148(iVar19,uRam0833bbbc,5);
code_r0x0833b784:
      *(undefined4 *)(iVar6 + 0x1c) = 0xff;
      *(undefined4 *)(iVar6 + 0x14) = 0;
      return;
    }
    if ((bVar21) && ((pbVar4[800] != 0 || (puVar16[0x62] != '\0')))) {
      uVar14 = 0;
      goto code_r0x0833b6fe;
    }
    func_0x0833fb7c();
    iVar7 = func_0x08326c7c();
    if ((iVar7 == 0) && (iVar7 = func_0x08347030(), iVar7 != 0)) {
      return;
    }
  case 7:
    iVar7 = func_0x08326c7c();
    if (((iVar7 == 0) || (puVar16[0x187] == '\0')) ||
       ((iVar7 = func_0x0832636c(uRam0833bbc0), iVar7 == 0 &&
        (((iVar7 = func_0x0832636c(uRam0833bbc4), iVar7 == 0 &&
          (iVar7 = func_0x0832636c(uRam0833bbc8), iVar7 == 0)) && (*(int *)(pbVar4 + 0x2ac) == 0))))
       )) {
code_r0x0833ba60:
      iVar8 = func_0x08326c7c();
      iVar7 = iRam0833bbb4;
      if (iVar8 != 0) {
        *(uint *)(iRam0833bbb4 + 0x668) = *(uint *)(iRam0833bbb4 + 0x668) & 0xfffff000;
        iVar8 = iRam0833bbd8;
        if ((((*(ushort *)(iVar7 + 0x600) & 0x1831) != 0) &&
            ((int)((uint)*(ushort *)(iVar7 + 0x608) << 0x19) < 0)) &&
           (((int)((uint)*(ushort *)(iVar7 + 0x610) << 0x17) < 0 &&
            (*(char *)(iRam0833bbcc + 0x11) == '\x01')))) {
          *(int *)(iVar7 + 0x184) = iRam0833bbd8;
          uVar9 = func_0x0833b3d8(puVar16);
          if (uVar9 == 0x60) {
            pbVar4[0x29a] = pbVar4[0x29a] + 1;
            *(undefined4 *)(iVar8 + 4) = *(undefined4 *)(pbVar4 + 0x2ac);
            func_0x08346fb0();
          }
          else {
            func_0x08346348(*(undefined2 *)(puVar16 + 0x114));
          }
          *(undefined1 *)(iVar8 + 0xd) = 0;
          func_0x08320148(iVar19 + 6,uRam0833bbd0);
          func_0x08320148(iVar19,uRam0833bbd4,5);
          *(undefined1 *)(iVar19 + 0x24) = 0xd;
          iVar19 = iRam0833bbb4;
          *(uint *)(iRam0833bbb4 + 0x1a0) = uVar9 & 0xff | 0xf;
          *(undefined1 *)(iVar19 + 0x1a4) = 1;
          *(undefined4 *)(iVar6 + 0x1c) = 6;
          *(undefined1 *)(iVar6 + 0x24) = 3;
          func_0x0833fbec();
          return;
        }
        func_0x0833fbec();
      }
code_r0x0833bb1a:
      iVar19 = func_0x08347030();
      if (iVar19 != 0) {
        return;
      }
code_r0x0833b6fc:
      uVar14 = 3;
code_r0x0833b6fe:
      *(undefined1 *)(iVar6 + 0x24) = uVar14;
      aux_0833b62c();
      return;
    }
    puVar16[0x187] = 0;
    iVar19 = iRam0833bbb4;
    *(uint *)(iRam0833bbb4 + 0x668) = *(uint *)(iRam0833bbb4 + 0x668) & 0xfffff000 | 0x4e2;
    *(undefined4 *)(iVar19 + 0x1a0) = 0xeb;
    *(undefined1 *)(iVar19 + 0x1a4) = 1;
    uVar14 = 6;
    *(undefined4 *)(iVar6 + 0x1c) = 6;
code_r0x0833ba3e:
    *(undefined1 *)(iVar6 + 0x24) = uVar14;
    break;
  case 2:
    goto code_r0x0833bb1a;
  case 3:
    func_0x08320148(iVar19 + 6,uRam0833bbd0);
    func_0x08320148(iVar19,uRam0833bbd4,5);
    if (*(short *)(puVar16 + 0xc0) != 0) {
      if (pbVar4[0x2b9] == 4) {
        if (*(ushort *)(puVar16 + 0x60) < 0x191) {
          uVar9 = *(int *)(iVar6 + 0x20) + (uint)*(ushort *)(puVar16 + 0x60);
        }
        else {
          uVar9 = *(int *)(iVar6 + 0x20) + 400;
        }
      }
      else {
        if (((pbVar4[0x2b9] != 2) || (pbVar4[800] == 0)) || (!bVar3)) goto code_r0x0833bb6a;
        uVar9 = *(int *)(iVar6 + 0x20) + 0x55;
      }
      *(uint *)(iRam0833bbb4 + 0x1b4) =
           *(uint *)(iRam0833bbb4 + 0x1b4) & 0xf000ffff | (uVar9 & 0xfff) << 0x10;
    }
code_r0x0833bb6a:
    *(undefined1 *)(*(int *)(puVar16 + 0xc) + 0x24) = 0xd;
    iVar19 = iRam0833bbb4;
    *(uint *)(iRam0833bbb4 + 0x668) = *(uint *)(iRam0833bbb4 + 0x668) & 0xfffff000 | 0x753;
    *(int *)(iVar19 + 0x184) = iRam0833bbd8;
    *(undefined4 *)(iVar19 + 0x1a0) = 0xef;
    *(undefined1 *)(iVar19 + 0x1a4) = 1;
    *(undefined4 *)(iVar6 + 0x1c) = 6;
    uVar14 = 4;
    goto code_r0x0833ba3e;
  case 4:
    if ((pbVar4[0x2b9] == 4) || (pbVar4[0x2b9] == 2)) {
      *(uint *)(iRam0833beec + 0x1b4) =
           *(uint *)(iRam0833beec + 0x1b4) & 0xf000ffff |
           (*(uint *)(_DAT_0833b900 + 0x20) & 0xfff) << 0x10;
    }
    iVar7 = iRam0833beec;
    *(uint *)(iRam0833beec + 0x668) = *(uint *)(iRam0833beec + 0x668) & 0xfffff000;
    puVar12 = puRam0833bef0;
    *(undefined4 *)(puRam0833bef0 + 2) = *(undefined4 *)(iVar19 + 0x4c);
    *puVar12 = *(undefined2 *)(iVar19 + 0x48);
    uVar18 = *(ushort *)(iVar7 + 0x600);
    uVar9 = uVar18 & 1;
    bVar21 = (uVar18 & 1) != 0;
    if (bVar21) {
      puVar12 = (undefined2 *)(uint)*(ushort *)(iVar7 + 0x608);
    }
    uVar2 = *(ushort *)(iVar7 + 0x610);
    if (bVar21) {
      uVar9 = ((uint)puVar12 & 7) >> 2;
    }
    *puRam0833bef4 = 0;
    if ((uVar2 & 0x200) != 0) {
      if ((*pcRam0833bef8 != '\0') && (uVar9 != 0)) {
        iVar7 = func_0x08326c7c();
        if (iVar7 == 0) {
          func_0x08326c9c();
        }
        puVar10 = (ushort *)func_0x0833fb34();
        pcVar11 = pcRam0833befc;
        iVar7 = iRam0833beec;
        iVar8 = (uint)*puVar10 + (int)puVar10;
        uVar5 = uRam0833bf00;
        if (*pcRam0833befc == '\x1d') {
          *(undefined4 *)(iVar19 + 0x38) = *(undefined4 *)(iVar8 + 8);
          uVar5 = uRam0833bf00;
          *(undefined1 *)(iVar19 + 0x3c) = *(undefined1 *)(iVar8 + 0xc);
        }
        *(uint *)(iVar7 + 0x700) = *(uint *)(iVar7 + 0x700) & 0xffffff7f;
        func_0x08320148(iVar19 + 6,uVar5);
        func_0x08320148(iVar19,uRam0833bf04,5);
        pbVar4[0x31c] = 0;
        *(undefined4 *)(iVar6 + 0x1c) = 6;
        *(undefined1 *)(iVar6 + 0x24) = 1;
        *(undefined4 *)(iVar7 + 0x184) = *(undefined4 *)(puVar16 + 4);
        *(char *)(*(int *)(puVar16 + 0xc) + 0x24) = *pcVar11;
        *(undefined4 *)(iVar7 + 0x1a0) = 0xe3;
        *(undefined1 *)(iVar7 + 0x1a4) = 1;
        func_0x08320148(&uStack_30,iVar8,8);
        func_0x0833fbec();
        if ((uVar18 & 1) == 0) {
          return;
        }
        if (*pcRam0833bf08 == '\0') {
          func_0x0832f9a4();
        }
        func_0x0832e3e8(uStack_30,uStack_2c,0);
        return;
      }
      if ((uVar2 & 0x200) != 0) {
        uVar18 = 4;
        *(short *)(iRam0833bf0c + 0x10) = *(short *)(iRam0833bf0c + 0x10) + 1;
        *(undefined1 *)(iRam0833bf10 + 0x11) = 0;
      }
    }
    if ((uVar18 & 0x1831) == 0) {
      pbVar4[0x31c] = 0;
      pbVar4[0x31d] = 0;
    }
    else {
      pbVar4[0x31c] = 1;
      pbVar4[0x31d] = 1;
      if (pbVar4[0x2b9] == 4) {
        func_0x0833f660(*(int *)(puVar16 + 0xc) + 0x48,*puVar16);
      }
      if (pbVar4[0x341] != 0) {
        *(undefined4 *)(*(int *)(*(int *)(pbVar4 + 0x228) + 0xc) + 0x60) = 16000;
        pbVar4[0x341] = 0;
        pbVar4[0x342] = 1;
      }
    }
    func_0x083320e8(puVar16,uVar18);
    iVar7 = iRam0833bf10;
    if (((*(char *)(iRam0833bf10 + 0xe) != '\0') || (2 < *(uint *)(pbVar4 + 0x330))) &&
       (pbVar4[0xe4f] == 1)) {
      pbVar4[0xe4f] = 0;
    }
    bVar15 = *(byte *)(iVar7 + 0x11);
    if ((bVar15 & 2) == 0) {
      func_0x08347010();
      func_0x08320148(iVar19 + 6,uRam0833bf00);
      func_0x08320148(iVar19,uRam0833bf04,5);
      *(uint *)(iVar6 + 0x14) = bVar15 & 2;
      *(undefined4 *)(iVar6 + 0x1c) = 0xff;
    }
    else {
      uVar9 = func_0x0833b0f8(puVar16);
      if (uVar9 == 0x60) {
        pbVar4[0x29a] = pbVar4[0x29a] + 1;
        *(undefined4 *)(iRam0833bf14 + 0x358) = *(undefined4 *)(pbVar4 + 0x2ac);
        if (pbVar4[0xe4e] != 0) {
          pbVar4[0xe4f] = 1;
        }
      }
      func_0x08346fb0(uVar9);
      iVar19 = iRam0833beec;
      *(uint *)(iRam0833beec + 0x1a0) = uVar9 & 0xff | 7;
      *(undefined1 *)(iVar19 + 0x1a4) = 1;
      *(undefined1 *)(iVar6 + 0x24) = 5;
      pcVar11 = pcRam0833bf18;
      if (*pcRam0833bf18 != '\0') {
        func_0x08320148(*puRam0833bf24,*puRam0833bf20,*puRam0833bf1c);
        *pcVar11 = '\0';
      }
      pcVar11 = pcRam0833bf28;
      if (*pcRam0833bf28 != '\0') {
        puVar10 = *(ushort **)(pbVar4 + 0x238);
        func_0x08330988(puVar16,puVar10,(uint)*puVar10 + (int)puVar10);
        pbVar4[0x238] = 0;
        pbVar4[0x239] = 0;
        pbVar4[0x23a] = 0;
        pbVar4[0x23b] = 0;
        *pcVar11 = '\0';
      }
      if (pbVar4[0x296] != 0) {
        iVar19 = func_0x08324d92();
        func_0x0833f510(&uStack_30);
        uVar9 = uStack_2c & 0xffff;
        uVar13 = (uint)*(ushort *)(piRam0833bf2c + 1);
        uStack_30 = uStack_30 & 0xffffffc;
        if (uVar9 < uVar13) {
          uStack_30 = uStack_30 - 4;
          uVar9 = (uStack_30 - *piRam0833bf2c) * 0x271 + (0x9c4 - uVar13) + uVar9;
        }
        else {
          uVar9 = (uStack_30 - *piRam0833bf2c) * 0x271 + (uVar9 - uVar13);
        }
        pbVar4[0x296] = 0;
        iVar6 = iVar19 - (uVar9 >> 1);
        func_0x0833b058(uRam0833bf30,iVar6);
        func_0x08346e70(1,uRam0833bf34,4,uStack_30,uStack_2c & 0xffff,iVar19,iVar6);
      }
    }
    break;
  case 5:
    if (*(char *)(iRam0833bf14 + 0x361) != '\0') {
      if (*pcRam0833bf38 == '\x05') {
        uVar5 = 0;
        *pcRam0833bf38 = '\a';
      }
      else {
        if (*pcRam0833bf38 != '\t') goto code_r0x0833bec2;
        uVar5 = 2;
        *pcRam0833bf38 = '\a';
      }
      func_0x08342c38(uVar5);
    }
code_r0x0833bec2:
    *(undefined4 *)(iVar8 + 0x358) = 0;
    func_0x08347010();
    func_0x08320148(iVar19 + 6,uRam0833bf00);
    func_0x08320148(iVar19,uRam0833bf04,5);
    *(undefined4 *)(iVar6 + 0x14) = 0;
    *(undefined4 *)(iVar6 + 0x1c) = 0xff;
    break;
  case 6:
    goto code_r0x0833ba60;
  }
  return;
}


/* input 0833c626 function entry 0833c5f6 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0833c5f6(void)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  int unaff_r4;
  int unaff_r5;
  int unaff_r6;
  uint unaff_r7;
  uint uVar4;
  int unaff_r8;
  int unaff_r9;
  undefined4 unaff_r11;
  
  func_0x08329af8();
  uVar4 = (unaff_r7 & 0xfffffff) >> 0x10;
  if (*(char *)(unaff_r6 + 5) == '\x01') {
    func_0x0833f080();
    *(undefined4 *)(unaff_r9 + 0x184) = unaff_r11;
    func_0x0833f68c(unaff_r6 + 0x48);
    *(byte *)(unaff_r6 + 0x25) = *(byte *)(unaff_r6 + 0x25) & 0xfe;
    iVar1 = _DAT_0833c6b0;
    if (*(char *)(unaff_r5 + 0x5be) == '\0') {
      func_0x0833f500();
      *(undefined4 *)(unaff_r9 + 0x1a0) = 0xe3;
      *(undefined1 *)(unaff_r9 + 0x1a4) = 1;
    }
    else {
      uVar3 = (uint)*(ushort *)(unaff_r5 + 0x5bc);
      if (uVar3 < 0x7d1) {
        if (*(int *)(unaff_r5 + 0x5b8) != 0) {
          uVar3 = 2000;
        }
      }
      else {
        uVar3 = 2000;
      }
      *(uint *)(_DAT_0833c6b0 + 0x1b4) =
           *(uint *)(_DAT_0833c6b0 + 0x1b4) & 0xf000ffff | (uVar3 + uVar4 & 0xfff) << 0x10;
      *(undefined4 *)(iVar1 + 0x1a0) = 0xe3;
      *(undefined1 *)(iVar1 + 0x1a4) = 1;
    }
    uVar2 = func_0x0833f620();
    iVar1 = _DAT_0833c6b4;
    *(uint *)(unaff_r4 + 0x24) = uVar4;
    *(undefined4 *)(iVar1 + 4) = uVar2;
    uVar2 = _DAT_0833c6b8;
    *(byte *)(unaff_r4 + 0x28) = (byte)((uint)(unaff_r8 << 0x1f) >> 0x1f);
    *(undefined4 *)(unaff_r4 + 0x14) = uVar2;
    *(undefined4 *)(unaff_r4 + 0x1c) = 6;
    *(undefined1 *)(unaff_r4 + 0x20) = 0;
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x08346b28. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_08346b2c)(_DAT_0833c6c0,_DAT_0833c6bc,0x1c3f,unaff_r5);
  return;
}


/* input 08340bb2 function entry 08340b98 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08340b98(ushort *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = _DAT_08340c04;
  *(undefined4 *)(_DAT_08340c04 + 0xe60) = *(undefined4 *)((int)param_1 + *param_1 + 4);
  iVar1 = func_0x08346ed0();
  *(int *)(iVar3 + 0xe5c) = iVar1;
  *(undefined1 *)(iVar1 + 0x25) = 0;
  iVar1 = _DAT_08340c08;
  *(undefined1 *)(*(int *)(iVar3 + 0xe5c) + 0x26) = 0;
  iVar2 = *(int *)(*(int *)(iVar3 + 0xe5c) + 0x20);
  if (iVar2 == 0) {
    iVar2 = iVar1;
  }
  *(int *)(*(int *)(iVar3 + 0xe5c) + 0x20) = iVar2;
  iVar3 = *(int *)(iVar3 + 0xe5c);
  func_0x08346e70(0,_DAT_08340c0c,7,*(undefined4 *)(iVar3 + 8),*(undefined2 *)(iVar3 + 0xc),
                  *(undefined2 *)(iVar3 + 0xe),*(undefined2 *)(iVar3 + 0x14),
                  *(undefined2 *)(iVar3 + 0x16),*(undefined2 *)(iVar3 + 0x18),
                  *(undefined4 *)(iVar3 + 0x20));
  *_DAT_08340c10 = 0;
  *_DAT_08340c14 = 0;
  return;
}


/* input 08343d2a function entry 08343cf0 (created) */

void aux_08343cf0(undefined1 *param_1)

{
  char cVar1;
  int iVar2;
  byte bVar3;
  byte *pbVar4;
  byte *pbVar5;
  int iVar6;
  
  if (param_1[100] != '\0') {
    iVar6 = *(int *)(param_1 + 0xc);
    iVar2 = func_0x0833f778(iVar6 + 0x48);
    if ((iVar2 - *(int *)(param_1 + 0x68) & 0x10000000U) == 0) {
      *(undefined1 *)(*(int *)(param_1 + 4) + 0xe) = 1;
      cVar1 = param_1[0x65];
      param_1[0x1a7] = 0;
      *(byte *)(iVar6 + 0x25) = *(byte *)(iVar6 + 0x25) & 0xfe | cVar1 != '\0';
      if ((int)((uint)(cVar1 != '\0') << 0x1f) < 0) {
        pbVar5 = (byte *)(iVar6 + 0x26);
        pbVar4 = param_1 + 0x6c;
        while (pbVar4 != param_1 + 0x76) {
          bVar3 = *pbVar4;
          if (param_1[0x65] == '\x02') {
            bVar3 = bVar3 | *pbVar5;
          }
          *pbVar5 = bVar3;
          pbVar5 = pbVar5 + 1;
          pbVar4 = pbVar4 + 1;
        }
      }
      param_1[100] = 0;
      if ((param_1[0x65] != '\x02') && (*(int *)(param_1 + 0x1a8) != 0)) {
        func_0x08342d28(*param_1,iVar6 + 0x26);
      }
      pbVar5 = *(byte **)(param_1 + 0x7c);
      if (pbVar5 != (byte *)0x0) {
        *pbVar5 = *pbVar5 | 1;
      }
    }
  }
  return;
}

