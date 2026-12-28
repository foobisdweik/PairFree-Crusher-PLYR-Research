/* Functions containing given addresses. */

/* input 08133a9c function entry 08133a9c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08133a9c(undefined4 param_1,char *param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  char *pcVar2;
  undefined4 uVar3;
  
  pcVar2 = _DAT_08133c00;
  func_0x081e7988(_DAT_08133c08,_DAT_08133c04,2,param_1,*_DAT_08133c00,param_2,param_3,param_4);
  if (param_2 == (char *)0x0) {
    func_0x0815e358(_DAT_08133c0c + 0x55,_DAT_08133c0c,0x68d);
  }
  func_0x08177fb8();
  uVar3 = uRam08133c14;
  switch(param_1) {
  case 0:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x0813bb08();
    }
    else {
      uVar3 = func_0x0813a508(param_2);
    }
    break;
  case 1:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x0813bc00();
    }
    else {
      uVar3 = func_0x0813a564(param_2);
    }
    break;
  case 2:
    uVar3 = func_0x08133988(param_2);
    break;
  case 3:
    cVar1 = *pcVar2;
    uVar3 = 1;
    goto code_r0x08133b42;
  case 4:
    cVar1 = *pcVar2;
    uVar3 = 0;
code_r0x08133b42:
    if (cVar1 == '\x02') {
      uVar3 = func_0x0813be74();
    }
    else {
      uVar3 = func_0x0813a674(param_2,uVar3);
    }
    break;
  case 5:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x0813beec(param_2);
    }
    break;
  default:
    goto LAB_08133bae;
  case 8:
    uVar3 = func_0x08132978(param_2,0xffff);
    break;
  case 9:
    uVar3 = func_0x08132998(param_2);
    break;
  case 10:
    uVar3 = func_0x0813d97c(param_2);
    break;
  case 0xb:
    uVar3 = func_0x0813d804(*param_2);
    break;
  case 0xc:
    func_0x0813da68(param_2);
    goto LAB_08133bae;
  case 0xd:
    uVar3 = func_0x08132a10(*param_2);
    break;
  case 0xf:
    func_0x081e7988(_DAT_08133c08,uRam08133c10,0);
    uVar3 = uRam08133c14;
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x0813b9cc(param_2);
    }
    break;
  case 0x11:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x0813bfa4(param_2);
    }
    break;
  case 0x12:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x0813bff8(param_2);
    }
    break;
  case 0x13:
    func_0x08136408(*param_2);
LAB_08133bae:
    uVar3 = 0;
    break;
  case 0x14:
    uVar3 = func_0x08133a20(0xffff,*param_2);
    break;
  case 0x15:
    if (*pcVar2 == '\x02') {
      uVar3 = func_0x0813ccc0(0xffff);
    }
    else {
      uVar3 = func_0x08139f9c(*param_2);
    }
    break;
  case 0x16:
    uVar3 = func_0x08133a84(*param_2);
    break;
  case 0x17:
    uVar3 = func_0x08134de8(*param_2 != '\0');
  }
  func_0x08177fd4();
  return uVar3;
}


/* input 0813cd7c function entry 0813cd0c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0813cd0c(uint param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  undefined1 auStack_24 [8];
  
  iVar1 = func_0x08132a78();
  iVar2 = func_0x081387c4();
  func_0x081e7988(_DAT_0813cdb8,_DAT_0813cdb4,4,*(undefined1 *)(iVar1 + 0xc),param_1,
                  *(undefined1 *)(iVar2 + 3),*(undefined1 *)(iVar2 + 4));
  if (*(byte *)(iVar1 + 0xc) != param_1) {
    *(char *)(iVar1 + 0xc) = (char)param_1;
  }
  for (uVar5 = 0; uVar5 != 7; uVar5 = uVar5 + 1) {
    uVar4 = 1 << (uVar5 & 0xff);
    if (param_1 == 0) {
      if ((*(byte *)(iVar2 + 4) & uVar4) != 0) {
        uVar3 = func_0x08138fe0(uVar4 & 0xff);
        func_0x08138f74(uVar3,auStack_24);
        *(byte *)(iVar2 + 4) = *(byte *)(iVar2 + 4) & ~(byte)uVar4;
        aux_08133a9c(0,auStack_24,2);
      }
    }
    else if ((*(byte *)(iVar2 + 3) & uVar4) != 0) {
      uVar3 = func_0x08138fe0(uVar4 & 0xff);
      func_0x08138f74(uVar3,auStack_24);
      aux_08133a9c(1,auStack_24,2);
      *(byte *)(iVar2 + 4) = *(byte *)(iVar2 + 4) | (byte)uVar4;
    }
  }
  if ((param_1 != 0) && (*(char *)(iVar1 + 6) != '\0')) {
    func_0x08130f30();
  }
  return;
}


/* input 0813cdae function entry 0813cd0c (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0813cd0c(uint param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  undefined1 auStack_24 [8];
  
  iVar1 = func_0x08132a78();
  iVar2 = func_0x081387c4();
  func_0x081e7988(_DAT_0813cdb8,_DAT_0813cdb4,4,*(undefined1 *)(iVar1 + 0xc),param_1,
                  *(undefined1 *)(iVar2 + 3),*(undefined1 *)(iVar2 + 4));
  if (*(byte *)(iVar1 + 0xc) != param_1) {
    *(char *)(iVar1 + 0xc) = (char)param_1;
  }
  for (uVar5 = 0; uVar5 != 7; uVar5 = uVar5 + 1) {
    uVar4 = 1 << (uVar5 & 0xff);
    if (param_1 == 0) {
      if ((*(byte *)(iVar2 + 4) & uVar4) != 0) {
        uVar3 = func_0x08138fe0(uVar4 & 0xff);
        func_0x08138f74(uVar3,auStack_24);
        *(byte *)(iVar2 + 4) = *(byte *)(iVar2 + 4) & ~(byte)uVar4;
        aux_08133a9c(0,auStack_24,2);
      }
    }
    else if ((*(byte *)(iVar2 + 3) & uVar4) != 0) {
      uVar3 = func_0x08138fe0(uVar4 & 0xff);
      func_0x08138f74(uVar3,auStack_24);
      aux_08133a9c(1,auStack_24,2);
      *(byte *)(iVar2 + 4) = *(byte *)(iVar2 + 4) | (byte)uVar4;
    }
  }
  if ((param_1 != 0) && (*(char *)(iVar1 + 6) != '\0')) {
    func_0x08130f30();
  }
  return;
}


/* input 0812ed1c function entry 0812ed10 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0812ed10(undefined4 param_1,undefined4 param_2)

{
  if (*_DAT_0812ed34 == 2) {
    aux_08133a9c();
  }
  else {
    func_0x081e7808(_DAT_0812ed3c,_DAT_0812ed38,2,param_1,*_DAT_0812ed34,param_2);
  }
  return 0;
}

