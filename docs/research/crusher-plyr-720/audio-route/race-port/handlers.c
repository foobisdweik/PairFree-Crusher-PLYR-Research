/* Functions containing given addresses. */

/* input 0824c864 function entry 0824c864 (created) */

byte * aux_0824c864(byte *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  byte bVar1;
  uint uVar2;
  byte bVar3;
  uint *puVar4;
  byte *pbVar5;
  undefined4 uVar6;
  byte *pbVar7;
  ushort uVar8;
  uint uVar9;
  
  if ((param_1[1] != 0x5a) && (param_1[1] != 0x5c)) {
LAB_0824c8bc:
    return (byte *)0x0;
  }
  switch(*(ushort *)(param_1 + 4) - 0x2cd0) {
  case 0:
    puVar4 = (uint *)func_0x082ee408(5);
    *puVar4 = (uint)param_1[6];
    *(undefined1 *)(puVar4 + 1) = 0;
    aux_0823181c(0,3,1,0x89,puVar4,5,0,0);
    uVar6 = 0x2cd0;
    bVar1 = *param_1;
    goto code_r0x0824c8f0;
  case 1:
    pbVar5 = (byte *)func_0x081f3f5e(*param_1 >> 4,0x5b,0x2cd1,2,param_3,param_2,param_3,param_4);
    if (pbVar5 == (byte *)0x0) {
      return (byte *)0x0;
    }
    *pbVar5 = 0;
    bVar3 = func_0x0824ccbc();
    pbVar5[1] = bVar3;
    return pbVar5;
  case 2:
    func_0x0824a308(param_1[6] != 0);
    uVar6 = 0x2cd2;
    bVar3 = *param_1;
    goto code_r0x0824c918;
  case 3:
    pbVar7 = (byte *)func_0x081f3f5e(*param_1 >> 4,0x5b,0x2cd3,1,param_3,param_2,param_3,param_4);
    uVar9 = *(ushort *)(param_1 + 2) - 3 & 0xff;
    if (0x11 < (uVar9 * 0xef & 0xff)) {
      func_0x082ee038(uRam0824cacc,uRam0824cac8,1);
code_r0x0824c956:
      bVar3 = 1;
      goto code_r0x0824c958;
    }
    uVar2 = (8 - (uint)param_1[6]) * 0xf;
    if ((int)uVar2 < (int)uVar9) {
      uVar9 = uVar2 & 0xff;
    }
    func_0x0824ce46((uint)param_1[6],param_1 + 7,uVar9);
    uVar6 = uRam0824cad0;
    goto code_r0x0824c978;
  case 4:
    func_0x082ee038(uRam0824cacc,uRam0824cad4,0,*(ushort *)(param_1 + 4) - 0x2cd0,param_1);
    func_0x0824ce40();
    pbVar5 = (byte *)func_0x082ee408(6);
    bVar3 = param_1[6];
    pbVar5[1] = (byte)param_3;
    *pbVar5 = bVar3;
    *(uint *)(pbVar5 + 2) = (uint)param_1[7];
    aux_0823181c(0,3,1,0xb9,pbVar5,6,0,0x28);
    bVar1 = *param_1;
    uVar6 = 0x2cd4;
code_r0x0824c8f0:
    bVar3 = 0;
    pbVar5 = (byte *)func_0x081f3f5e(bVar1 >> 4,0x5b,uVar6,1,param_3);
    if (pbVar5 == (byte *)0x0) {
      return (byte *)0x0;
    }
code_r0x0824c8fe:
    *pbVar5 = bVar3;
    return pbVar5;
  case 5:
    bVar3 = func_0x0824ce88(param_1[6] - 1);
    *pbRam0824cad8 = param_1[6];
    pbVar5 = (byte *)func_0x081f3f5e(*param_1 >> 4,0x5b,0x2cd5,1,param_3);
    if (pbVar5 == (byte *)0x0) {
      return (byte *)0x0;
    }
    bVar3 = bVar3 ^ 1;
    goto code_r0x0824c8fe;
  case 6:
    pbVar7 = (byte *)func_0x081f3f5e(*param_1 >> 4,0x5b,0x2cd6,1,param_3,param_2,param_3,param_4);
    uVar8 = *(short *)(param_1 + 2) - 3U & 0xff;
    uVar9 = param_1[6] - 1 & 0xff;
    if ((uVar8 != 0x69) || (3 < param_1[6] - 0x21)) {
      func_0x082eeb08(uRam0824cacc,uRam0824cadc,2,uVar9,uVar8);
      if (pbVar7 == (byte *)0x0) {
        return (byte *)0x0;
      }
      goto code_r0x0824c956;
    }
    func_0x0824ccc8(uVar9,param_1 + 7);
    uVar6 = uRam0824cae0;
code_r0x0824c978:
    func_0x082ee038(uRam0824cacc,uVar6,0);
    goto code_r0x0824c97e;
  case 7:
    func_0x082ee038(uRam0824cacc,uRam0824cae4,1,param_1[6],param_1);
    func_0x0824ceb4(param_1[6]);
    bVar3 = *param_1;
    uVar6 = 0x2cd7;
code_r0x0824c918:
    pbVar7 = (byte *)func_0x081f3f5e(bVar3 >> 4,0x5b,uVar6,1,param_3);
code_r0x0824c97e:
    if (pbVar7 == (byte *)0x0) {
      return (byte *)0x0;
    }
    break;
  case 8:
    pbVar7 = (byte *)func_0x081f3f5e(*param_1 >> 4,0x5b,0x2cd8,2,param_3,param_2,param_3,param_4);
    uVar6 = func_0x0824cf26();
    func_0x082ee038(uRam0824cacc,uRam0824cae8,1,uVar6);
    if (pbVar7 != (byte *)0x0) {
      pbVar7[1] = (byte)uVar6;
    }
    break;
  case 9:
    pbVar7 = (byte *)func_0x081f3f5e(*param_1 >> 4,0x5b,0x2cd9,2,param_3,param_2,param_3,param_4);
    pbVar5 = pbRam0824cad8;
    func_0x082ee038(uRam0824cacc,uRam0824caec,1,*pbRam0824cad8);
    if (pbVar7 != (byte *)0x0) {
      pbVar7[1] = *pbVar5;
    }
    break;
  default:
    goto LAB_0824c8bc;
  }
  bVar3 = 0;
code_r0x0824c958:
  *pbVar7 = bVar3;
  return pbVar7;
}


