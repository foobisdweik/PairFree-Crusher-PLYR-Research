/* Functions containing given addresses. */

/* input 081f4164 function entry 081f4054 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081f4054(byte *param_1,undefined4 param_2,undefined4 param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ushort *puVar5;
  ushort *puVar6;
  
  if (param_1 != (byte *)0x0) {
    func_0x082ee038(_DAT_081f415c,_DAT_081f4158,3,param_1[1],*(undefined2 *)(param_1 + 4),
                    *param_1 >> 4,param_3);
    func_0x081f4010(param_1,0);
    switch(param_1[1]) {
    case 0x5a:
    case 0x5c:
code_r0x081f409e:
      puVar6 = puRam081f4160;
      iVar2 = 0;
      puVar5 = puRam081f4160;
      do {
        if (iVar2 == 0x21) {
code_r0x081f4130:
          iVar3 = 0;
code_r0x081f40d2:
          if (iVar2 != 0x21) {
            return iVar3;
          }
          iVar2 = 0;
          puVar6 = puRam081f4168;
          while( true ) {
            if (*piRam081f4164 == iVar2) {
              return iVar3;
            }
            if ((*puVar6 <= *(ushort *)(param_1 + 4)) && (*(ushort *)(param_1 + 4) <= puVar6[1]))
            break;
            iVar2 = iVar2 + 1;
            puVar6 = puVar6 + 4;
          }
          iVar2 = (**(code **)(puRam081f4168 + iVar2 * 4 + 2))
                            (param_1,*(undefined2 *)(param_1 + 2),param_2);
          if (iVar2 == 0) {
            return 0;
          }
          func_0x081f3ec4(*(undefined2 *)(param_1 + 4));
          iVar2 = func_0x081ed12e(iVar2);
          func_0x081f4010(iVar2 + 6,2);
          return iVar2;
        }
        uVar1 = *(ushort *)(param_1 + 4);
        if ((*puVar5 <= uVar1) && (uVar1 <= puVar5[1])) {
          if (((*param_1 & 0xf0) != 0x10) ||
             (iVar3 = func_0x081f1934(uVar1,param_1[1],param_2), iVar3 == 0)) {
            iVar4 = (**(code **)(puVar6 + iVar2 * 4 + 2))
                              (param_1,*(undefined2 *)(param_1 + 2),param_2);
            iVar3 = 0;
            if (iVar4 != 0) {
              func_0x081f3ec4(*(undefined2 *)(param_1 + 4));
              iVar3 = func_0x081ed12e(iVar4);
              func_0x081f4010(iVar3 + 6,1);
            }
            goto code_r0x081f40d2;
          }
          goto code_r0x081f4130;
        }
        iVar2 = iVar2 + 1;
        puVar5 = puVar5 + 4;
      } while( true );
    case 0x5b:
    case 0x5d:
      iVar2 = func_0x081ecf1c(param_2);
      iVar3 = func_0x081ed9d8();
      if (iVar2 != iVar3) goto code_r0x081f409e;
    }
  }
  return 0;
}


/* input 081f4168 function entry 081f4054 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int aux_081f4054(byte *param_1,undefined4 param_2,undefined4 param_3)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  ushort *puVar5;
  ushort *puVar6;
  
  if (param_1 != (byte *)0x0) {
    func_0x082ee038(_DAT_081f415c,_DAT_081f4158,3,param_1[1],*(undefined2 *)(param_1 + 4),
                    *param_1 >> 4,param_3);
    func_0x081f4010(param_1,0);
    switch(param_1[1]) {
    case 0x5a:
    case 0x5c:
code_r0x081f409e:
      puVar6 = puRam081f4160;
      iVar2 = 0;
      puVar5 = puRam081f4160;
      do {
        if (iVar2 == 0x21) {
code_r0x081f4130:
          iVar3 = 0;
code_r0x081f40d2:
          if (iVar2 != 0x21) {
            return iVar3;
          }
          iVar2 = 0;
          puVar6 = puRam081f4168;
          while( true ) {
            if (*piRam081f4164 == iVar2) {
              return iVar3;
            }
            if ((*puVar6 <= *(ushort *)(param_1 + 4)) && (*(ushort *)(param_1 + 4) <= puVar6[1]))
            break;
            iVar2 = iVar2 + 1;
            puVar6 = puVar6 + 4;
          }
          iVar2 = (**(code **)(puRam081f4168 + iVar2 * 4 + 2))
                            (param_1,*(undefined2 *)(param_1 + 2),param_2);
          if (iVar2 == 0) {
            return 0;
          }
          func_0x081f3ec4(*(undefined2 *)(param_1 + 4));
          iVar2 = func_0x081ed12e(iVar2);
          func_0x081f4010(iVar2 + 6,2);
          return iVar2;
        }
        uVar1 = *(ushort *)(param_1 + 4);
        if ((*puVar5 <= uVar1) && (uVar1 <= puVar5[1])) {
          if (((*param_1 & 0xf0) != 0x10) ||
             (iVar3 = func_0x081f1934(uVar1,param_1[1],param_2), iVar3 == 0)) {
            iVar4 = (**(code **)(puVar6 + iVar2 * 4 + 2))
                              (param_1,*(undefined2 *)(param_1 + 2),param_2);
            iVar3 = 0;
            if (iVar4 != 0) {
              func_0x081f3ec4(*(undefined2 *)(param_1 + 4));
              iVar3 = func_0x081ed12e(iVar4);
              func_0x081f4010(iVar3 + 6,1);
            }
            goto code_r0x081f40d2;
          }
          goto code_r0x081f4130;
        }
        iVar2 = iVar2 + 1;
        puVar5 = puVar5 + 4;
      } while( true );
    case 0x5b:
    case 0x5d:
      iVar2 = func_0x081ecf1c(param_2);
      iVar3 = func_0x081ed9d8();
      if (iVar2 != iVar3) goto code_r0x081f409e;
    }
  }
  return 0;
}

