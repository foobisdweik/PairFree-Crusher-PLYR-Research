/* Functions containing given addresses. */

/* input 0812f1ec function entry 0812ee90 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_0812ee90(int *param_1)

{
  undefined1 uVar1;
  char *pcVar2;
  uint *puVar3;
  undefined1 *puVar4;
  undefined2 uVar5;
  int iVar6;
  int iVar7;
  undefined4 uVar8;
  undefined4 uVar9;
  char cVar10;
  int iVar11;
  int iVar12;
  uint uVar13;
  undefined8 uVar14;
  undefined2 auStack_30 [2];
  undefined2 uStack_2c;
  undefined2 uStack_2a;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 uStack_20;
  
  iVar6 = func_0x0813492c(0x408);
  if (iVar6 == 0) {
    func_0x081e7808(_DAT_0812f1a0,_DAT_0812f19c,0);
    return 0xffffffff;
  }
  func_0x0815c7e8(iVar6,0,0x408);
  if (((char)param_1[4] != '\x02') ||
     (iVar7 = func_0x081e4120(*param_1 + 5,_DAT_0812f1a4,3), iVar7 != 0)) {
LAB_0812f56a:
    uVar8 = 0x80;
    goto LAB_0812ef2e;
  }
  iVar12 = *param_1;
  iVar11 = iVar12 + 9;
  func_0x081e7988(_DAT_0812f1a0,_DAT_0812f1a8,1,iVar11);
  uVar8 = func_0x080d4f28(_DAT_0812f1ac);
  iVar7 = func_0x081e4120(iVar11,_DAT_0812f1ac,uVar8);
  if (iVar7 == 0) {
    func_0x081e4e00(iVar12 + 0x26,_DAT_0812f1b0,&uStack_24);
    func_0x081e7988(_DAT_0812f1a0,_DAT_0812f1b4,1,uStack_24 & 0xffff);
    func_0x08106cb4(_DAT_0812f1bc,uStack_24 & 0xffff,uStack_24 & 0xffff,_DAT_0812f1b8);
  }
  else {
    uVar8 = func_0x080d4f28(_DAT_0812f1c0);
    uVar14 = func_0x081e4120(iVar11,_DAT_0812f1c0,uVar8);
    if ((int)uVar14 == 0) {
      func_0x081e7988(_DAT_0812f1a0,_DAT_0812f1c4);
      func_0x08106da0(_DAT_0812f1bc);
    }
    else {
      uVar8 = func_0x080d4f28(_DAT_0812f1c8,(int)((ulonglong)uVar14 >> 0x20),(int)uVar14);
      iVar7 = func_0x081e4120(iVar11,_DAT_0812f1c8,uVar8);
      puVar4 = _DAT_0812f1e0;
      uVar13 = _DAT_0812f1d0;
      pcVar2 = _DAT_0812f1cc;
      if (iVar7 == 0) {
        func_0x081e4e00(iVar12 + 0x20,_DAT_0812f1b0,&uStack_2c);
        uVar1 = *puVar4;
        *pcVar2 = -1;
        func_0x0815c7e8(uVar13,1,uVar1);
        uStack_20 = uVar13;
        uStack_24 = (uint)CONCAT12(*puVar4,uStack_2c);
        func_0x081e7988(_DAT_0812f1a0,_DAT_0812f1d4,1);
        puVar3 = _DAT_0812f1d8;
        for (uVar13 = 0; (uVar13 & 0xffff) < *puVar3; uVar13 = uVar13 + 1) {
          func_0x0812ed10(0xc,&uStack_24,8);
          if (*pcVar2 == -1) {
            cVar10 = '\x01';
          }
          else {
            cVar10 = *pcVar2 + '\x01';
          }
          *pcVar2 = cVar10;
        }
      }
      else {
        uVar8 = func_0x080d4f28(_DAT_0812f1dc);
        iVar7 = func_0x081e4120(iVar11,_DAT_0812f1dc,uVar8);
        if (iVar7 == 0) {
          func_0x081e4e00(iVar12 + 0x1c,_DAT_0812f1b0,&uStack_2c);
          iVar7 = func_0x081e4e5c(iVar12 + 0x1c,0x2c);
          func_0x081e4e00(iVar7 + 1,_DAT_0812f1b0,&uStack_24);
          *_DAT_0812f1d8 = uStack_24 & 0xffff;
          auStack_30[0] = CONCAT11(auStack_30[0]._1_1_,(undefined1)uStack_2c);
          iVar7 = func_0x0812ed10(0xb,auStack_30,1);
          uVar8 = _DAT_0812f1e8;
          if (iVar7 != 0) goto LAB_0812f05c;
          *_DAT_0812f1e0 = (undefined1)uStack_2c;
          func_0x081e7988(_DAT_0812f1a0,_DAT_0812f1e4,2,(undefined1)uStack_2c,uStack_24 & 0xffff);
        }
        else {
          uVar8 = func_0x080d4f28(_DAT_0812f1ec);
          iVar7 = func_0x081e4120(iVar11,_DAT_0812f1ec,uVar8);
          if (iVar7 == 0) {
            func_0x081e4e00(iVar12 + 0x17,_DAT_0812f1f0,(int)&uStack_24 + 3,(int)&uStack_20 + 2);
            func_0x081e7988(_DAT_0812f1a0,_DAT_0812f1f4,2,uStack_24._3_1_,uStack_20 >> 0x10 & 0xff);
            uStack_24 = CONCAT13(uStack_24._3_1_,0x102);
            uStack_20 = CONCAT22(uStack_20._2_2_,0x101);
            uVar9 = 7;
            uVar8 = 9;
LAB_0812f0b8:
            func_0x08133a9c(uVar8,&uStack_24,uVar9);
          }
          else {
            uVar8 = func_0x080d4f28(_DAT_0812f1f8);
            iVar7 = func_0x081e4120(iVar11,_DAT_0812f1f8,uVar8);
            if (iVar7 == 0) {
              func_0x081e4e00(iVar12 + 0x18,_DAT_0812f1b0,&uStack_24);
              func_0x08138938(1,uStack_24 & 0xff);
            }
            else {
              uVar8 = func_0x080d4f28(_DAT_0812f1fc);
              iVar7 = func_0x081e4120(iVar11,_DAT_0812f1fc,uVar8);
              if (iVar7 == 0) {
                iVar7 = func_0x081e4e5c(iVar11,0x2c);
                iVar7 = iVar7 + 1;
                uVar8 = func_0x080d4f28(_DAT_0812f200);
                iVar11 = func_0x081e4120(iVar7,_DAT_0812f200,uVar8);
                if (iVar11 == 0) {
                  iVar7 = func_0x081e4e5c(iVar7,0x2c);
                  uVar8 = func_0x080d4f28(_DAT_0812f204);
                  iVar11 = func_0x081e4120(iVar7 + 1,_DAT_0812f204,uVar8);
                  if (iVar11 == 0) {
                    func_0x08138cb0(1,5);
                    uVar8 = _DAT_0812f208;
                  }
                  else {
                    uVar8 = func_0x080d4f28(_DAT_0812f20c);
                    iVar7 = func_0x081e4120(iVar7 + 1,_DAT_0812f20c,uVar8);
                    if (iVar7 != 0) goto LAB_0812ef2c;
                    func_0x08138cb0(1,4);
                    uVar8 = _DAT_0812f210;
                  }
                }
                else {
                  uVar8 = func_0x080d4f28(_DAT_0812f214);
                  iVar7 = func_0x081e4120(iVar7,_DAT_0812f214,uVar8);
                  if (iVar7 != 0) {
                    func_0x081e7808(_DAT_0812f1a0,_DAT_0812f21c,0);
                    goto LAB_0812ef2c;
                  }
                  func_0x08138cb0(1);
                  uVar8 = _DAT_0812f218;
                }
LAB_0812f05c:
                func_0x081e7988(_DAT_0812f1a0,uVar8,0);
              }
              else {
                uVar8 = func_0x080d4f28(_DAT_0812f4e0);
                uVar13 = func_0x081e4120(iVar11,_DAT_0812f4e0,uVar8);
                if (uVar13 == 0) {
                  auStack_30[0] = 0;
                  func_0x081e4e00(iVar12 + 0x1d,_DAT_0812f4e4,auStack_30);
                  uStack_2c = auStack_30[0];
                  uStack_2a = 10;
                  uStack_28 = 0x4000a;
                  uStack_24 = uVar13;
                  func_0x081e79b8(&uStack_20,&uStack_2c,8);
                  func_0x08132c48(&uStack_24);
                }
                else {
                  uVar8 = func_0x080d4f28(_DAT_0812f4e8);
                  iVar7 = func_0x081e4120(iVar11,_DAT_0812f4e8,uVar8);
                  if (iVar7 == 0) {
                    func_0x0813016c(2);
                  }
                  else {
                    uVar8 = func_0x080d4f28(_DAT_0812f4ec);
                    iVar7 = func_0x081e4120(iVar11,_DAT_0812f4ec,uVar8);
                    if (iVar7 == 0) {
                      func_0x08130f30();
                    }
                    else {
                      uVar8 = func_0x080d4f28(_DAT_0812f4f0);
                      iVar7 = func_0x081e4120(iVar11,_DAT_0812f4f0,uVar8);
                      if (iVar7 == 0) {
                        func_0x081e4e00(iVar12 + 0x1b,_DAT_0812f4e4,&uStack_24);
                        func_0x08130690(uStack_24 & 0xffff);
                      }
                      else {
                        uVar8 = func_0x080d4f28(_DAT_0812f4f4);
                        iVar7 = func_0x081e4120(iVar11,_DAT_0812f4f4,uVar8);
                        if (iVar7 == 0) {
                          func_0x081e4e00(iVar12 + 0x1c,_DAT_0812f4e4,&uStack_24);
                          func_0x08130aa0(uStack_24 & 0xffff);
                        }
                        else {
                          uVar8 = func_0x080d4f28(_DAT_0812f4f8);
                          iVar7 = func_0x081e4120(iVar11,_DAT_0812f4f8,uVar8);
                          if (iVar7 == 0) {
                            func_0x081e4e00(iVar12 + 0x18,_DAT_0812f4fc,&uStack_24);
                            func_0x08130b38(uStack_24 & 0xff);
                          }
                          else {
                            uVar8 = func_0x080d4f28(_DAT_0812f500);
                            iVar7 = func_0x081e4120(iVar11,_DAT_0812f500,uVar8);
                            if (iVar7 == 0) {
                              uStack_24 = uStack_24 & 0xffffff00;
                              func_0x081e4e00(iVar12 + 0x19,_DAT_0812f4e4,&uStack_24);
                              func_0x08133a20(0xffff,uStack_24 & 0xff);
                            }
                            else {
                              uVar8 = func_0x080d4f28(_DAT_0812f504);
                              iVar7 = func_0x081e4120(iVar11,_DAT_0812f504,uVar8);
                              if (iVar7 == 0) {
                                func_0x081e4e00(iVar12 + 0x18,_DAT_0812f4e4,&uStack_24);
                                func_0x08130d00(uStack_24 & 0xffff);
                              }
                              else {
                                uVar8 = func_0x080d4f28(_DAT_0812f508);
                                iVar7 = func_0x081e4120(iVar11,_DAT_0812f508,uVar8);
                                if (iVar7 == 0) {
                                  func_0x081e4e00(iVar12 + 0x19,_DAT_0812f4e4,&uStack_24);
                                  func_0x081341b0(uStack_24 & 0xffff);
                                }
                                else {
                                  uVar8 = func_0x080d4f28(_DAT_0812f50c);
                                  iVar7 = func_0x081e4120(iVar11,_DAT_0812f50c,uVar8);
                                  if (iVar7 == 0) {
                                    uVar8 = 1;
                                  }
                                  else {
                                    uVar8 = func_0x080d4f28(_DAT_0812f510);
                                    iVar7 = func_0x081e4120(iVar11,_DAT_0812f510,uVar8);
                                    if (iVar7 != 0) {
                                      uVar8 = func_0x080d4f28(_DAT_0812f514,iVar7);
                                      iVar7 = func_0x081e4120(iVar11,_DAT_0812f514,uVar8);
                                      if (iVar7 == 0) {
                                        uVar8 = 1;
                                      }
                                      else {
                                        uVar8 = func_0x080d4f28(_DAT_0812f518);
                                        iVar7 = func_0x081e4120(iVar11,_DAT_0812f518,uVar8);
                                        if (iVar7 != 0) {
                                          uVar8 = func_0x080d4f28(_DAT_0812f51c);
                                          iVar7 = func_0x081e4120(iVar11,_DAT_0812f51c,uVar8);
                                          if (iVar7 == 0) {
                                            uVar8 = 1;
                                          }
                                          else {
                                            uVar8 = func_0x080d4f28(_DAT_0812f520);
                                            iVar7 = func_0x081e4120(iVar11,_DAT_0812f520,uVar8);
                                            uVar8 = 0;
                                            if (iVar7 != 0) {
                                              uVar8 = func_0x080d4f28(_DAT_0812f524);
                                              iVar7 = func_0x081e4120(iVar11,_DAT_0812f524,uVar8);
                                              if (iVar7 == 0) {
                                                uVar8 = 1;
LAB_0812f440:
                                                uVar9 = 1;
                                              }
                                              else {
                                                uVar8 = func_0x080d4f28(_DAT_0812f528);
                                                iVar7 = func_0x081e4120(iVar11,_DAT_0812f528,uVar8);
                                                uVar8 = 0;
                                                if (iVar7 == 0) goto LAB_0812f440;
                                                uVar8 = func_0x080d4f28(_DAT_0812f52c,iVar7);
                                                iVar7 = func_0x081e4120(iVar11,_DAT_0812f52c,uVar8);
                                                if (iVar7 == 0) {
                                                  uVar8 = 1;
                                                  uVar9 = 0;
                                                }
                                                else {
                                                  uVar8 = func_0x080d4f28(_DAT_0812f530);
                                                  iVar7 = func_0x081e4120(iVar11,_DAT_0812f530,uVar8
                                                                         );
                                                  uVar9 = 0;
                                                  uVar8 = 0;
                                                  if (iVar7 != 0) {
                                                    uVar8 = func_0x080d4f28(_DAT_0812f534,iVar7);
                                                    iVar7 = func_0x081e4120(iVar11,_DAT_0812f534,
                                                                            uVar8);
                                                    if (iVar7 == 0) {
                                                      uVar8 = 1;
                                                    }
                                                    else {
                                                      uVar8 = func_0x080d4f28(_DAT_0812f538);
                                                      uVar14 = func_0x081e4120(iVar11,_DAT_0812f538,
                                                                               uVar8);
                                                      if ((int)uVar14 != 0) {
                                                        uVar8 = func_0x080d4f28(_DAT_0812f53c,
                                                                                (int)((ulonglong)
                                                                                      uVar14 >> 0x20
                                                                                     ),(int)uVar14);
                                                        iVar7 = func_0x081e4120(iVar11,_DAT_0812f53c
                                                                                ,uVar8);
                                                        if (iVar7 == 0) {
                                                          uStack_24 = CONCAT31(uStack_24._1_3_,2);
                                                        }
                                                        else {
                                                          uVar8 = func_0x080d4f28(_DAT_0812f570);
                                                          iVar7 = func_0x081e4120(iVar11,
                                                  _DAT_0812f570,uVar8);
                                                  if (iVar7 != 0) {
                                                    func_0x081e4d58(iVar6,0x400,_DAT_0812f574,
                                                                    0xffffffff);
                                                    goto LAB_0812f56a;
                                                  }
                                                  uStack_24 = CONCAT31(uStack_24._1_3_,1);
                                                  }
                                                  uVar9 = 1;
                                                  uVar8 = 0x16;
                                                  goto LAB_0812f0b8;
                                                  }
                                                  uVar8 = 0;
                                                  }
                                                  func_0x08136298(uVar8,0x78,0);
                                                  goto LAB_0812ef2c;
                                                  }
                                                }
                                              }
                                              func_0x0813616c(uVar9,uVar8);
                                              goto LAB_0812ef2c;
                                            }
                                          }
                                          func_0x08136110(uVar8);
                                          goto LAB_0812ef2c;
                                        }
                                        uVar8 = 0;
                                      }
                                      func_0x08135d40(uVar8,1);
                                      goto LAB_0812ef2c;
                                    }
                                    uVar8 = 0;
                                  }
                                  func_0x08135650(uVar8,0,1);
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
LAB_0812ef2c:
  uVar8 = 0x40;
LAB_0812ef2e:
  *(undefined4 *)(iVar6 + 0x404) = uVar8;
  uVar5 = func_0x080d4f28(iVar6);
  *(undefined2 *)(iVar6 + 0x400) = uVar5;
  func_0x0811c260(iVar6);
  func_0x08134946(iVar6);
  return 0;
}


/* input 0815b438 : no PUSH {..,LR} found within 0x400 bytes */

/* input 0820cc18 : no PUSH {..,LR} found within 0x400 bytes */

/* input 0820c508 function entry 0820c3a4 (created) */

/* WARNING: Control flow encountered bad instruction data */

void aux_0820c3a4(void)

{
  enableFIQinterrupts();
  enableDataAbortInterrupts();
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* input 082056b8 : no PUSH {..,LR} found within 0x400 bytes */
