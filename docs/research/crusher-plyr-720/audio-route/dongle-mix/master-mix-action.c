/* Functions containing given addresses. */

/* input 081e2b80 function entry 081e2b80 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081e2b80(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  byte *pbVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  
  uVar5 = 0;
  if (param_1 != 0) {
    func_0x082ee038(_DAT_081e2bec,_DAT_081e2be8,4,0,*(undefined1 *)(param_1 + 1),
                    *(undefined1 *)(param_1 + 2),*(undefined1 *)(param_1 + 3),param_4);
    func_0x082ee038(_DAT_081e2bec,_DAT_081e2be8,4,1,*(undefined1 *)(param_1 + 4),
                    *(undefined1 *)(param_1 + 5),*(undefined1 *)(param_1 + 6));
    uVar5 = _DAT_081e2bf4;
    if ((*(char *)(param_1 + 1) == '\x01') && (*(char *)(param_1 + 4) == '\x01')) {
      if (*_DAT_081e2bf0 != '\x02') {
        uVar1 = func_0x081e79a0();
        iVar4 = func_0x081e6cc8();
        uVar5 = _DAT_081e89d4;
        if (param_1 != 0) {
          func_0x082ee038(_DAT_081e89d0,_DAT_081e89cc,0);
          func_0x081e4bf8(iVar4 + 7,param_1);
          uVar5 = 0;
          for (uVar6 = 0; uVar6 < uVar1; uVar6 = uVar6 + 1) {
            pbVar2 = (byte *)func_0x081e7a04(uVar6 & 0xff);
            if ((((pbVar2 != (byte *)0x0) && (*(short *)(pbVar2 + 2) != -1)) && (3 < *pbVar2)) &&
               (puVar3 = (undefined1 *)func_0x081e4c04(8), puVar3 != (undefined1 *)0x0)) {
              *puVar3 = 0xb;
              func_0x081e4bf8(puVar3 + 1,param_1,7);
              uVar5 = func_0x081eb8e8(*(undefined2 *)(pbVar2 + 2),puVar3,8);
              func_0x081e4c1e(puVar3);
            }
          }
        }
        return uVar5;
      }
      iVar4 = func_0x081e6cc8();
      func_0x082ee038(_DAT_081ea248,_DAT_081ea244,0);
      if (param_1 == 0) {
        return _DAT_081ea24c;
      }
      func_0x081e4bf8(iVar4 + 7,param_1);
      return _DAT_081e6a24;
    }
  }
  return uVar5;
}

