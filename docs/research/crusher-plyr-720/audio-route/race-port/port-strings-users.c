/* Functions containing given addresses. */

/* input 081ebc78 function entry 081ebbe8 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint aux_081ebbe8(uint param_1,int param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  uint uStack_2c;
  uint auStack_28 [4];
  
  uVar3 = 0;
  iStack_38 = 0;
  iStack_34 = 0;
  iStack_30 = param_2;
  uStack_2c = param_3;
  func_0x082ef1e8(1,&iStack_38);
  uVar1 = _DAT_081ebc84;
  do {
    while( true ) {
      do {
        if (param_3 <= uVar3) goto LAB_081ebc58;
        func_0x082ef1e8(1,&iStack_34);
        if ((uVar1 < (uint)(iStack_34 - iStack_38)) ||
           (iVar2 = func_0x081c24a8(param_1 & 0xff,0,auStack_28), iVar2 != 0)) goto LAB_081ebc58;
        uStack_2c = param_3 - uVar3;
        if (auStack_28[0] <= param_3 - uVar3) {
          uStack_2c = auStack_28[0];
        }
        iStack_30 = param_2 + uVar3;
      } while (uStack_2c == 0);
      iVar2 = func_0x082ee768(param_1,&iStack_30,1,&iStack_3c);
      if (iVar2 != 0) break;
      uVar3 = uVar3 + iStack_3c;
    }
  } while (iVar2 == 0xd);
LAB_081ebc58:
  func_0x081f3fe4(param_2,param_3 & 0xffff,_DAT_081ebc78);
  func_0x082ee038(_DAT_081ebc80,_DAT_081ebc7c,2,param_3,uVar3);
  return uVar3;
}


/* input 081ed80c function entry 081ed728 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_081ed728(void)

{
  undefined1 uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 auStack_7c [4];
  undefined4 uStack_78;
  int iStack_74;
  undefined4 uStack_70;
  undefined1 auStack_60 [4];
  undefined4 uStack_5c;
  int iStack_58;
  undefined1 auStack_3c [4];
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined1 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_24;
  
  func_0x082528d0(auStack_7c,0,0x1c);
  func_0x082528d0(auStack_60,0,0x24);
  uVar1 = *_DAT_081ed7fc;
  auStack_3c[0] = 2;
  uStack_38 = 1;
  aux_081a77e4(uVar1,auStack_3c);
  aux_081a76b0(uVar1,_DAT_081ed800,0);
  func_0x082edee8(uVar1);
  func_0x082528d0(auStack_7c,0,0x1c);
  iStack_74 = _DAT_081ed804;
  *(undefined4 *)(_DAT_081ed804 + 4) = 0x800;
  *(undefined4 *)(iStack_74 + 8) = 0x800;
  *(undefined1 *)(iStack_74 + 0x18) = 1;
  *(undefined4 *)(iStack_74 + 0x14) = 0x30c;
  auStack_7c[0] = 2;
  uStack_78 = 3;
  uStack_70 = _DAT_081ed808;
  iStack_58 = func_0x081ec2a0(auStack_7c);
  if (iStack_58 == 0) {
    func_0x082528d0(auStack_60,0,0x24);
    uStack_5c = 3;
    auStack_60[0] = 2;
    iVar3 = func_0x081ec414(auStack_60);
    if (iVar3 == 0) {
      func_0x082528d0(auStack_3c,0,0x24);
      func_0x082528d0(auStack_3c,0,0x24);
      uStack_34 = _DAT_081ed80c;
      auStack_3c[0] = 2;
      uStack_24 = _DAT_081ed810;
      uStack_38 = 3;
      uStack_2c = _DAT_081ed814;
      uStack_30 = 0xff;
      func_0x081ec414(auStack_3c);
      uVar2 = _DAT_081ed81c;
      puVar4 = _DAT_081ed818 + 4;
      *_DAT_081ed818 = 2;
      func_0x081c20fc(2,uVar2,puVar4);
    }
  }
  return;
}


/* input 081f9d5c function entry 081f9d1c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_081f9d1c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  piVar1 = _DAT_081f9d54;
  if (*_DAT_081f9d54 != 0) {
    return;
  }
  iVar2 = func_0x082edf08(_DAT_081f9d5c,9000,0,0,_DAT_081f9d58,param_2,param_3);
  *piVar1 = iVar2;
  uVar3 = _DAT_081f9d68;
  if (iVar2 == 0) {
    uVar3 = _DAT_081f9d60;
  }
                    /* WARNING: Could not recover jumptable at 0x082ee040. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*_DAT_082ee044)(_DAT_081f9d64,uVar3,0);
  return;
}


/* input 08317668 : no PUSH {..,LR} found within 0x400 bytes */

/* input 08317684 : no PUSH {..,LR} found within 0x400 bytes */

/* input 083176a0 : no PUSH {..,LR} found within 0x400 bytes */

/* input 0831d170 : no PUSH {..,LR} found within 0x400 bytes */

/* input 0831d17c : no PUSH {..,LR} found within 0x400 bytes */
