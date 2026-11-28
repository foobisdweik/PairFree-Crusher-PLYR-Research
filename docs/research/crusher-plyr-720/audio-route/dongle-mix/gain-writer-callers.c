/* Functions containing given addresses. */

/* input 0823ccae function entry 0823ca68 (created) */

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


/* input 0823ce4a function entry 0823ca68 (created) */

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


/* input 08245738 function entry 082456a0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_082456a0(undefined4 param_1,uint param_2,uint param_3,ushort *param_4)

{
  byte bVar1;
  ushort uVar2;
  undefined1 *puVar3;
  char *pcVar4;
  byte *pbVar5;
  char *pcVar6;
  undefined4 *puVar7;
  undefined1 uVar8;
  char cVar9;
  char cVar10;
  int iVar11;
  bool bVar12;
  uint uVar13;
  uint uVar14;
  byte *pbVar15;
  undefined4 uVar16;
  byte bStack_4a;
  char cStack_49;
  undefined2 uStack_48;
  undefined4 uStack_44;
  uint uStack_40;
  uint uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_2c;
  undefined2 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  puVar7 = puRam08245c20;
  pbVar15 = _DAT_08245c08;
  pcVar4 = _DAT_08245bfc;
  if (param_2 < 4) {
    switch(param_2) {
    case 0:
      uStack_44 = 1;
      if (param_3 != 0) {
        return 1;
      }
      cVar10 = *pcRam0824599c;
      cVar9 = *pcRam082459a0;
      if ((cVar10 != -1) && (cVar9 == -1)) {
        *pcRam082459a4 = '\x01';
      }
      puVar3 = puRam082459a8;
      func_0x082ee038(uRam082459b0,uRam082459ac,2,cVar10,cVar9);
      uVar16 = func_0x081c62f8(0xf313,puVar3,&uStack_44);
      func_0x082ee038(uRam082459b0,uRam082459b4,2,*puVar3,uVar16);
      puVar3 = puRam082459b8;
      uStack_40 = 1;
      iVar11 = func_0x081c62f8(0xf601,puRam082459b8,&uStack_40);
      if (iVar11 != 0) {
        *puVar3 = 10;
      }
      func_0x08221c08(7,*puVar3);
      func_0x082528d0(&uStack_3c,0,0x24);
      uStack_28 = (ushort)uStack_28._1_1_ << 8;
      uStack_38 = uRam082459bc;
      uStack_1c = 0;
      uStack_2c = uRam082459c0;
      uVar8 = func_0x0821e5d4();
      uStack_24 = 0x11;
      uStack_2c = CONCAT31(CONCAT21(uStack_2c._2_2_,uVar8),uVar8);
      uStack_3c = uStack_3c & 0xffffff00;
      uStack_20 = uRam082459c4;
      uStack_28 = CONCAT11(1,(undefined1)uStack_28);
      uVar16 = aux_08247800(&uStack_3c);
      *puRam082459c8 = uVar16;
      func_0x0824783c();
      uStack_20 = uRam082459cc;
      uStack_3c = CONCAT31(uStack_3c._1_3_,1);
      uStack_24 = 2;
      uStack_28 = 1;
      uVar16 = aux_08247800(&uStack_3c);
      *puRam082459d0 = uVar16;
      func_0x0824783c();
      uStack_38 = uRam082459d4;
      uStack_3c = uRam082459d8;
      uStack_34 = uRam082459dc;
      func_0x081f4adc(&uStack_3c);
      uStack_48 = 0;
      bStack_4a = 0;
      cStack_49 = '\0';
      uStack_3c = 2;
      iVar11 = func_0x081c62f8(0xf323,&uStack_48,&uStack_3c);
      func_0x082ee038(uRam082459b0,uRam082459e0,1,iVar11);
      if (iVar11 == 0) {
        func_0x082ee038(uRam082459b0,uRam082459e8,3,uStack_3c,(undefined1)uStack_48,uStack_48._1_1_)
        ;
        cVar9 = func_0x082ea500(&uStack_48);
        bVar12 = false;
        if (cVar9 == '\0') goto code_r0x08245838;
      }
      if (*pcRam082459a4 == '\0') {
        uVar13 = func_0x081aa6c8(cVar10,&bStack_4a);
        uVar13 = uVar13 & 0xff | (uint)bStack_4a;
code_r0x082457f8:
        bVar12 = uVar13 == 0;
      }
      else {
        uVar13 = aux_081be964(cVar10,&cStack_49);
        if (cStack_49 == '\0') goto code_r0x082457f8;
        bVar12 = false;
      }
      func_0x082ee038(uRam082459b0,uRam082459e4,1,bVar12 == true);
      aux_0824560c(bVar12 == true);
code_r0x08245838:
      aux_082454bc(bVar12,0);
      if ((bVar12 == true) && (*pcRam082459ec != '\0')) {
        aux_082455a4(1);
      }
      func_0x082ee038(uRam082459b0,uRam082459f4,1,*pcRam082459f0);
      func_0x08236274(uRam082459f8);
      return 1;
    case 1:
      if (param_3 == 0x29) {
        uVar13 = 0;
        *_DAT_08245bfc = '\0';
        goto LAB_08245b18;
      }
      if (param_3 != 100) {
        if (param_3 != 0x40) {
          if (param_3 != 0x92) {
            return 0;
          }
          aux_08247848(*puRam08245c24,*pbRam08245c00);
          return 0;
        }
        if (*_DAT_08245bfc != '\x01') {
          return 0;
        }
        aux_0824786e(*puRam08245c20);
        aux_08247842(*puVar7);
        return 0;
      }
      uVar13 = (uint)(param_4 != (ushort *)0x0);
      if (*_DAT_08245c08 == uVar13) {
        return 0;
      }
      func_0x082ee038(_DAT_08245c10,uRam08245c1c,3,(uint)*_DAT_08245c08,uVar13,*_DAT_08245bfc);
      cVar10 = *pcVar4;
      *pbVar15 = param_4 != (ushort *)0x0;
      if (cVar10 != '\x01') {
        return 0;
      }
      goto LAB_08245ac2;
    case 2:
      func_0x0823e980(&uStack_40,&uStack_3c);
      uVar13 = uStack_3c & 0xff;
      func_0x082ee038(uRam082459b0,uRam082459fc,3,uStack_40 & 0xff,uVar13,param_3);
      if (param_4 == (ushort *)0x0) {
        uVar14 = func_0x08241e24(uStack_40 & 0xff,uStack_3c & 0xff);
        uVar16 = uRam08245a08;
      }
      else {
        uVar14 = (uint)*param_4;
        uVar16 = uRam08245a00;
      }
      func_0x082ee038(uRam082459b0,uVar16,1,uVar14,uVar13,param_3);
      pbVar15 = pbRam08245a18;
      pcVar6 = pcRam08245a10;
      pbVar5 = pbRam08245a0c;
      pcVar4 = pcRam082459f0;
      if (uVar14 == 0x200) {
        func_0x082ee038(uRam082459b0,uRam08245a04,1,*pcRam082459f0,uVar13,param_3);
        aux_0823181c(0,4,0x1f,4,0xff,0,0,0);
        return 1;
      }
      if (uVar14 == 0x3e) {
        bVar1 = *pbRam08245a0c;
        cVar10 = *pcRam08245a10;
        *pbRam08245a0c = bVar1 ^ 1;
        func_0x082ee038(uRam082459b0,uRam08245a14,3,bVar1 ^ 1,*pcVar4,cVar10);
        if (*pcVar6 != '\0') {
          return 0;
        }
        if (*pcVar4 == '\0') {
          return 0;
        }
        if (*pbVar5 != 0) {
          aux_0824d700();
          return 0;
        }
        aux_0824d6d8(2);
        return 0;
      }
      if (1 < (uVar14 - 10 & 0xffff)) {
        return 0;
      }
      if (*pcRam082459f0 != '\x01') {
        return 0;
      }
      uVar13 = (uint)*pbRam08245a18;
      if (uVar14 == 10) {
        iVar11 = func_0x0821e5d4();
        uVar13 = uVar13 + 1;
        if ((int)uVar13 < iVar11) {
code_r0x0824595a:
          uVar13 = uVar13 & 0xff;
          uVar16 = uRam08245a1c;
        }
        else {
          uVar13 = func_0x0821e5d4();
          aux_08243c84();
          uVar16 = uRam08245a1c;
        }
      }
      else {
        if (1 < uVar13) {
          uVar13 = uVar13 - 1;
          goto code_r0x0824595a;
        }
        aux_08243cd4();
        uVar13 = 0;
        uVar16 = uRam08245a1c;
      }
      break;
    case 3:
      if (param_4 == (ushort *)0x0) {
        return 0;
      }
      uVar2 = *param_4;
      func_0x0823e9a8(&uStack_44,&uStack_40,&uStack_3c,param_3);
      pbVar15 = pbRam08245c00;
      if (1 < uVar2 - 10) {
        return 0;
      }
      if (*_DAT_08245bfc != '\x01') {
        return 0;
      }
      bVar1 = *pbRam08245c00;
      if (uVar2 == 10) {
        uVar14 = uStack_3c + bVar1;
        uVar13 = func_0x0821e5d4();
        if (uVar14 < uVar13) {
          cVar10 = (char)uStack_3c;
code_r0x08245a68:
          uVar13 = (uint)(byte)(bVar1 + cVar10);
          uVar16 = uRam08245c04;
        }
        else {
          uVar13 = func_0x0821e5d4();
          uVar16 = uRam08245c04;
        }
      }
      else {
        if (uStack_3c < bVar1) {
          cVar10 = -(char)uStack_3c;
          goto code_r0x08245a68;
        }
        uVar13 = 0;
        uVar16 = uRam08245c04;
      }
      break;
    default:
      goto LAB_0824591a;
    }
    func_0x082ee038(uRam082459b0,uVar16,1,uVar13);
    uVar16 = *puRam082459c8;
    uVar14 = func_0x0821e5d4();
    aux_08247848(uVar16,uVar13,uVar13);
    if (uVar13 == uVar14) {
      func_0x08243bd0();
    }
    *pbVar15 = (byte)uVar13;
  }
  else {
    if (param_2 == 0x1f) {
      if (param_3 == 4) {
        uVar13 = (uint)param_4 & 0xff;
        func_0x082ee038(_DAT_08245c10,_DAT_08245c14,1,uVar13);
        if (uVar13 == 0xff) {
          uVar13 = (uint)(*_DAT_08245bfc == '\0');
        }
        aux_0824560c(uVar13 == 1);
        aux_082454bc(uVar13,1);
        goto LAB_08245b18;
      }
      if (4 < param_3) {
        if (param_3 != 0x94) {
          return 0;
        }
        aux_082455a4(param_4 != (ushort *)0x0);
        func_0x082ee038(_DAT_08245c10,_DAT_08245c0c,1,param_4 != (ushort *)0x0);
        return 0;
      }
      if (1 < param_3 - 1) {
        return 0;
      }
      uVar13 = (uint)(param_3 == 1);
      uStack_3c = CONCAT31(uStack_3c._1_3_,param_3 == 1);
      aux_0824560c(uVar13);
      aux_082454bc(uVar13,0);
      aux_0823ffc8(3,&uStack_3c,1);
      bVar1 = *_DAT_08245c08;
    }
    else {
      if (param_2 != 0x27) {
        return 0;
      }
      uStack_40 = uStack_40 & 0xffff0000;
      uStack_3c = 2;
      iVar11 = func_0x081c62f8(0xf323,&uStack_40,&uStack_3c);
      if (iVar11 == 0) {
        cVar10 = func_0x082ea500(&uStack_40);
      }
      else {
        cVar10 = -1;
      }
      func_0x082ee038(_DAT_08245c10,_DAT_08245c18,2,iVar11,cVar10);
      if (cVar10 == '\0') {
        return 0;
      }
      if (param_3 != 0x7d) {
        return 0;
      }
      uStack_3c = CONCAT31(uStack_3c._1_3_,(char)param_4);
      uVar13 = (uint)((char)param_4 != '\0');
      aux_0824560c(uVar13);
      aux_082454bc(uVar13,0);
      aux_0823ffc8(3,&uStack_3c,1);
LAB_08245b18:
      bVar1 = *_DAT_08245c08;
    }
    if (bVar1 == 0) {
      return 0;
    }
LAB_08245ac2:
    aux_082455a4(uVar13);
  }
LAB_0824591a:
  return 0;
}


/* input 0824b524 : no PUSH {..,LR} found within 0x400 bytes */

