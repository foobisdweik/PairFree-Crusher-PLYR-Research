/* Functions containing given addresses. */

/* input 08237e08 function entry 08237db4 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08237db4(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  func_0x082ee038(_DAT_08237e18,_DAT_08237e14,1,param_1);
  if (param_2 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = param_3;
    if (param_1 == 10) {
      iVar1 = (uint)*(ushort *)(param_2 + 6) + param_3;
    }
    iVar1 = func_0x082ee408(iVar1);
    if (iVar1 == 0) {
      return;
    }
    func_0x082ee988(iVar1,param_2,param_3);
    if (param_1 == 10) {
      *(int *)(iVar1 + 8) = iVar1 + 0xc;
      func_0x082ee988(iVar1 + 0xc,*(undefined4 *)(param_2 + 8),*(undefined2 *)(param_2 + 6));
    }
  }
  aux_0823181c(0,2,10,param_1,iVar1,param_3,0,0);
  return;
}