/* input 0824c114 function entry 0824c114 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * aux_0824c114(int param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  short sVar2;
  undefined2 *puVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined1 *puVar6;
  undefined4 uVar7;
  int iVar8;
  
  func_0x082ee038(_DAT_0824c37c,_DAT_0824c378,3,*(undefined1 *)(param_1 + 1),
                  *(undefined2 *)(param_1 + 4),param_3);
  sVar2 = *(short *)(param_1 + 4);
  if (sVar2 != 2) {
    if (sVar2 != 3) {
      if (sVar2 == 0) {
        cVar1 = *(char *)(param_1 + 6);
        if (cVar1 == '\x01') {
          puVar6 = (undefined1 *)aux_081f3f28(0x5b,0,4,param_3);
          if (puVar6 == (undefined1 *)0x0) {
            return (undefined1 *)0x0;
          }
          *(undefined2 *)(puVar6 + 1) = *_DAT_0824c380;
          uVar4 = func_0x0824ccbc();
          puVar6[3] = uVar4;
        }
        else {
          if (cVar1 != '\n') {
            if (cVar1 != '\0') {
              return (undefined1 *)0x0;
            }
            puVar6 = (undefined1 *)aux_081f3f28(0x5b,0,1,param_3);
            puVar3 = _DAT_0824c380;
            if (puVar6 != (undefined1 *)0x0) {
              *puVar6 = 0;
              *puVar3 = 0;
              return puVar6;
            }
            return (undefined1 *)0x0;
          }
          puVar6 = (undefined1 *)aux_081f3f28(0x5b,0,3,param_3);
          if (puVar6 == (undefined1 *)0x0) {
            return (undefined1 *)0x0;
          }
          uVar4 = func_0x0824a2e0();
          puVar6[1] = uVar4;
          uVar4 = func_0x0824a2d4();
          puVar6[2] = uVar4;
        }
        *puVar6 = 0;
        return puVar6;
      }
LAB_0824c164:
      return (undefined1 *)0x0;
    }
    switch(*(undefined1 *)(param_1 + 6)) {
    case 0:
      puVar6 = (undefined1 *)aux_081f3f28(0x5b,3,2,param_3);
      if (puVar6 != (undefined1 *)0x0) {
        *puVar6 = 0;
        uVar4 = func_0x0824ccbc();
        puVar6[1] = uVar4;
        return puVar6;
      }
      return (undefined1 *)0x0;
    case 1:
      puVar6 = (undefined1 *)aux_081f3f28(0x5b,3,1,param_3);
      if (puVar6 == (undefined1 *)0x0) {
        return (undefined1 *)0x0;
      }
      bVar5 = *(byte *)(param_1 + 7);
      if (99 < bVar5) {
        bVar5 = 100;
      }
      func_0x0824ccb8(bVar5);
      break;
    case 2:
      puVar6 = (undefined1 *)aux_081f3f28(0x5b,3,1,param_3);
      if (puVar6 == (undefined1 *)0x0) {
        return (undefined1 *)0x0;
      }
      func_0x0824a308(*(char *)(param_1 + 7) != '\0');
      break;
    case 3:
      puVar6 = (undefined1 *)aux_081f3f28(0x5b,3,0x15,param_3);
      if (puVar6 == (undefined1 *)0x0) {
        return (undefined1 *)0x0;
      }
      iVar8 = func_0x0824d0e8(puVar6 + 1,0x14);
      if (iVar8 == 0) {
code_r0x0824c372:
        uVar4 = 1;
        goto code_r0x0824c1ea;
      }
      break;
    case 4:
      puVar6 = (undefined1 *)aux_081f3f28(0x5b,3,1,param_3);
      if (puVar6 == (undefined1 *)0x0) {
        return (undefined1 *)0x0;
      }
      iVar8 = func_0x0824d0cc(param_1 + 7,0x14);
      if (iVar8 == 0) goto code_r0x0824c372;
      func_0x081c6324(0xf5fd,param_1 + 7,0x14);
      break;
    default:
      goto LAB_0824c164;
    }
    goto code_r0x0824c1e8;
  }
  switch(*(undefined1 *)(param_1 + 6)) {
  case 0:
    puVar6 = (undefined1 *)aux_081f3f28(0x5b,2,1,param_3);
    if (puVar6 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    func_0x0824d428(2,*(char *)(param_1 + 7) == '\0');
    break;
  case 1:
    puVar6 = (undefined1 *)aux_081f3f28(0x5b,2,1,param_3);
    if (puVar6 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    func_0x0822eecc(3);
    break;
  case 2:
    puVar6 = (undefined1 *)aux_081f3f28(0x5b,2,2,param_3);
    if (puVar6 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    uVar4 = func_0x0822eef4();
    goto code_r0x0824c21e;
  case 3:
    puVar6 = (undefined1 *)aux_081f3f28(0x5b,2,2,param_3);
    if (puVar6 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    uVar4 = func_0x0824a318();
code_r0x0824c21e:
    puVar6[1] = uVar4;
    break;
  default:
    goto LAB_0824c164;
  case 10:
    puVar6 = (undefined1 *)aux_081f3f28(0x5b,2,1,param_3);
    if (puVar6 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    func_0x08239918();
    break;
  case 0xb:
    puVar6 = (undefined1 *)aux_081f3f28(0x5b,2,1,param_3);
    if (puVar6 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    *puRam0824c384 = 1;
    break;
  case 0xc:
    puVar6 = (undefined1 *)aux_081f3f28(0x5b,2,1,param_3);
    if (puVar6 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    func_0x0824d4a8();
    func_0x082ee498(100);
    func_0x0824d9cc();
    break;
  case 0xd:
    puVar6 = (undefined1 *)aux_081f3f28(0x5b,2,5,param_3);
    if (puVar6 == (undefined1 *)0x0) {
      return (undefined1 *)0x0;
    }
    uVar7 = func_0x0824d4f8();
    *(undefined4 *)(puVar6 + 1) = uVar7;
  }
code_r0x0824c1e8:
  uVar4 = 0;
code_r0x0824c1ea:
  *puVar6 = uVar4;
  return puVar6;
}


/* input 08240304 function entry 082402dc (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_082402dc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  uStack_10 = *_DAT_08240304;
  uStack_c = _DAT_08240304[1];
  uStack_8 = param_3;
  uVar1 = func_0x081f3fac(&uStack_10);
  func_0x082ee038(_DAT_0824030c,_DAT_08240308,1,uVar1);
  return;
}


/* input 0824cbdc function entry 0824cbc0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0824cbc0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  uStack_10 = *_DAT_0824cbdc;
  uStack_c = _DAT_0824cbdc[1];
  uStack_8 = param_3;
  func_0x081f3fac(&uStack_10);
  return;
}


/* input 0824c47c function entry 0824c454 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0824c454(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
  uStack_10 = *_DAT_0824c47c;
  uStack_c = _DAT_0824c47c[1];
  uStack_8 = param_3;
  uVar1 = func_0x081f3fac(&uStack_10);
  func_0x082ee038(_DAT_0824c484,_DAT_0824c480,1,uVar1);
  return;
}


/* input 0823b0d4 function entry 0823b05c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0823b05c(void)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined4 uVar6;
  undefined1 *puVar7;
  int iVar8;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined1 auStack_34 [20];
  
  iVar4 = func_0x081fe178(0xfffffeff,auStack_34,3);
  uVar3 = _DAT_0823b0dc;
  uVar2 = _DAT_0823b0d8;
  puVar1 = _DAT_0823b0d4;
  puVar7 = auStack_34;
  for (iVar8 = 0; iVar8 != iVar4; iVar8 = iVar8 + 1) {
    iVar5 = func_0x081fdd38(puVar7);
    if (iVar5 == 0) {
      uStack_40 = *puVar1;
      uStack_3c = puVar1[1];
      uStack_38 = puVar1[2];
      func_0x082ee988(&uStack_40,puVar7,6);
      uVar6 = func_0x081fde04(&uStack_40);
      func_0x082ee038(uVar3,uVar2,7,puVar7[5],puVar7[4],puVar7[3],puVar7[2],puVar7[1],*puVar7,uVar6)
      ;
    }
    puVar7 = puVar7 + 6;
  }
  return;
}


/* input 0823ffb4 : no PUSH {..,LR} found within 0x400 bytes */

