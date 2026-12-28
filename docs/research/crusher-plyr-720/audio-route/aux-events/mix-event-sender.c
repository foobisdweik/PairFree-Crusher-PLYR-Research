/* Functions containing given addresses. */

/* input 081f9b28 function entry 081f9b28 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool aux_081f9b28(undefined4 param_1,int param_2,int param_3,int param_4)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  func_0x082ee038(_DAT_081f9bf0,_DAT_081f9bec,3,param_1,param_2,param_4,param_3,param_4);
  if ((param_3 == 0) || (param_4 == 0)) {
    func_0x082ee9d8(_DAT_081f9bf0,_DAT_081f9bf4,0);
  }
  else {
    if (((*(uint *)(_DAT_081f9bf8 + 4) & 0x1ff) == 0) || (uVar1 = _DAT_081f9bfc, param_2 == 0)) {
      func_0x081ed8b0();
      uVar1 = func_0x081ecf28();
      puVar2 = (undefined1 *)func_0x081f3f28(0x5c,0x110f,param_4 + 2U & 0xffff,uVar1);
      uVar1 = _DAT_081f9c00;
      if (puVar2 != (undefined1 *)0x0) {
        *puVar2 = (char)param_2;
        puVar2[1] = (char)param_1;
        func_0x082ee988(puVar2 + 2,param_3,param_4);
        func_0x081ed8b0();
        uVar1 = func_0x081ecf28();
        if (param_2 == 0) {
          iVar3 = func_0x081ecd48(puVar2);
        }
        else {
          iVar4 = func_0x081ed12e(puVar2,uVar1);
          uVar1 = func_0x081ece8c(uVar1);
          uVar5 = func_0x081ec0c4(uVar1,iVar4 + 6,*(undefined2 *)(iVar4 + 2));
          iVar3 = 0;
          if (*(ushort *)(iVar4 + 2) != uVar5) {
            iVar3 = -1;
          }
          func_0x081ed1d0(iVar4);
        }
        return iVar3 == 0;
      }
    }
    func_0x082eeb08(_DAT_081f9bf0,uVar1,0);
  }
  return false;
}


/* input 0823ce36 function entry 0823ca68 (created) */

/* WARNING: Type propagation algorithm not settling */

undefined4 aux_0823ca68(int *param_1,undefined4 param_2,int param_3,ushort *param_4)

