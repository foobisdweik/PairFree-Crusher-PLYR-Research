/* Functions containing given addresses. */

/* input 08233fea function entry 08233f64 (created) */

int aux_08233f64(undefined4 param_1,uint param_2,code *param_3,code *param_4,undefined4 param_5)

{
  undefined2 uVar1;
  int iVar2;
  undefined4 uVar3;
  byte bVar4;
  code *pcVar5;
  byte bVar6;
  char cStack_26;
  byte bStack_25;
  undefined1 auStack_24 [8];
  
  if (0x14 < param_2) {
    if (param_2 == 0x23) {
      if (param_3 == (code *)0x9) {
        func_0x08241fa8(param_4,param_5,0);
      }
    }
    else if ((param_2 == 0x27) && (param_3 == (code *)0x7e)) {
      aux_08241970();
      goto LAB_08233fda;
    }
    goto LAB_08233fb6;
  }
  switch(param_2) {
  case 0:
    if (param_3 == (code *)0x0) {
      func_0x082ee038(uRam0823422c,uRam08234228);
      func_0x08241c0c();
      aux_082417c8();
      aux_0823181c(0,2,1,0x81,0,0,0,10000);
    }
    break;
  case 1:
    if (param_3 == (code *)&Reserved5) {
      bVar6 = (byte)*param_4 & 0xf;
      bVar4 = (byte)*param_4 >> 4;
      func_0x082ee038(uRam0823422c,uRam08234238,4,bVar6,param_4[1],*(undefined2 *)(param_4 + 2),
                      bVar4);
      if (bVar6 == 1) {
        if (3 < bVar4) {
          bVar4 = 4;
        }
        func_0x0824226c(param_4[1],*(undefined2 *)(param_4 + 2),bVar4);
        iVar2 = 1;
        goto LAB_082340c2;
      }
      if (bVar6 == 2) {
        func_0x08242208(param_4[1],0,5);
      }
      else if (bVar6 == 3) {
        func_0x08242304(param_4[1],3,(char)*(undefined2 *)(param_4 + 2));
      }
    }
    else if (&Reserved5 < param_3) {
      if (param_3 == (code *)0xb7) {
        func_0x082ee038(uRam0823422c,uRam0823423c,4,*param_4,param_4[1],param_4[2],param_4[3]);
        func_0x08242380(param_4);
      }
      else if (param_3 < (code *)0xb8) {
        if (param_3 != (code *)0x81) {
          if (((param_3 == (code *)0x94) &&
              (func_0x082ee038(uRam0823422c,uRam08234230,1,param_4 != (code *)0x0),
              param_4 != (code *)0x0)) && (iVar2 = func_0x08235668(), iVar2 != 0)) {
            func_0x082356e4();
          }
          goto LAB_08233fb6;
        }
        func_0x081c63b4(0xf010);
      }
      else {
        if (param_3 != (code *)0xbb) goto LAB_08233fb6;
        func_0x08242432(param_4,param_5);
      }
    }
    else if (param_3 == (code *)0x2e) {
      func_0x08243bac(param_4);
      uVar3 = uRam08234234;
      pcVar5 = param_4;
code_r0x08234082:
      func_0x082ee038(uRam0823422c,uVar3,1,pcVar5);
    }
    else if (param_3 < (code *)0x2f) {
      if (param_3 == (code *)&BusFault) {
        func_0x0824fac4();
      }
      else {
        if (param_3 != (code *)0x15) goto LAB_08233fb6;
        func_0x08241e6c();
        func_0x08241f80();
      }
    }
    else {
      if (param_3 != (code *)0x2f) goto LAB_08233fb6;
      if (param_4 != (code *)0x0) {
        (*param_4)();
      }
    }
    break;
  case 2:
    if (param_4 != (code *)0x0) {
      func_0x0823e980(&bStack_25,auStack_24);
      if (param_3 == (code *)0xffff) {
        func_0x082ee038(uRam0823422c,uRam08234240,1);
      }
      else {
        uVar3 = uRam08234244;
        pcVar5 = param_3;
        if (*(short *)param_4 != 0) goto code_r0x08234082;
        if (bStack_25 - 0x21 < 4) {
          bStack_25 = 0x18;
        }
        uVar1 = func_0x08241e24(bStack_25,auStack_24[0]);
        *(undefined2 *)param_4 = uVar1;
      }
    }
    goto LAB_08233fb6;
  case 3:
    if (param_4 != (code *)0x0) {
      func_0x0823e9a8(&cStack_26,&bStack_25,auStack_24,param_3);
      if (cStack_26 == '\0') {
        if (bStack_25 == 0) {
          uVar1 = 10;
        }
        else {
          uVar1 = 0xb;
        }
      }
      else if (cStack_26 == '\x01') {
        if (bStack_25 == 0) {
          uVar1 = 0x211;
        }
        else {
          uVar1 = 0x210;
        }
      }
      else {
        uVar1 = 0;
      }
      *(undefined2 *)param_4 = uVar1;
      goto LAB_08233fb6;
    }
    break;
  default:
    goto LAB_08233fb6;
  case 6:
    iVar2 = func_0x08250640(param_3,param_4,param_5);
    goto code_r0x082341dc;
  case 7:
    iVar2 = func_0x08250650(param_3,param_4,param_5);
    goto code_r0x082341dc;
  case 0x11:
    if (param_3 != (code *)0x0) goto LAB_08233fb6;
    func_0x08242204();
    break;
  case 0x14:
    iVar2 = func_0x082342a0(param_1,param_3,param_4,param_5);
code_r0x082341dc:
    if (iVar2 == 0) {
LAB_08233fb6:
      iVar2 = func_0x08234b64(param_2,param_3,param_4,param_5);
      if (iVar2 == 0) {
        iVar2 = func_0x08241bcc(param_2,param_3,param_4,param_5);
      }
    }
    goto LAB_082340c2;
  }
LAB_08233fda:
  iVar2 = 1;
LAB_082340c2:
  func_0x08252844(param_2,param_3,param_4,param_5);
  func_0x0823ac20(param_2,param_3,param_4,param_5);
  func_0x08243664(param_2,param_3,param_4,param_5);
  return iVar2;
}


