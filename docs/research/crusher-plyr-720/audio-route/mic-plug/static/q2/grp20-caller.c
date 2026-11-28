/* Functions containing given addresses. */

/* input 082469c4 function entry 08246928 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08246928(int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  
  iVar2 = func_0x082ee408(0x408);
  if (iVar2 == 0) {
    return 0xffffffff;
  }
  func_0x082528d0(iVar2,0,0x408);
  *(undefined4 *)(iVar2 + 0x404) = 0x40;
  iVar5 = *param_1 + param_1[2] + 1;
  iVar3 = func_0x082ea724(iVar5,_DAT_082469ec,2,param_1[2] + 1,param_4);
  if (iVar3 == 0) {
    uVar4 = 1;
  }
  else {
    iVar3 = func_0x082ea724(iVar5,_DAT_082469f0,3);
    uVar4 = 0;
    if (iVar3 != 0) {
      iVar3 = func_0x082ea724(iVar5,_DAT_082469f4,8);
      if (iVar3 == 0) {
        iVar3 = func_0x082eb4cc(iVar5,0x2c);
        func_0x082ee038(_DAT_082469fc,_DAT_082469f8,0);
        iVar5 = func_0x082ea724(iVar3 + 1,_DAT_082469ec,2);
        if (iVar5 == 0) {
          uVar4 = 1;
          *(undefined4 *)(iVar2 + 0x404) = 0x40;
        }
        else {
          iVar3 = func_0x082ea724(iVar3 + 1,_DAT_082469f0,3);
          if (iVar3 != 0) goto LAB_082469dc;
          *(undefined4 *)(iVar2 + 0x404) = 0x40;
          uVar4 = 0;
        }
        func_0x08245c28(uVar4);
      }
      else {
LAB_082469dc:
        *(undefined4 *)(iVar2 + 0x404) = 0x80;
      }
      goto LAB_08246968;
    }
  }
  func_0x0824690c(uVar4);
  *(undefined4 *)(iVar2 + 0x404) = 0x40;
LAB_08246968:
  uVar1 = func_0x081a61a8(iVar2);
  *(undefined2 *)(iVar2 + 0x400) = uVar1;
  func_0x081d27e8(iVar2);
  func_0x082ee4a8(iVar2);
  return 0;
}


/* input 08245c44 function entry 08245c28 (created) */

void aux_08245c28(undefined4 param_1)

{
  aux_0823181c(0,3,0x20,2,param_1,0,0,0);
  return;
}