{
  char cVar1;
  ushort uVar2;
  byte *pbVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  uint uVar8;
  ushort *puVar9;
  uint uVar10;
  undefined4 uVar11;
  bool bVar12;
  undefined1 uStack_2e;
  undefined1 uStack_2d;
  uint uStack_2c;
  uint auStack_28 [3];
  undefined4 uStack_1c;
  char cStack_19;
  
  uVar11 = uRam0823ce68;
  uVar4 = uRam0823ce50;
  iVar5 = iRam0823cd34;
  switch(param_2) {
  case 0:
    if (param_3 != 0) {
      return 1;
    }
    *param_1 = iRam0823cd34;
    func_0x082528d0(iVar5,0,7);
    iVar5 = *param_1;
    *(undefined1 *)(iVar5 + 5) = 0;
    *(undefined1 *)(iVar5 + 6) = 0;
    pbVar3 = pbRam0823cd38;
    auStack_28[1] = 1;
    iVar5 = func_0x081c62f8(0xf601,pbRam0823cd38,auStack_28 + 1);
    if (iVar5 != 0) {
      *pbVar3 = 10;
    }
    func_0x0823e550(1,0x93,pbRam0823cd38,1,0);
    func_0x08241b6c();
    func_0x0823afbc(1,uRam0823cd3c);
    func_0x08236274(uRam0823cd40);
    return 1;
  case 1:
    if (param_3 == 0x93) {
      uVar2 = *param_4;
      *pcRam0823ce6c = (char)uVar2;
      func_0x08221c08(1,'\x14' - (char)uVar2);
    }
    break;
  case 2:
    iVar5 = *param_1;
    func_0x0823e980(&uStack_2c,auStack_28);
    if (param_4 == (ushort *)0x0) {
      uVar10 = func_0x08241e24(uStack_2c & 0xff,auStack_28[0] & 0xff);
    }
    else {
      uVar10 = (uint)*param_4;
    }
    if (uVar10 == 0x23) {
code_r0x0823cb3a:
      bVar12 = uVar10 != 0x23;
      func_0x082ee038(uRam0823cd44,uRam0823cd48,1,bVar12);
      iVar6 = func_0x0823d158(bVar12);
      if (iVar6 != 0) {
        *(bool *)(iVar5 + 4) = bVar12;
        if (uVar10 == 0x23) {
          aux_0823181c(0,4,1,0xf,0,0,0,0);
        }
        else {
          func_0x08231750(0,uRam0823cd4c,5,iVar5,0);
        }
      }
    }
    else {
      if (uVar10 < 0x24) {
        if (0x21 < uVar10) {
          if (uVar10 != 0x22) {
            return 0;
          }
          func_0x08243bca();
          return 1;
        }
        if (0x1f < uVar10) goto code_r0x0823cb3a;
        if (1 < (uVar10 - 10 & 0xffff)) {
          return 0;
        }
        iVar5 = func_0x082396e0();
        if (iVar5 != 0) {
          return 0;
        }
        iVar5 = func_0x0823d1a8();
        if (iVar5 == 0) {
          return 0;
        }
        func_0x082ee038(uRam0823cd44,uRam0823cd54,0);
        uVar4 = uRam0823cd58;
        if (uVar10 != 10) {
          uVar4 = uRam0823cd5c;
        }
        puVar7 = (uint *)0x0;
      }
      else {
        if (uVar10 != 0x34) {
          if (1 < (uVar10 - 0x212 & 0xffff)) {
            return 0;
          }
          uStack_2c = 1;
          goto code_r0x0823cb32;
        }
        auStack_28[1] = 0;
        auStack_28[2] = CONCAT13((char)(auStack_28[2] >> 0x18),0x10000);
        iVar5 = func_0x0823cf38(auStack_28 + 1);
        func_0x08243bd0();
        uVar4 = uRam0823cd50;
        if (iVar5 == 0) {
          puVar7 = (uint *)0x0;
        }
        else {
          puVar7 = auStack_28 + 1;
        }
      }
code_r0x0823cba4:
      func_0x08207c78(uVar4,puVar7);
    }
    return 1;
  case 3:
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    uVar10 = (uint)*param_4;
    func_0x0823e9a8(&uStack_2e,&uStack_2d,&uStack_2c,param_3);
    pbVar3 = pbRam0823cd38;
    if (uVar10 - 10 < 2) {
      iVar5 = func_0x0823d1a8();
      if (iVar5 == 0) {
        return 0;
      }
      auStack_28[1] = 0;
      auStack_28[2] = 0;
      uStack_1c = 0;
      uVar4 = func_0x082142c8(auStack_28 + 1);
      if (cStack_19 == '\x02') {
        uVar11 = 4;
      }
      else {
        uVar11 = 1;
      }
      auStack_28[0] = func_0x08208f78(auStack_28 + 1,uVar11);
      func_0x082ee038(uRam0823cd44,uRam0823cd60,5,uVar4,uVar11,auStack_28[0],uVar10,uStack_2c);
      if (auStack_28[0] == 0xffffffff) {
        return 0;
      }
      if (uVar10 == 10) {
        auStack_28[0] = auStack_28[0] + uStack_2c;
        if (0x10 < auStack_28[0]) {
          auStack_28[0] = 0x10;
        }
      }
      else if (uStack_2c < auStack_28[0]) {
        auStack_28[0] = auStack_28[0] - uStack_2c;
      }
      else {
        auStack_28[0] = 0;
      }
      puVar7 = auStack_28;
      uVar4 = uRam0823cd64;
      goto code_r0x0823cba4;
    }
    if (uVar10 - 0x212 < 2) {
code_r0x0823cb32:
      uVar4 = func_0x0823ca0c(uVar10,uStack_2c);
      return uVar4;
    }
    if (1 < uVar10 - 0x210) {
      return 0;
    }
    uVar8 = (uint)*pbRam0823cd38;
    if (uVar10 == 0x211) {
      uStack_2c = uStack_2c + uVar8;
      if (uStack_2c < 0x15) {
code_r0x0823cc90:
        uStack_2c = uStack_2c & 0xff;
      }
      else {
        uStack_2c = 0x14;
      }
    }
    else {
      if (uStack_2c <= uVar8) {
        uStack_2c = uVar8 - uStack_2c;
        goto code_r0x0823cc90;
      }
      uStack_2c = 0;
    }
    if (uVar8 != uStack_2c) {
      *pbRam0823cd38 = (byte)uStack_2c;
      func_0x082ee038(uRam0823cd44,uRam0823cd68,2,uStack_2c,0x14 - uStack_2c);
      func_0x08221c08(7,*pbVar3);
      func_0x0823e550(1,0x93,pbRam0823cd38,1,0);
    }
    break;
  case 4:
    if (param_3 != 0) {
      return 0;
    }
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    goto code_r0x0823ce0a;
  case 6:
    if (param_3 == iRam0823cd6c) {
      puVar9 = (ushort *)*param_1;
      func_0x082ee038(uRam0823ce50,uRam0823ce54,2,(char)puVar9[2],(char)param_4[3]);
      cVar1 = (char)param_4[3];
      if ((char)puVar9[2] == cVar1) {
        return 0;
      }
      *(char *)(puVar9 + 2) = cVar1;
      uVar4 = uRam0823ce58;
      if (cVar1 == '\0') {
        aux_0823181c(0,4,1,0xf,0,0,0,0);
      }
      else {
code_r0x0823cda6:
        func_0x08231750(0,uVar4,5,puVar9,0);
      }
    }
    else if (param_3 == iRam0823cd6c + 2) {
      if (param_4 != (ushort *)0x0) {
        func_0x082ee038(uRam0823ce50,uRam0823ce60,1,(char)param_4[3]);
      }
    }
    else {
      if (param_3 != iRam0823cd70) {
        return 0;
      }
      if (param_4 != (ushort *)0x0) {
        func_0x082ee038(uRam0823cd44,uRam0823cd74,2,*param_4,param_4[1]);
        puVar9 = (ushort *)*param_1;
        if (puVar9 != (ushort *)0x0) {
          *puVar9 = *param_4;
          puVar9[1] = param_4[1];
          iVar5 = func_0x0823cf40();
          iVar6 = func_0x0823cf40(puVar9[1]);
          if (((iVar5 == 0x20) && (iVar6 != 0x20)) && (*(char *)((int)puVar9 + 5) == '\0')) {
            *(undefined1 *)((int)puVar9 + 5) = 1;
            uVar4 = uRam0823cd78;
            goto code_r0x0823cda6;
          }
        }
      }
    }
    func_0x08236238(0,uRam0823ce5c);
    break;
  case 7:
    if (param_3 != iRam0823ce64) {
      return 0;
    }
    if (param_4 == (ushort *)0x0) {
      return 0;
    }
    if (*param_1 == 0) {
      return 0;
    }
    if ((*(uint *)(param_4 + 4) & 2) != 0) {
      if ((*(uint *)(param_4 + 6) & 2) != 0) {
        return 0;
      }
      *(undefined1 *)(*param_1 + 4) = 0;
      func_0x082ee038(uVar4,uVar11,0);
      return 0;
    }
    if (-1 < (int)(*(uint *)(param_4 + 6) << 0x1e)) {
      return 0;
    }
    func_0x0822f3ec(0);
    param_4 = (ushort *)func_0x0823ecd8();
code_r0x0823ce0a:
    func_0x0823d080(param_4);
  }
  return 0;
}


/* input 082ee4b0 : no PUSH {..,LR} found within 0x400 bytes */