/* input 082439a0 function entry 08243974 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08243974(int param_1)

{
  int iVar1;
  int aiStack_20 [5];
  
  aiStack_20[0] = *_DAT_082439a0;
  aiStack_20[1] = _DAT_082439a0[1];
  aiStack_20[2] = _DAT_082439a0[2];
  aiStack_20[3] = _DAT_082439a0[3];
  iVar1 = 0;
  while( true ) {
    if (iVar1 == 4) {
      return 1;
    }
    if (aiStack_20[iVar1] == param_1) break;
    iVar1 = iVar1 + 1;
  }
  return 0;
}


/* input 0824a1d4 function entry 08249fa0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08249fa0(undefined4 param_1,uint param_2,uint param_3,undefined1 param_4)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 uVar4;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  uint uStack_44;
  uint uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  
  iVar2 = _DAT_0824a1b0;
  uStack_44 = param_2 | param_3;
  if (uStack_44 == 0) {
    *(undefined1 *)(_DAT_0824a1b0 + 1) = 0;
    *(undefined4 *)(iVar2 + 4) = 0;
    uStack_4c = _DAT_0824a1b4;
    uStack_48 = _DAT_0824a1b8;
    uStack_3c = _DAT_0824a1bc;
    uStack_38 = _DAT_0824a1c0;
    uStack_40 = uStack_44;
    func_0x08235688(_DAT_0824a1b4,_DAT_0824a1b8,0,0,_DAT_0824a1bc,_DAT_0824a1c0);
    func_0x082528d0(&uStack_4c,0,0x2c);
    uStack_4c = CONCAT22(uStack_4c._2_2_,0x101);
    uStack_48 = CONCAT13(uStack_48._3_1_,0x20102);
    uStack_44 = *_DAT_0824a1c4;
    uStack_40 = _DAT_0824a1c4[1];
    uStack_3c = CONCAT22(0x1005,*(undefined2 *)(_DAT_0824a1c4 + 2));
    uStack_38 = _DAT_0824a1c8;
    uStack_34 = CONCAT22(0x6464,(undefined2)uStack_34);
    uStack_30._0_2_ = CONCAT11(0x32,(undefined1)uStack_30);
    uStack_28 = 60000;
    uStack_6c = 7;
    uStack_30 = CONCAT13(1,(undefined3)uStack_30);
    uStack_2c._0_2_ = CONCAT11(1,(undefined1)uStack_2c);
    iVar2 = func_0x081c62f8(0xf31b,&uStack_68,&uStack_6c);
    func_0x082ee038(_DAT_0824a1d0,_DAT_0824a1cc,1,iVar2);
    puVar1 = _DAT_0824a1d4;
    if (iVar2 == 0) {
      uStack_30._0_2_ = CONCAT11(uStack_68._3_1_,(undefined1)uStack_30);
      uStack_34._0_2_ = CONCAT11((undefined1)uStack_64,uStack_64._1_1_);
      uStack_34 = CONCAT22((ushort)uStack_68 << 8 | (ushort)uStack_68 >> 8,(undefined2)uStack_34);
      uVar4 = uStack_68._2_1_;
    }
    else {
      uVar4 = 100;
    }
    uStack_24 = CONCAT31(uStack_24._1_3_,1);
    func_0x082ee038(_DAT_0824a1d0,_DAT_0824a1d8,1,uVar4);
    uStack_68 = *puVar1;
    uStack_64 = puVar1[1];
    uStack_60 = puVar1[2];
    uStack_5c = puVar1[3];
    uStack_58 = puVar1[4];
    uStack_54 = puVar1[5];
    uStack_50 = puVar1[6];
    uStack_30 = CONCAT31(uStack_30._1_3_,uVar4);
    uVar3 = func_0x082e3b38(uStack_4c,uStack_48,uStack_44,uStack_40,uStack_3c,uStack_38,uStack_34,
                            uStack_30,uStack_2c,uStack_28,uStack_24,uStack_68,uStack_64,uStack_60,
                            uStack_5c,uStack_58,uStack_54,uStack_50);
    func_0x082ee038(_DAT_0824a1d0,_DAT_0824a1dc,1,uVar3);
    func_0x082e6ff4(0x1b,2,_DAT_0824a1e0);
    return 1;
  }
  if (param_2 != 0x28) {
    if (param_2 == 0x24) {
      if (param_3 == 6) {
        uVar3 = 0x2b;
      }
      else {
        if (param_3 != 10) {
          return 0;
        }
        func_0x082ee038(_DAT_0824a1d0,_DAT_0824a204,0);
        uVar3 = 0x2a;
      }
      func_0x082e3d74(uVar3,0);
    }
    return 0;
  }
  uVar3 = _DAT_0824a1f8;
  if (param_3 != 1) {
    if (param_3 == 2) {
      func_0x082ee038(_DAT_0824a1d0,_DAT_0824a1fc,0);
      aux_0823181c(0,4,1,0xae,0,0,0,0);
      uVar3 = _DAT_0824a200;
    }
    else {
      if (param_3 != 0) {
        return 1;
      }
      switch(param_4) {
      case 0:
        uVar3 = uRam0824a1e4;
        break;
      case 1:
        uVar3 = uRam0824a1e8;
        break;
      case 2:
        uVar3 = uRam0824a1ec;
        break;
      case 3:
        func_0x082ee038(_DAT_0824a1d0,uRam0824a1f0,0);
        aux_0823181c(0,4,1,7,0,0,0,500);
        return 1;
      case 4:
        uVar3 = uRam0824a1f4;
        break;
      default:
        goto LAB_0824a0e4;
      }
    }
  }
  func_0x082ee038(_DAT_0824a1d0,uVar3,0);
LAB_0824a0e4:
  return 1;
}


/* input 0824bab0 : no PUSH {..,LR} found within 0x400 bytes */