/* input 0824afa6 function entry 0824ad6c (created) */

/* WARNING: Control flow encountered bad instruction data */

void aux_0824ad6c(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* input 0824b264 : no PUSH {..,LR} found within 0x400 bytes */

/* input 0824b2c2 : no PUSH {..,LR} found within 0x400 bytes */

/* input 081e4332 function entry 081e3f4c (created) */

/* WARNING: Possible PIC construction at 0x081e400e: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x081e4012) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_081e3f4c(uint param_1,undefined1 *param_2,int param_3,undefined1 *param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  undefined1 *puVar6;
  uint *puVar7;
  uint uStack_20;
  undefined1 *puStack_1c;
  int iStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = param_4;
  iStack_18 = param_3;
  puStack_1c = param_2;
  uStack_20 = param_1;
  uVar4 = _DAT_081e41ec;
  puVar7 = (uint *)register0x00000054;
  if (param_1 != 0xffff) {
    func_0x0826f134();
    iVar1 = func_0x081e79b4(param_1);
    uVar4 = _DAT_081e4368;
    puVar7 = &uStack_20;
    if (((param_2 != (undefined1 *)0x0) && (iVar1 != 0)) && (param_3 != 0)) {
      uStack_20 = param_1;
      func_0x082ee038(_DAT_081e41f0,_DAT_081e41f4,2,*param_2);
      switch(*param_2) {
      case 2:
        puStack_14 = param_2 + 1;
        if (((puStack_14 != (undefined1 *)0x0) && (iVar1 = func_0x081e79b4(param_1), iVar1 != 0)) &&
           (*pcRam081e4200 == '\x01')) {
          func_0x081e9334(param_1,puStack_14);
        }
        break;
      case 3:
        puStack_14 = param_2 + 1;
        if (((puStack_14 != (undefined1 *)0x0) && (iVar1 = func_0x081e79b4(param_1), iVar1 != 0)) &&
           (*pcRam081e4200 == '\x01')) {
          func_0x081e8cc4(param_1,puStack_14);
        }
        break;
      case 4:
        puStack_14 = param_2 + 1;
        if (((puStack_14 != (undefined1 *)0x0) && (iVar1 = func_0x081e79b4(param_1), iVar1 != 0)) &&
           (*pcRam081e4200 == '\x01')) {
          func_0x081e8d74(param_1,puStack_14);
        }
        break;
      case 5:
        if ((param_2 + 1 != (undefined1 *)0x0) && (iVar1 = func_0x081e79b4(param_1), iVar1 != 0)) {
          uStack_20 = (uint)(byte)param_2[2];
          func_0x082ee038(_DAT_081e41f0,uRam081e4204,2,param_2[1]);
          if (*pcRam081e4200 == '\x01') {
            func_0x081e8df4();
          }
          else {
            func_0x081ea4ec(param_1,param_2 + 1);
          }
        }
        break;
      case 6:
        if ((param_2 + 1 != (undefined1 *)0x0) && (iVar1 = func_0x081e79b4(param_1), iVar1 != 0)) {
          uStack_20 = (uint)(byte)param_2[2];
          func_0x082ee038(_DAT_081e41f0,uRam081e4208,2,param_2[1]);
          if (*pcRam081e4200 == '\x01') {
            func_0x081e8e30();
          }
          else {
            func_0x081ea51c(param_1,param_2 + 1);
          }
        }
        break;
      case 7:
        func_0x081e2b60(param_2 + 1,param_1);
        break;
      case 8:
        if (param_2 + 1 != (undefined1 *)0x0) {
          func_0x082ee038(_DAT_081e41f0,uRam081e420c,0);
          if (*pcRam081e4200 == '\x02') {
            func_0x081ea548();
          }
          else {
            func_0x081e8e62(param_1,param_2 + 1);
          }
        }
        break;
      default:
        uVar4 = _DAT_081e4364;
        goto SUB_082eeb08;
      case 10:
        if (((param_2 + 1 != (undefined1 *)0x0) && (iVar1 = func_0x081e79b4(param_1), iVar1 != 0))
           && (func_0x082ee038(_DAT_081e41f0,uRam081e4210,0), *pcRam081e4200 == '\x02')) {
          func_0x081ea798(param_1,param_2 + 1);
        }
        break;
      case 0xb:
        aux_081e2b80(param_2 + 1);
        break;
      case 0xc:
        func_0x081ebaa0(param_1,param_2 + 1);
        break;
      case 0xd:
        func_0x081e2bf8(param_2[1]);
        break;
      case 0xe:
        puVar6 = param_2 + 1;
        uVar4 = uRam081e41f8;
        if (puVar6 == (undefined1 *)0x0) goto SUB_082eeb08;
        uVar5 = (uint)(byte)param_2[1];
        uStack_20 = uVar5;
        func_0x082ee038(_DAT_081e41f0,uRam081e41fc,2,param_1);
        if (*pcRam081e4200 == '\x02') {
          if (uVar5 == 2) {
            func_0x081ea370(param_1,puVar6);
          }
        }
        else if ((*pcRam081e4200 == '\x01') && (uVar5 == 1)) {
          func_0x081e8ba4(param_1,puVar6);
        }
        break;
      case 0xf:
        if (*pcRam081e4200 == '\x02') {
          func_0x081eb1c4();
        }
        else {
          func_0x081e8454(param_1,param_2 + 1);
        }
        break;
      case 0x10:
        if (((param_2 + 1 != (undefined1 *)0x0) && (iVar1 = func_0x081e79b4(param_1), iVar1 != 0))
           && (func_0x082ee038(_DAT_081e41f0,uRam081e4214,0), *pcRam081e4200 == '\x02')) {
          func_0x081e8e64(param_1,param_2 + 1);
        }
        break;
      case 0x11:
        if ((param_2 + 1 != (undefined1 *)0x0) && (iVar1 = func_0x081e79b4(param_1), iVar1 != 0)) {
          func_0x082ee038(uRam081e4348,uRam081e4344,0);
          if (*pcRam081e434c == '\x02') {
            func_0x081ea8ac();
          }
          else {
            func_0x081e8ed4(param_1,param_2 + 1);
          }
        }
        break;
      case 0x12:
        if (((param_2 + 1 != (undefined1 *)0x0) && (iVar1 = func_0x081e79b4(param_1), iVar1 != 0))
           && (func_0x082ee038(uRam081e4348,uRam081e4350,0), *pcRam081e434c == '\x01')) {
          func_0x081e8f04(param_1,param_2 + 1);
        }
        break;
      case 0x13:
        if (((param_2 + 1 != (undefined1 *)0x0) && (iVar1 = func_0x081e79b4(param_1), iVar1 != 0))
           && (func_0x082ee038(uRam081e4348,uRam081e4354,0), *pcRam081e434c == '\x01')) {
          func_0x081e8f70(param_1,param_2 + 1);
        }
        break;
      case 0x14:
        func_0x081e3d54(param_1,param_2[1]);
        break;
      case 0x15:
        if (*pcRam081e434c == '\x02') {
          func_0x081ead48(param_1);
        }
        else {
          func_0x081e8168(param_2[1]);
        }
        break;
      case 0x16:
        if (*pcRam081e434c == '\x01') {
          func_0x081e9158(param_1,param_2 + 1);
        }
        break;
      case 0x17:
        uVar3 = uRam081e4358;
        if ((param_2[1] != '\x05') &&
           (uVar3 = uRam081e435c, uVar4 = uRam081e4360, param_2[1] != '\0')) goto SUB_082eeb08;
        func_0x082ee038(uRam081e4348,uVar3,0);
        if (*pcRam081e434c == '\x02') {
          func_0x081eaca4(param_1,param_2 + 1);
        }
        break;
      case 0x18:
        if (param_2[1] == '\0') {
          aux_08243cd4();
        }
        else {
          aux_08243c84();
        }
        break;
      case 0x30:
        func_0x081e6af8(param_2[1],param_2 + 2);
        break;
      case 0x31:
        func_0x081e6b78(param_2[1],param_2 + 2);
      }
      iVar1 = *_DAT_0826f15c;
      if (iVar1 == 0) {
        return;
      }
      iVar2 = func_0x082eebc8();
      if (iVar2 != 1) {
        func_0x082ee888(iVar1);
        func_0x082ef1b8();
        iVar1 = func_0x082ef2b8(iVar1);
        if (iVar1 == 1) {
          iVar1 = func_0x0826f128();
        }
                    /* WARNING: Could not recover jumptable at 0x082ee080. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*_DAT_082ee084)(iVar1);
        return;
      }
      return;
    }
  }
SUB_082eeb08:
  puVar7[-1] = _DAT_081e41f0;
                    /* WARNING: Could not recover jumptable at 0x082eeb10. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_082eeb14)(puVar7[-1],uVar4,0);
  return;
}


/* input 0820fa12 function entry 0820f914 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0820f914(int param_1,int param_2,uint param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  byte bStack_22;
  byte bStack_21;
  
  func_0x0820922c();
  iVar1 = func_0x08211f48();
  uVar4 = *(undefined4 *)(iVar1 + 4);
  bStack_22 = 0;
  bStack_21 = 0;
  if (param_4 == 0) {
    func_0x0825442c(_DAT_0820fa20 + 0x46,_DAT_0820fa20,0x4ed);
  }
  func_0x08212b30(param_4 + 4,0,&bStack_21);
  bStack_22 = bStack_21;
  if (param_1 == 1) {
    uVar2 = func_0x0821e5b0();
    if (bStack_22 < uVar2) {
      bStack_22 = bStack_22 + 1;
    }
  }
  else if (param_1 == 2) {
    if (bStack_21 != 0) {
      bStack_22 = bStack_21 - 1;
    }
  }
  else if ((param_1 == 3) && (uVar2 = func_0x0821e5b0(), param_3 <= uVar2)) {
    bStack_22 = (byte)param_3;
  }
  uVar3 = _DAT_0820fa2c;
  if ((bStack_21 != bStack_22) && (param_4 != 0)) {
    *(byte *)(iVar1 + 9) = bStack_22;
    func_0x082136cc();
    if (param_2 != 0) {
      func_0x08212978(param_4 + 4,0,&bStack_22);
    }
    uVar2 = func_0x0821e5b0();
    if (uVar2 == bStack_22) {
      aux_08243c84();
    }
    else if (bStack_22 == 0) {
      aux_08243cd4();
    }
    func_0x08232f90();
    func_0x08210ca4(*(undefined4 *)(param_4 + 0x58),bStack_22,param_1);
    uVar3 = 0;
  }
  func_0x082ee038(_DAT_0820fa28,_DAT_0820fa24,9,0,*(undefined1 *)(iVar1 + 9),param_4,uVar4,bStack_21
                  ,bStack_22,param_1,param_2);
  func_0x08209230();
  return uVar3;
}


/* input 08245a20 function entry 082456a0 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_082456a0(undefined4 param_1,uint param_2,uint param_3,ushort *param_4)

{
  byte bVar1;
  ushort uVar2;
  undefined1 *puVar3;
  char *pcVar4;
  byte *pbVar5;
  char *pcVar6;
  undefined4 *puVar7;
  undefined1 uVar8;
  char cVar9;
  char cVar10;
  int iVar11;
  bool bVar12;
  uint uVar13;
  uint uVar14;
  byte *pbVar15;
  undefined4 uVar16;
  byte bStack_4a;
  char cStack_49;
  undefined2 uStack_48;
  undefined4 uStack_44;
  uint uStack_40;
  uint uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_2c;
  undefined2 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  puVar7 = puRam08245c20;
  pbVar15 = _DAT_08245c08;
  pcVar4 = _DAT_08245bfc;
  if (param_2 < 4) {
    switch(param_2) {
    case 0:
      uStack_44 = 1;
      if (param_3 != 0) {
        return 1;
      }
      cVar10 = *pcRam0824599c;
      cVar9 = *pcRam082459a0;
      if ((cVar10 != -1) && (cVar9 == -1)) {
        *pcRam082459a4 = '\x01';
      }
      puVar3 = puRam082459a8;
      func_0x082ee038(uRam082459b0,uRam082459ac,2,cVar10,cVar9);
      uVar16 = func_0x081c62f8(0xf313,puVar3,&uStack_44);
      func_0x082ee038(uRam082459b0,uRam082459b4,2,*puVar3,uVar16);
      puVar3 = puRam082459b8;
      uStack_40 = 1;
      iVar11 = func_0x081c62f8(0xf601,puRam082459b8,&uStack_40);
      if (iVar11 != 0) {
        *puVar3 = 10;
      }
      func_0x08221c08(7,*puVar3);
      func_0x082528d0(&uStack_3c,0,0x24);
      uStack_28 = (ushort)uStack_28._1_1_ << 8;
      uStack_38 = uRam082459bc;
      uStack_1c = 0;
      uStack_2c = uRam082459c0;
      uVar8 = func_0x0821e5d4();
      uStack_24 = 0x11;
      uStack_2c = CONCAT31(CONCAT21(uStack_2c._2_2_,uVar8),uVar8);
      uStack_3c = uStack_3c & 0xffffff00;
      uStack_20 = uRam082459c4;
      uStack_28 = CONCAT11(1,(undefined1)uStack_28);
      uVar16 = aux_08247800(&uStack_3c);
      *puRam082459c8 = uVar16;
      func_0x0824783c();
      uStack_20 = uRam082459cc;
      uStack_3c = CONCAT31(uStack_3c._1_3_,1);
      uStack_24 = 2;
      uStack_28 = 1;
      uVar16 = aux_08247800(&uStack_3c);
      *puRam082459d0 = uVar16;
      func_0x0824783c();
      uStack_38 = uRam082459d4;
      uStack_3c = uRam082459d8;
      uStack_34 = uRam082459dc;
      func_0x081f4adc(&uStack_3c);
      uStack_48 = 0;
      bStack_4a = 0;
      cStack_49 = '\0';
      uStack_3c = 2;
      iVar11 = func_0x081c62f8(0xf323,&uStack_48,&uStack_3c);
      func_0x082ee038(uRam082459b0,uRam082459e0,1,iVar11);
      if (iVar11 == 0) {
        func_0x082ee038(uRam082459b0,uRam082459e8,3,uStack_3c,(undefined1)uStack_48,uStack_48._1_1_)
        ;
        cVar9 = func_0x082ea500(&uStack_48);
        bVar12 = false;
        if (cVar9 == '\0') goto code_r0x08245838;
      }
      if (*pcRam082459a4 == '\0') {
        uVar13 = func_0x081aa6c8(cVar10,&bStack_4a);
        uVar13 = uVar13 & 0xff | (uint)bStack_4a;
code_r0x082457f8:
        bVar12 = uVar13 == 0;
      }
      else {
        uVar13 = aux_081be964(cVar10,&cStack_49);
        if (cStack_49 == '\0') goto code_r0x082457f8;
        bVar12 = false;
      }
      func_0x082ee038(uRam082459b0,uRam082459e4,1,bVar12 == true);
      aux_0824560c(bVar12 == true);
code_r0x08245838:
      aux_082454bc(bVar12,0);
      if ((bVar12 == true) && (*pcRam082459ec != '\0')) {
        aux_082455a4(1);
      }
      func_0x082ee038(uRam082459b0,uRam082459f4,1,*pcRam082459f0);
      func_0x08236274(uRam082459f8);
      return 1;
    case 1:
      if (param_3 == 0x29) {
        uVar13 = 0;
        *_DAT_08245bfc = '\0';
        goto LAB_08245b18;
      }
      if (param_3 != 100) {
        if (param_3 != 0x40) {
          if (param_3 != 0x92) {
            return 0;
          }
          aux_08247848(*puRam08245c24,*pbRam08245c00);
          return 0;
        }
        if (*_DAT_08245bfc != '\x01') {
          return 0;
        }
        aux_0824786e(*puRam08245c20);
        aux_08247842(*puVar7);
        return 0;
      }
      uVar13 = (uint)(param_4 != (ushort *)0x0);
      if (*_DAT_08245c08 == uVar13) {
        return 0;
      }
      func_0x082ee038(_DAT_08245c10,uRam08245c1c,3,(uint)*_DAT_08245c08,uVar13,*_DAT_08245bfc);
      cVar10 = *pcVar4;
      *pbVar15 = param_4 != (ushort *)0x0;
      if (cVar10 != '\x01') {
        return 0;
      }
      goto LAB_08245ac2;
    case 2:
      func_0x0823e980(&uStack_40,&uStack_3c);
      uVar13 = uStack_3c & 0xff;
      func_0x082ee038(uRam082459b0,uRam082459fc,3,uStack_40 & 0xff,uVar13,param_3);
      if (param_4 == (ushort *)0x0) {
        uVar14 = func_0x08241e24(uStack_40 & 0xff,uStack_3c & 0xff);
        uVar16 = uRam08245a08;
      }
      else {
        uVar14 = (uint)*param_4;
        uVar16 = uRam08245a00;
      }
      func_0x082ee038(uRam082459b0,uVar16,1,uVar14,uVar13,param_3);
      pbVar15 = pbRam08245a18;
      pcVar6 = pcRam08245a10;
      pbVar5 = pbRam08245a0c;
      pcVar4 = pcRam082459f0;
      if (uVar14 == 0x200) {
        func_0x082ee038(uRam082459b0,uRam08245a04,1,*pcRam082459f0,uVar13,param_3);
        aux_0823181c(0,4,0x1f,4,0xff,0,0,0);
        return 1;
      }
      if (uVar14 == 0x3e) {
        bVar1 = *pbRam08245a0c;
        cVar10 = *pcRam08245a10;
        *pbRam08245a0c = bVar1 ^ 1;
        func_0x082ee038(uRam082459b0,uRam08245a14,3,bVar1 ^ 1,*pcVar4,cVar10);
        if (*pcVar6 != '\0') {
          return 0;
        }
        if (*pcVar4 == '\0') {
          return 0;
        }
        if (*pbVar5 != 0) {
          aux_0824d700();
          return 0;
        }
        aux_0824d6d8(2);
        return 0;
      }
      if (1 < (uVar14 - 10 & 0xffff)) {
        return 0;
      }
      if (*pcRam082459f0 != '\x01') {
        return 0;
      }
      uVar13 = (uint)*pbRam08245a18;
      if (uVar14 == 10) {
        iVar11 = func_0x0821e5d4();
        uVar13 = uVar13 + 1;
        if ((int)uVar13 < iVar11) {
code_r0x0824595a:
          uVar13 = uVar13 & 0xff;
          uVar16 = uRam08245a1c;
        }
        else {
          uVar13 = func_0x0821e5d4();
          aux_08243c84();
          uVar16 = uRam08245a1c;
        }
      }
      else {
        if (1 < uVar13) {
          uVar13 = uVar13 - 1;
          goto code_r0x0824595a;
        }
        aux_08243cd4();
        uVar13 = 0;
        uVar16 = uRam08245a1c;
      }
      break;
    case 3:
      if (param_4 == (ushort *)0x0) {
        return 0;
      }
      uVar2 = *param_4;
      func_0x0823e9a8(&uStack_44,&uStack_40,&uStack_3c,param_3);
      pbVar15 = pbRam08245c00;
      if (1 < uVar2 - 10) {
        return 0;
      }
      if (*_DAT_08245bfc != '\x01') {
        return 0;
      }
      bVar1 = *pbRam08245c00;
      if (uVar2 == 10) {
        uVar14 = uStack_3c + bVar1;
        uVar13 = func_0x0821e5d4();
        if (uVar14 < uVar13) {
          cVar10 = (char)uStack_3c;
code_r0x08245a68:
          uVar13 = (uint)(byte)(bVar1 + cVar10);
          uVar16 = uRam08245c04;
        }
        else {
          uVar13 = func_0x0821e5d4();
          uVar16 = uRam08245c04;
        }
      }
      else {
        if (uStack_3c < bVar1) {
          cVar10 = -(char)uStack_3c;
          goto code_r0x08245a68;
        }
        uVar13 = 0;
        uVar16 = uRam08245c04;
      }
      break;
    default:
      goto LAB_0824591a;
    }
    func_0x082ee038(uRam082459b0,uVar16,1,uVar13);
    uVar16 = *puRam082459c8;
    uVar14 = func_0x0821e5d4();
    aux_08247848(uVar16,uVar13,uVar13);
    if (uVar13 == uVar14) {
      func_0x08243bd0();
    }
    *pbVar15 = (byte)uVar13;
  }
  else {
    if (param_2 == 0x1f) {
      if (param_3 == 4) {
        uVar13 = (uint)param_4 & 0xff;
        func_0x082ee038(_DAT_08245c10,_DAT_08245c14,1,uVar13);
        if (uVar13 == 0xff) {
          uVar13 = (uint)(*_DAT_08245bfc == '\0');
        }
        aux_0824560c(uVar13 == 1);
        aux_082454bc(uVar13,1);
        goto LAB_08245b18;
      }
      if (4 < param_3) {
        if (param_3 != 0x94) {
          return 0;
        }
        aux_082455a4(param_4 != (ushort *)0x0);
        func_0x082ee038(_DAT_08245c10,_DAT_08245c0c,1,param_4 != (ushort *)0x0);
        return 0;
      }
      if (1 < param_3 - 1) {
        return 0;
      }
      uVar13 = (uint)(param_3 == 1);
      uStack_3c = CONCAT31(uStack_3c._1_3_,param_3 == 1);
      aux_0824560c(uVar13);
      aux_082454bc(uVar13,0);
      aux_0823ffc8(3,&uStack_3c,1);
      bVar1 = *_DAT_08245c08;
    }
    else {
      if (param_2 != 0x27) {
        return 0;
      }
      uStack_40 = uStack_40 & 0xffff0000;
      uStack_3c = 2;
      iVar11 = func_0x081c62f8(0xf323,&uStack_40,&uStack_3c);
      if (iVar11 == 0) {
        cVar10 = func_0x082ea500(&uStack_40);
      }
      else {
        cVar10 = -1;
      }
      func_0x082ee038(_DAT_08245c10,_DAT_08245c18,2,iVar11,cVar10);
      if (cVar10 == '\0') {
        return 0;
      }
      if (param_3 != 0x7d) {
        return 0;
      }
      uStack_3c = CONCAT31(uStack_3c._1_3_,(char)param_4);
      uVar13 = (uint)((char)param_4 != '\0');
      aux_0824560c(uVar13);
      aux_082454bc(uVar13,0);
      aux_0823ffc8(3,&uStack_3c,1);
LAB_08245b18:
      bVar1 = *_DAT_08245c08;
    }
    if (bVar1 == 0) {
      return 0;
    }
LAB_08245ac2:
    aux_082455a4(uVar13);
  }
LAB_0824591a:
  return 0;
}


/* input 08239470 : no PUSH {..,LR} found within 0x400 bytes */
