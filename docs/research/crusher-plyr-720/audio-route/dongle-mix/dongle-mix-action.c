/* Functions containing given addresses. */

/* input 08132998 function entry 08132998 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_08132998(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  byte *pbVar6;
  undefined1 *puVar7;
  int iVar8;
  undefined4 extraout_r1;
  undefined4 extraout_r2;
  uint uVar9;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  undefined4 uVar10;
  uint uVar11;
  
  uVar10 = 0;
  if (param_1 != 0) {
    func_0x081e7988(_DAT_08132a04,_DAT_08132a00,4,0,*(undefined1 *)(param_1 + 1),
                    *(undefined1 *)(param_1 + 2),*(undefined1 *)(param_1 + 3),param_4);
    func_0x081e7988(_DAT_08132a04,_DAT_08132a00,4,1,*(undefined1 *)(param_1 + 4),
                    *(undefined1 *)(param_1 + 5),*(undefined1 *)(param_1 + 6));
    uVar10 = _DAT_08132a0c;
    if ((*(char *)(param_1 + 1) == '\x01') && (*(char *)(param_1 + 4) == '\x01')) {
      uVar9 = (uint)*_DAT_08132a08;
      if (uVar9 != 2) {
        uVar9 = func_0x081397ac();
        iVar8 = func_0x081387c4();
        uVar10 = _DAT_0813a808;
        if (param_1 != 0) {
          func_0x081e7988(_DAT_0813a804,_DAT_0813a800,0);
          func_0x08134920(iVar8 + 7,param_1);
          uVar10 = 0;
          for (uVar11 = 0; uVar11 < uVar9; uVar11 = uVar11 + 1) {
            pbVar6 = (byte *)func_0x08139814(uVar11 & 0xff);
            if ((((pbVar6 != (byte *)0x0) && (*(short *)(pbVar6 + 2) != -1)) && (3 < *pbVar6)) &&
               (puVar7 = (undefined1 *)func_0x0813492c(8), puVar7 != (undefined1 *)0x0)) {
              *puVar7 = 0xb;
              func_0x08134920(puVar7 + 1,param_1,7);
              uVar10 = func_0x0813d864(*(undefined2 *)(pbVar6 + 2),puVar7,8);
              func_0x08134946(puVar7);
            }
          }
        }
        return uVar10;
      }
      iVar8 = func_0x081387c4();
      func_0x081e7988(_DAT_0813c080,_DAT_0813c07c,0);
      if (param_1 == 0) {
        return _DAT_0813c084;
      }
      func_0x08134920(iVar8 + 7,param_1);
      uVar4 = _DAT_08137f98;
      uVar5 = _DAT_08137f84;
      uVar2 = _DAT_08137f7c;
      uVar10 = _DAT_08137f78;
      if (param_1 == 0) {
        func_0x0815e358(_DAT_08137f94 + 0x5f,_DAT_08137f94,0xb5c,uVar9,0,extraout_r1,extraout_r2,
                        uVar9,unaff_r4,unaff_r5);
      }
      else {
        for (iVar8 = 0; iVar3 = _DAT_08137f80, iVar8 != 2; iVar8 = iVar8 + 1) {
          func_0x081e7988(uVar2,uVar10,4,iVar8,*(undefined1 *)(param_1 + 1),
                          *(undefined1 *)(param_1 + 2),*(undefined1 *)(param_1 + 3));
          cVar1 = *(char *)(param_1 + 1);
          if (cVar1 == '\x01') {
            uVar5 = _DAT_08137f88;
            if ((*(char *)(param_1 + 2) == '\0') ||
               (uVar5 = _DAT_08137f8c, *(char *)(param_1 + 2) == '\x01')) {
LAB_08137f2a:
              func_0x081e79b8(uVar5,param_1 + 1,3);
            }
          }
          else {
            uVar5 = _DAT_08137f90;
            if ((cVar1 == '\x03') || (uVar5 = uVar4, cVar1 == '\x05')) goto LAB_08137f2a;
          }
          param_1 = param_1 + 3;
        }
        if ((*(char *)(_DAT_08137f80 + 0x13) == '\0') ||
           (iVar8 = func_0x08136a30(0), uVar5 = _DAT_08137f84, iVar8 == 0)) {
          uVar5 = 0;
        }
        if ((*(char *)(iVar3 + 0x33) != '\0') && (iVar8 = func_0x08136a30(1), iVar8 != 0)) {
          uVar5 = _DAT_08137f84;
        }
      }
      return uVar5;
    }
  }
  return uVar10;
}

