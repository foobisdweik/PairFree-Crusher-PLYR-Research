/* Functions containing given addresses. */

/* input 08245c3c function entry 08245c28 (created) */

void aux_08245c28(undefined4 param_1)

{
  aux_0823181c(0,3,0x20,2,param_1,0,0,0);
  return;
}


/* input 08245e58 function entry 08245e10 (created) */

void aux_08245e10(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uStack_1c;
  undefined1 auStack_18 [8];
  
  aux_08247848();
  if (param_4 == 0) {
    iVar1 = func_0x0821e5e0();
    if (iVar1 == param_2) goto LAB_08243bac;
    iVar1 = func_0x0821e5e0();
  }
  else {
    iVar1 = func_0x0821e5ec();
    if (iVar1 == param_2) goto LAB_08243bac;
    iVar1 = func_0x0821e5ec();
  }
  if (iVar1 != param_3) {
    return;
  }
LAB_08243bac:
  func_0x082528d0(auStack_18,0,0x10);
  uStack_1c = 10;
  func_0x082439a4(&uStack_1c,0);
  return;
}


/* input 08246902 : no PUSH {..,LR} found within 0x400 bytes */

/* input 08245f50 function entry 08245f50 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool aux_08245f50(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = *(byte *)(_DAT_08245f8c + 3);
  if (*(byte *)(_DAT_08245f8c + 3) < *(byte *)(_DAT_08245f8c + 2)) {
    bVar2 = *(byte *)(_DAT_08245f8c + 2);
  }
  bVar1 = *(byte *)(_DAT_08245f94 + 3);
  if (*(byte *)(_DAT_08245f94 + 3) < *(byte *)(_DAT_08245f94 + 2)) {
    bVar1 = *(byte *)(_DAT_08245f94 + 2);
  }
  func_0x082ee038(_DAT_08245f98,_DAT_08245f90,2,bVar1,bVar2,param_2,param_3);
  return bVar2 == 100 || bVar1 == 100;
}


/* input 08245f9c function entry 08245f9c (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool aux_08245f9c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = *(byte *)(_DAT_08245fd4 + 3);
  if (*(byte *)(_DAT_08245fd4 + 2) <= *(byte *)(_DAT_08245fd4 + 3)) {
    bVar2 = *(byte *)(_DAT_08245fd4 + 2);
  }
  bVar1 = *(byte *)(_DAT_08245fdc + 2);
  if (*(byte *)(_DAT_08245fdc + 3) <= *(byte *)(_DAT_08245fdc + 2)) {
    bVar1 = *(byte *)(_DAT_08245fdc + 3);
  }
  func_0x082ee038(_DAT_08245fe0,_DAT_08245fd8,2,bVar1,bVar2,param_2,param_3);
  return bVar2 == 0 || bVar1 == 0;
}

