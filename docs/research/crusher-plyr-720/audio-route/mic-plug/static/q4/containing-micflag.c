/* Functions containing given addresses. */

/* input 0814bbd0 function entry 0814bb48 (created) */

void aux_0814bb48(int param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined1 *puVar4;
  int iVar5;
  byte bStack_4d;
  undefined4 uStack_4c;
  undefined2 uStack_48;
  undefined1 uStack_44;
  undefined1 auStack_43 [51];
  
  func_0x0814bad8(0x2010,0);
  uStack_4c = 0;
  uStack_48 = 0;
  func_0x08152250(&uStack_44,0,0x31);
  bStack_4d = 7;
  if (param_1 == 0) {
    uVar2 = 3;
  }
  else {
    uVar2 = 2;
  }
  func_0x0814b774(uVar2,&uStack_44,&bStack_4d);
  puVar4 = auStack_43;
  for (iVar5 = 0; iVar5 < (int)(uint)bStack_4d; iVar5 = iVar5 + 1) {
    uVar1 = puVar4[-1];
    iVar3 = func_0x081e3ed8(puVar4,&uStack_4c,6);
    if (iVar3 != 0) {
      func_0x0814bad8(0x2011,uVar1,puVar4);
    }
    puVar4 = puVar4 + 7;
  }
  return;
}