/* input 08234222 function entry 08233f64 (existing) */

int aux_08233f64(undefined4 param_1,uint param_2,code *param_3,code *param_4,undefined4 param_5)

{
  undefined2 uVar1;
  int iVar2;
  undefined4 uVar3;
  byte bVar4;
  code *pcVar5;
  byte bVar6;
  char cStack_26;
  byte bStack_25;
  undefined1 auStack_24 [8];
  
  if (0x14 < param_2) {
    if (param_2 == 0x23) {
      if (param_3 == (code *)0x9) {
        func_0x08241fa8(param_4,param_5,0);
      }
    }
    else if ((param_2 == 0x27) && (param_3 == (code *)0x7e)) {
      aux_08241970();
      goto LAB_08233fda;
    }
    goto LAB_08233fb6;
  }
  switch(param_2) {
  case 0:
    if (param_3 == (code *)0x0) {
      func_0x082ee038(uRam0823422c,uRam08234228);
      func_0x08241c0c();
      aux_082417c8();
      aux_0823181c(0,2,1,0x81,0,0,0,10000);
    }
    break;
  case 1:
    if (param_3 == (code *)&Reserved5) {
      bVar6 = (byte)*param_4 & 0xf;
      bVar4 = (byte)*param_4 >> 4;
      func_0x082ee038(uRam0823422c,uRam08234238,4,bVar6,param_4[1],*(undefined2 *)(param_4 + 2),
                      bVar4);
      if (bVar6 == 1) {
        if (3 < bVar4) {
          bVar4 = 4;
        }
        func_0x0824226c(param_4[1],*(undefined2 *)(param_4 + 2),bVar4);
        iVar2 = 1;
        goto LAB_082340c2;
      }
      if (bVar6 == 2) {
        func_0x08242208(param_4[1],0,5);
      }
      else if (bVar6 == 3) {
        func_0x08242304(param_4[1],3,(char)*(undefined2 *)(param_4 + 2));
      }
    }
    else if (&Reserved5 < param_3) {
      if (param_3 == (code *)0xb7) {
        func_0x082ee038(uRam0823422c,uRam0823423c,4,*param_4,param_4[1],param_4[2],param_4[3]);
        func_0x08242380(param_4);
      }
      else if (param_3 < (code *)0xb8) {
        if (param_3 != (code *)0x81) {
          if (((param_3 == (code *)0x94) &&
              (func_0x082ee038(uRam0823422c,uRam08234230,1,param_4 != (code *)0x0),
              param_4 != (code *)0x0)) && (iVar2 = func_0x08235668(), iVar2 != 0)) {
            func_0x082356e4();
          }
          goto LAB_08233fb6;
        }
        func_0x081c63b4(0xf010);
      }
      else {
        if (param_3 != (code *)0xbb) goto LAB_08233fb6;
        func_0x08242432(param_4,param_5);
      }
    }
    else if (param_3 == (code *)0x2e) {
      func_0x08243bac(param_4);
      uVar3 = uRam08234234;
      pcVar5 = param_4;
code_r0x08234082:
      func_0x082ee038(uRam0823422c,uVar3,1,pcVar5);
    }
    else if (param_3 < (code *)0x2f) {
      if (param_3 == (code *)&BusFault) {
        func_0x0824fac4();
      }
      else {
        if (param_3 != (code *)0x15) goto LAB_08233fb6;
        func_0x08241e6c();
        func_0x08241f80();
      }
    }
    else {
      if (param_3 != (code *)0x2f) goto LAB_08233fb6;
      if (param_4 != (code *)0x0) {
        (*param_4)();
      }
    }
    break;
  case 2:
    if (param_4 != (code *)0x0) {
      func_0x0823e980(&bStack_25,auStack_24);
      if (param_3 == (code *)0xffff) {
        func_0x082ee038(uRam0823422c,uRam08234240,1);
      }
      else {
        uVar3 = uRam08234244;
        pcVar5 = param_3;
        if (*(short *)param_4 != 0) goto code_r0x08234082;
        if (bStack_25 - 0x21 < 4) {
          bStack_25 = 0x18;
        }
        uVar1 = func_0x08241e24(bStack_25,auStack_24[0]);
        *(undefined2 *)param_4 = uVar1;
      }
    }
    goto LAB_08233fb6;
  case 3:
    if (param_4 != (code *)0x0) {
      func_0x0823e9a8(&cStack_26,&bStack_25,auStack_24,param_3);
      if (cStack_26 == '\0') {
        if (bStack_25 == 0) {
          uVar1 = 10;
        }
        else {
          uVar1 = 0xb;
        }
      }
      else if (cStack_26 == '\x01') {
        if (bStack_25 == 0) {
          uVar1 = 0x211;
        }
        else {
          uVar1 = 0x210;
        }
      }
      else {
        uVar1 = 0;
      }
      *(undefined2 *)param_4 = uVar1;
      goto LAB_08233fb6;
    }
    break;
  default:
    goto LAB_08233fb6;
  case 6:
    iVar2 = func_0x08250640(param_3,param_4,param_5);
    goto code_r0x082341dc;
  case 7:
    iVar2 = func_0x08250650(param_3,param_4,param_5);
    goto code_r0x082341dc;
  case 0x11:
    if (param_3 != (code *)0x0) goto LAB_08233fb6;
    func_0x08242204();
    break;
  case 0x14:
    iVar2 = func_0x082342a0(param_1,param_3,param_4,param_5);
code_r0x082341dc:
    if (iVar2 == 0) {
LAB_08233fb6:
      iVar2 = func_0x08234b64(param_2,param_3,param_4,param_5);
      if (iVar2 == 0) {
        iVar2 = func_0x08241bcc(param_2,param_3,param_4,param_5);
      }
    }
    goto LAB_082340c2;
  }
LAB_08233fda:
  iVar2 = 1;
LAB_082340c2:
  func_0x08252844(param_2,param_3,param_4,param_5);
  func_0x0823ac20(param_2,param_3,param_4,param_5);
  func_0x08243664(param_2,param_3,param_4,param_5);
  return iVar2;
}

