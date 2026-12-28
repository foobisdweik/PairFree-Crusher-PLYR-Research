/* Functions containing given addresses. */

/* input 081df3bc function entry 081df060 (created) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 aux_081df060(int *param_1)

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
  
  iVar6 = func_0x081e4c04(0x408);
  if (iVar6 == 0) {
    func_0x082eeb08(_DAT_081df370,_DAT_081df36c,0);
    return 0xffffffff;
  }
  func_0x082528d0(iVar6,0,0x408);
  if (((char)param_1[4] != '\x02') ||
     (iVar7 = func_0x082ea724(*param_1 + 5,_DAT_081df374,3), iVar7 != 0)) {
LAB_081df73a:
    uVar8 = 0x80;
    goto LAB_081df0fe;
  }
  iVar12 = *param_1;
  iVar11 = iVar12 + 9;
  func_0x082ee038(_DAT_081df370,_DAT_081df378,1,iVar11);
  uVar8 = func_0x081a61a8(_DAT_081df37c);
  iVar7 = func_0x082ea724(iVar11,_DAT_081df37c,uVar8);
  if (iVar7 == 0) {
    func_0x082eb470(iVar12 + 0x26,_DAT_081df380,&uStack_24);
    func_0x082ee038(_DAT_081df370,_DAT_081df384,1,uStack_24 & 0xffff);
    func_0x081fc960(_DAT_081df38c,uStack_24 & 0xffff,uStack_24 & 0xffff,_DAT_081df388);
  }
  else {
    uVar8 = func_0x081a61a8(_DAT_081df390);
    uVar14 = func_0x082ea724(iVar11,_DAT_081df390,uVar8);
    if ((int)uVar14 == 0) {
      func_0x082ee038(_DAT_081df370,_DAT_081df394);
      func_0x081fca4c(_DAT_081df38c);
    }
    else {
      uVar8 = func_0x081a61a8(_DAT_081df398,(int)((ulonglong)uVar14 >> 0x20),(int)uVar14);
      iVar7 = func_0x082ea724(iVar11,_DAT_081df398,uVar8);
      if (iVar7 == 0) {
        func_0x082eb470(iVar12 + 0x20,_DAT_081df380,&uStack_2c);
        puVar4 = _DAT_081df3b0;
        pcVar2 = _DAT_081df3a0;
        uVar13 = _DAT_081df39c;
        uVar1 = *_DAT_081df3b0;
        *_DAT_081df3a0 = -1;
        func_0x082528d0(uVar13,1,uVar1);
        uStack_20 = uVar13;
        uStack_24 = (uint)CONCAT12(*puVar4,uStack_2c);
        func_0x082ee038(_DAT_081df370,_DAT_081df3a4,1);
        puVar3 = _DAT_081df3a8;
        uVar13 = 0;
        while ((uVar13 & 0xffff) < *puVar3) {
          func_0x081def40(0xc,&uStack_24,8);
          cVar10 = *pcVar2;
          uVar13 = uVar13 + 1;
          if (cVar10 == -1) {
            cVar10 = '\x01';
          }
          else {
            cVar10 = cVar10 + '\x01';
          }
          *pcVar2 = cVar10;
        }
      }
      else {
        uVar8 = func_0x081a61a8(_DAT_081df3ac);
        iVar7 = func_0x082ea724(iVar11,_DAT_081df3ac,uVar8);
        if (iVar7 == 0) {
          func_0x082eb470(iVar12 + 0x1c,_DAT_081df380,&uStack_2c);
          iVar7 = func_0x082eb4cc(iVar12 + 0x1c,0x2c);
          func_0x082eb470(iVar7 + 1,_DAT_081df380,&uStack_24);
          *_DAT_081df3a8 = uStack_24 & 0xffff;
          auStack_30[0] = CONCAT11(auStack_30[0]._1_1_,(undefined1)uStack_2c);
          iVar7 = func_0x081def40(0xb,auStack_30,1);
          uVar9 = _DAT_081df3b4;
          uVar8 = _DAT_081df3b8;
          if (iVar7 != 0) goto LAB_081df22c;
          *_DAT_081df3b0 = (undefined1)uStack_2c;
          func_0x082ee038(_DAT_081df370,uVar9,2,(undefined1)uStack_2c,uStack_24 & 0xffff);
        }
        else {
          uVar8 = func_0x081a61a8(_DAT_081df3bc);
          iVar7 = func_0x082ea724(iVar11,_DAT_081df3bc,uVar8);
          if (iVar7 == 0) {
            func_0x082eb470(iVar12 + 0x17,_DAT_081df3c0,(int)&uStack_24 + 3,(int)&uStack_20 + 2);
            func_0x082ee038(_DAT_081df370,_DAT_081df3c4,2,uStack_24._3_1_,uStack_20 >> 0x10 & 0xff);
            uVar9 = 7;
            uVar8 = 9;
            uStack_24 = CONCAT13(uStack_24._3_1_,0x102);
            uStack_20 = CONCAT22(uStack_20._2_2_,0x101);
LAB_081df288:
            func_0x081e3dd0(uVar8,&uStack_24,uVar9);
          }
          else {
            uVar8 = func_0x081a61a8(_DAT_081df3c8);
            iVar7 = func_0x082ea724(iVar11,_DAT_081df3c8,uVar8);
            if (iVar7 == 0) {
              func_0x082eb470(iVar12 + 0x18,_DAT_081df380,&uStack_24);
              func_0x081e6da0(1,uStack_24 & 0xff);
            }
            else {
              uVar8 = func_0x081a61a8(_DAT_081df3cc);
              iVar7 = func_0x082ea724(iVar11,_DAT_081df3cc,uVar8);
              if (iVar7 == 0) {
                iVar7 = func_0x082eb4cc(iVar11,0x2c);
                iVar7 = iVar7 + 1;
                uVar8 = func_0x081a61a8(_DAT_081df3d0);
                iVar11 = func_0x082ea724(iVar7,_DAT_081df3d0,uVar8);
                if (iVar11 == 0) {
                  iVar7 = func_0x082eb4cc(iVar7,0x2c);
                  uVar8 = func_0x081a61a8(_DAT_081df3d4);
                  iVar11 = func_0x082ea724(iVar7 + 1,_DAT_081df3d4,uVar8);
                  if (iVar11 == 0) {
                    func_0x081e702c(1,5);
                    uVar8 = _DAT_081df3d8;
                  }
                  else {
                    uVar8 = func_0x081a61a8(_DAT_081df3dc);
                    iVar7 = func_0x082ea724(iVar7 + 1,_DAT_081df3dc,uVar8);
                    if (iVar7 != 0) goto LAB_081df0fc;
                    func_0x081e702c(1,4);
                    uVar8 = _DAT_081df3e0;
                  }
                }
                else {
                  uVar8 = func_0x081a61a8(_DAT_081df3e4);
                  iVar7 = func_0x082ea724(iVar7,_DAT_081df3e4,uVar8);
                  if (iVar7 != 0) {
                    func_0x082eeb08(_DAT_081df370,_DAT_081df3ec,0);
                    goto LAB_081df0fc;
                  }
                  func_0x081e702c(1);
                  uVar8 = _DAT_081df3e8;
                }
LAB_081df22c:
                func_0x082ee038(_DAT_081df370,uVar8,0);
              }
              else {
                uVar8 = func_0x081a61a8(_DAT_081df6b0);
                uVar13 = func_0x082ea724(iVar11,_DAT_081df6b0,uVar8);
                if (uVar13 == 0) {
                  auStack_30[0] = 0;
                  func_0x082eb470(iVar12 + 0x1d,_DAT_081df6b4,auStack_30);
                  uStack_2c = auStack_30[0];
                  uStack_2a = 10;
                  uStack_28 = 0x4000a;
                  uStack_24 = uVar13;
                  func_0x082ee988(&uStack_20,&uStack_2c,8);
                  func_0x081e2f7c(&uStack_24);
                }
                else {
                  uVar8 = func_0x081a61a8(_DAT_081df6b8);
                  iVar7 = func_0x082ea724(iVar11,_DAT_081df6b8,uVar8);
                  if (iVar7 == 0) {
                    func_0x081e0348(2);
                  }
                  else {
                    uVar8 = func_0x081a61a8(_DAT_081df6bc);
                    iVar7 = func_0x082ea724(iVar11,_DAT_081df6bc,uVar8);
                    if (iVar7 == 0) {
                      func_0x081e1118();
                    }
                    else {
                      uVar8 = func_0x081a61a8(_DAT_081df6c0);
                      iVar7 = func_0x082ea724(iVar11,_DAT_081df6c0,uVar8);
                      if (iVar7 == 0) {
                        func_0x082eb470(iVar12 + 0x1b,_DAT_081df6b4,&uStack_24);
                        func_0x081e0878(uStack_24 & 0xffff);
                      }
                      else {
                        uVar8 = func_0x081a61a8(_DAT_081df6c4);
                        iVar7 = func_0x082ea724(iVar11,_DAT_081df6c4,uVar8);
                        if (iVar7 == 0) {
                          func_0x082eb470(iVar12 + 0x1c,_DAT_081df6b4,&uStack_24);
                          func_0x081e0c88(uStack_24 & 0xffff);
                        }
                        else {
                          uVar8 = func_0x081a61a8(_DAT_081df6c8);
                          iVar7 = func_0x082ea724(iVar11,_DAT_081df6c8,uVar8);
                          if (iVar7 == 0) {
                            func_0x082eb470(iVar12 + 0x18,_DAT_081df6cc,&uStack_24);
                            func_0x081e0d20(uStack_24 & 0xff);
                          }
                          else {
                            uVar8 = func_0x081a61a8(_DAT_081df6d0);
                            iVar7 = func_0x082ea724(iVar11,_DAT_081df6d0,uVar8);
                            if (iVar7 == 0) {
                              uStack_24 = uStack_24 & 0xffffff00;
                              func_0x082eb470(iVar12 + 0x19,_DAT_081df6b4,&uStack_24);
                              func_0x081e3d54(0xffff,uStack_24 & 0xff);
                            }
                            else {
                              uVar8 = func_0x081a61a8(_DAT_081df6d4);
                              iVar7 = func_0x082ea724(iVar11,_DAT_081df6d4,uVar8);
                              if (iVar7 == 0) {
                                func_0x082eb470(iVar12 + 0x18,_DAT_081df6b4,&uStack_24);
                                func_0x081e0ee8(uStack_24 & 0xffff);
                              }
                              else {
                                uVar8 = func_0x081a61a8(_DAT_081df6d8);
                                iVar7 = func_0x082ea724(iVar11,_DAT_081df6d8,uVar8);
                                if (iVar7 == 0) {
                                  func_0x082eb470(iVar12 + 0x19,_DAT_081df6b4,&uStack_24);
                                  func_0x081e44d8(uStack_24 & 0xffff);
                                }
                                else {
                                  uVar8 = func_0x081a61a8(_DAT_081df6dc);
                                  iVar7 = func_0x082ea724(iVar11,_DAT_081df6dc,uVar8);
                                  if (iVar7 == 0) {
                                    uVar8 = 1;
                                  }
                                  else {
                                    uVar8 = func_0x081a61a8(_DAT_081df6e0);
                                    iVar7 = func_0x082ea724(iVar11,_DAT_081df6e0,uVar8);
                                    if (iVar7 != 0) {
                                      uVar8 = func_0x081a61a8(_DAT_081df6e4,iVar7);
                                      iVar7 = func_0x082ea724(iVar11,_DAT_081df6e4,uVar8);
                                      if (iVar7 == 0) {
                                        uVar8 = 1;
                                      }
                                      else {
                                        uVar8 = func_0x081a61a8(_DAT_081df6e8);
                                        iVar7 = func_0x082ea724(iVar11,_DAT_081df6e8,uVar8);
                                        if (iVar7 != 0) {
                                          uVar8 = func_0x081a61a8(_DAT_081df6ec);
                                          iVar7 = func_0x082ea724(iVar11,_DAT_081df6ec,uVar8);
                                          if (iVar7 == 0) {
                                            uVar8 = 1;
                                          }
                                          else {
                                            uVar8 = func_0x081a61a8(_DAT_081df6f0);
                                            iVar7 = func_0x082ea724(iVar11,_DAT_081df6f0,uVar8);
                                            uVar8 = 0;
                                            if (iVar7 != 0) {
                                              uVar8 = func_0x081a61a8(_DAT_081df6f4);
                                              iVar7 = func_0x082ea724(iVar11,_DAT_081df6f4,uVar8);
                                              if (iVar7 == 0) {
                                                uVar8 = 1;
LAB_081df610:
                                                uVar9 = 1;
                                              }
                                              else {
                                                uVar8 = func_0x081a61a8(_DAT_081df6f8);
                                                iVar7 = func_0x082ea724(iVar11,_DAT_081df6f8,uVar8);
                                                uVar8 = 0;
                                                if (iVar7 == 0) goto LAB_081df610;
                                                uVar8 = func_0x081a61a8(_DAT_081df6fc,iVar7);
                                                iVar7 = func_0x082ea724(iVar11,_DAT_081df6fc,uVar8);
                                                if (iVar7 == 0) {
                                                  uVar8 = 1;
                                                  uVar9 = 0;
                                                }
                                                else {
                                                  uVar8 = func_0x081a61a8(_DAT_081df700);
                                                  iVar7 = func_0x082ea724(iVar11,_DAT_081df700,uVar8
                                                                         );
                                                  uVar9 = 0;
                                                  uVar8 = 0;
                                                  if (iVar7 != 0) {
                                                    uVar8 = func_0x081a61a8(_DAT_081df704,iVar7);
                                                    iVar7 = func_0x082ea724(iVar11,_DAT_081df704,
                                                                            uVar8);
                                                    if (iVar7 == 0) {
                                                      uVar8 = 1;
                                                    }
                                                    else {
                                                      uVar8 = func_0x081a61a8(_DAT_081df708);
                                                      uVar14 = func_0x082ea724(iVar11,_DAT_081df708,
                                                                               uVar8);
                                                      if ((int)uVar14 != 0) {
                                                        uVar8 = func_0x081a61a8(_DAT_081df70c,
                                                                                (int)((ulonglong)
                                                                                      uVar14 >> 0x20
                                                                                     ),(int)uVar14);
                                                        iVar7 = func_0x082ea724(iVar11,_DAT_081df70c
                                                                                ,uVar8);
                                                        if (iVar7 == 0) {
                                                          uStack_24 = CONCAT31(uStack_24._1_3_,2);
                                                        }
                                                        else {
                                                          uVar8 = func_0x081a61a8(_DAT_081df740);
                                                          iVar7 = func_0x082ea724(iVar11,
                                                  _DAT_081df740,uVar8);
                                                  if (iVar7 != 0) {
                                                    func_0x082eb3c8(iVar6,0x400,_DAT_081df744,
                                                                    0xffffffff);
                                                    goto LAB_081df73a;
                                                  }
                                                  uStack_24 = CONCAT31(uStack_24._1_3_,1);
                                                  }
                                                  uVar9 = 1;
                                                  uVar8 = 0x16;
                                                  goto LAB_081df288;
                                                  }
                                                  uVar8 = 0;
                                                  }
                                                  func_0x081e6478(uVar8,0x78,0);
                                                  goto LAB_081df0fc;
                                                  }
                                                }
                                              }
                                              func_0x081e634c(uVar9,uVar8);
                                              goto LAB_081df0fc;
                                            }
                                          }
                                          func_0x081e62f0(uVar8);
                                          goto LAB_081df0fc;
                                        }
                                        uVar8 = 0;
                                      }
                                      func_0x081e5f20(uVar8,1);
                                      goto LAB_081df0fc;
                                    }
                                    uVar8 = 0;
                                  }
                                  func_0x081e5830(uVar8,0,1);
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
LAB_081df0fc:
  uVar8 = 0x40;
LAB_081df0fe:
  *(undefined4 *)(iVar6 + 0x404) = uVar8;
  uVar5 = func_0x081a61a8(iVar6);
  *(undefined2 *)(iVar6 + 0x400) = uVar5;
  func_0x081d27e8(iVar6);
  func_0x081e4c1e(iVar6);
  return 0;
}

