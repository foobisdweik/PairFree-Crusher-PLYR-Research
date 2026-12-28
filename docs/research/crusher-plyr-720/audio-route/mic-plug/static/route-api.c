/* Functions containing given addresses. */

/* input 08247842 function entry 08247842 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08247842(undefined1 *param_1)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  int iVar3;
  
  if (param_1 != (undefined1 *)0x0) {
    uVar1 = *param_1;
    puVar2 = (undefined1 *)func_0x082ee408(8);
    if (puVar2 != (undefined1 *)0x0) {
      *puVar2 = uVar1;
      *(undefined4 *)(puVar2 + 4) = 1;
      iVar3 = aux_0823181c(0,4,0x36,3,puVar2,8,0,0);
      if (iVar3 != 0) {
        func_0x082ee4a8(puVar2);
        func_0x082eeb08(_DAT_08246c60,_DAT_08246c5c,3,uVar1,1,iVar3);
      }
    }
    return;
  }
  return;
}


/* input 08247848 function entry 08247848 (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_08247848(undefined1 *param_1,undefined1 param_2,undefined1 param_3)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  int iVar3;
  
  if (param_1 == (undefined1 *)0x0) {
    return;
  }
  param_1[0x10] = param_2;
  param_1[0x11] = param_3;
  if (param_1 != (undefined1 *)0x0) {
    uVar1 = *param_1;
    puVar2 = (undefined1 *)func_0x082ee408(8);
    if (puVar2 != (undefined1 *)0x0) {
      *puVar2 = uVar1;
      *(undefined4 *)(puVar2 + 4) = 4;
      iVar3 = aux_0823181c(0,4,0x36,3,puVar2,8,0,0);
      if (iVar3 != 0) {
        func_0x082ee4a8(puVar2);
        func_0x082eeb08(_DAT_08246c60,_DAT_08246c5c,3,uVar1,4,iVar3);
      }
    }
    return;
  }
  return;
}


/* input 0824786e function entry 0824786e (existing) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void aux_0824786e(undefined1 *param_1)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  int iVar3;
  
  if (param_1 != (undefined1 *)0x0) {
    uVar1 = *param_1;
    puVar2 = (undefined1 *)func_0x082ee408(8);
    if (puVar2 != (undefined1 *)0x0) {
      *puVar2 = uVar1;
      *(undefined4 *)(puVar2 + 4) = 2;
      iVar3 = aux_0823181c(0,4,0x36,3,puVar2,8,0,0);
      if (iVar3 != 0) {
        func_0x082ee4a8(puVar2);
        func_0x082eeb08(_DAT_08246c60,_DAT_08246c5c,3,uVar1,2,iVar3);
      }
    }
    return;
  }
  return;
}

