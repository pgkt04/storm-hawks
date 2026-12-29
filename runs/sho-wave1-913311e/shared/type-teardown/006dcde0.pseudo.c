
int * FUN_006dcde0(int param_1,int param_2,uint param_3)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int iVar7;
  int *piVar8;
  char *pcVar9;
  char *pcVar10;
  int *piVar11;
  bool bVar12;
  char *pcVar13;
  int *piStack_34;
  int *piStack_30;
  int iStack_2c;
  int *piStack_28;
  int iStack_24;
  uint uStack_20;
  int iStack_1c;
  int *piStack_18;
  int *piStack_14;
  int *piStack_10;
  int *piStack_c;
  int iStack_8;
  int *piStack_4;
  
  iVar3 = *(int *)(param_2 + 8);
  if (param_3 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = FUN_006fcf20(param_3);
  }
  if (((*(int *)(param_1 + 4) == 0xa15380) && (iVar3 == 1)) && (iVar2 == 0)) {
    iVar3 = *(int *)(param_2 + 0xc);
    piVar5 = *(int **)(iVar3 + 4);
    *piVar5 = *piVar5 + 1;
    return *(int **)(iVar3 + 4);
  }
  if (iVar2 + iVar3 != 3) {
    pcVar13 = "type() takes 1 or 3 arguments";
LAB_006dce38:
    FUN_006e0f80(PTR_DAT_00a16b7c,pcVar13);
    return (int *)0x0;
  }
  iVar3 = FUN_006e7b00(param_2,param_3,&UNK_008d18d4,0xa152f4,&piStack_18,0xa16588,&piStack_34,
                       0xa1d1b8,&iStack_2c);
  if (iVar3 == 0) {
    return (int *)0x0;
  }
  iStack_24 = piStack_34[2];
  iVar3 = 0;
  if (0 < iStack_24) {
    piVar5 = piStack_34 + 3;
    iVar2 = param_1;
    do {
      iVar7 = *(int *)(*piVar5 + 4);
      if (iVar7 != 0xa1e968) {
        iVar4 = FUN_006d5670(iVar2,iVar7);
        if (iVar4 == 0) {
          iVar2 = FUN_006d5670(iVar7,iVar2);
          if (iVar2 == 0) {
            pcVar13 = 
            "metaclass conflict: the metaclass of a derived class must be a (non-strict) subclass of the metaclasses of all its bases"
            ;
            goto LAB_006dce38;
          }
          iVar2 = iVar7;
        }
      }
      iVar3 = iVar3 + 1;
      piVar5 = piVar5 + 1;
    } while (iVar3 < iStack_24);
    if (iVar2 != param_1) {
      if (*(code **)(iVar2 + 0x9c) != FUN_006dcde0) {
        piVar5 = (int *)(**(code **)(iVar2 + 0x9c))(iVar2,param_2,param_3);
        return piVar5;
      }
      param_1 = iVar2;
    }
  }
  if (iStack_24 == 0) {
    piStack_34 = (int *)FUN_006dff80(1,&DAT_00a15498);
    if (piStack_34 == (int *)0x0) {
      return (int *)0x0;
    }
    iStack_24 = 1;
  }
  else {
    *piStack_34 = *piStack_34 + 1;
  }
  piVar5 = (int *)FUN_006dcca0();
  piStack_14 = piVar5;
  if (piVar5 == (int *)0x0) {
    *piStack_34 = *piStack_34 + -1;
    bVar12 = *piStack_34 == 0;
    piVar5 = piStack_34;
    goto LAB_006dcf68;
  }
  if ((piVar5[0x15] & 0x400U) == 0) {
    FUN_006e15d0(PTR_DAT_00a16b7c,"type \'%.100s\' is not an acceptable base type",piVar5[3]);
LAB_006dcfa5:
    *piStack_34 = *piStack_34 + -1;
    if (*piStack_34 == 0) {
      (**(code **)(piStack_34[1] + 0x18))(piStack_34);
      return (int *)0x0;
    }
    return (int *)0x0;
  }
  iVar3 = FUN_006fd8b0(iStack_2c,"__slots__");
  uStack_20 = (uint)(piVar5[0x24] == 0);
  piStack_28 = (int *)0x0;
  param_3 = 0;
  param_2 = 0;
  if ((piVar5[0x1a] == 0) && (piVar5[5] == 0)) {
    iStack_1c = 1;
  }
  else {
    iStack_1c = 0;
  }
  if (iVar3 != 0) {
    piStack_30 = (int *)iVar3;
    if ((*(int *)(iVar3 + 4) == 0xa1b450) ||
       (iVar2 = FUN_006d5670(*(int *)(iVar3 + 4),0xa1b450), iVar2 != 0)) {
      piStack_30 = (int *)FUN_006dff80(1,iVar3);
    }
    else {
      piStack_30 = (int *)FUN_00704ba0(iVar3);
    }
    if (piStack_30 == (int *)0x0) goto LAB_006dcfa5;
    piVar6 = (int *)piStack_30[2];
    piStack_28 = piVar6;
    if (((int)piVar6 < 1) || (piVar5[5] == 0)) {
      piVar5 = (int *)FUN_006d5f70(piStack_30,piVar6);
      if (piVar5 != (int *)0x0) {
        if (piVar5 != piStack_30) {
          *piStack_30 = *piStack_30 + -1;
          if (*piStack_30 == 0) {
            (**(code **)(piStack_30[1] + 0x18))(piStack_30);
          }
          piStack_30 = piVar5;
        }
        iVar3 = 0;
        if (0 < (int)piVar6) {
          piStack_10 = piStack_30 + 3;
          do {
            iVar2 = *piStack_10;
            iVar7 = FUN_006d5eb0();
            if (iVar7 == 0) goto LAB_006dd292;
            iVar7 = 9;
            bVar12 = true;
            pcVar13 = (char *)(iVar2 + 0x14);
            pcVar9 = "__dict__";
            do {
              if (iVar7 == 0) break;
              iVar7 = iVar7 + -1;
              bVar12 = *pcVar13 == *pcVar9;
              pcVar13 = pcVar13 + 1;
              pcVar9 = pcVar9 + 1;
            } while (bVar12);
            if (bVar12) {
              if ((uStack_20 != 0) && (param_3 == 0)) {
                param_3 = 1;
                goto LAB_006dd136;
              }
              pcVar13 = "__dict__ slot disallowed: we already got one";
LAB_006dd28a:
              FUN_006e0f80(PTR_DAT_00a16b7c,pcVar13);
              goto LAB_006dd292;
            }
LAB_006dd136:
            iVar7 = 0xc;
            bVar12 = true;
            pcVar13 = (char *)(iVar2 + 0x14);
            pcVar9 = "__weakref__";
            do {
              if (iVar7 == 0) break;
              iVar7 = iVar7 + -1;
              bVar12 = *pcVar13 == *pcVar9;
              pcVar13 = pcVar13 + 1;
              pcVar9 = pcVar9 + 1;
            } while (bVar12);
            if (bVar12) {
              if ((iStack_1c == 0) || (param_2 != 0)) {
                pcVar13 = 
                "__weakref__ slot disallowed: either we already got one, or __itemsize__ != 0";
                goto LAB_006dd28a;
              }
              param_2 = 1;
            }
            piStack_10 = piStack_10 + 1;
            iVar3 = iVar3 + 1;
          } while (iVar3 < (int)piVar6);
        }
        piStack_4 = (int *)FUN_006dfd20((int)piVar6 + (-param_3 - param_2));
        if (piStack_4 != (int *)0x0) {
          piStack_10 = (int *)0x0;
          iStack_8 = 0;
          if (0 < (int)piVar6) {
            piStack_c = piStack_4 + 3;
            piVar5 = piStack_30 + 3;
            do {
              pcVar13 = (char *)(*piVar5 + 0x14);
              if (param_3 == 0) {
LAB_006dd1d6:
                if (param_2 != 0) {
                  iVar3 = 0xc;
                  bVar12 = true;
                  pcVar9 = "__weakref__";
                  do {
                    if (iVar3 == 0) break;
                    iVar3 = iVar3 + -1;
                    bVar12 = *pcVar13 == *pcVar9;
                    pcVar13 = pcVar13 + 1;
                    pcVar9 = pcVar9 + 1;
                  } while (bVar12);
                  if (bVar12) goto LAB_006dd217;
                }
                iVar3 = FUN_00726150(piStack_18,*piVar5);
                if (iVar3 == 0) goto LAB_006dd292;
                piStack_10 = (int *)((int)piStack_10 + 1);
                *piStack_c = iVar3;
                piStack_c = piStack_c + 1;
              }
              else {
                bVar12 = true;
                iVar3 = 9;
                pcVar9 = pcVar13;
                pcVar10 = "__dict__";
                do {
                  if (iVar3 == 0) break;
                  iVar3 = iVar3 + -1;
                  bVar12 = *pcVar9 == *pcVar10;
                  pcVar9 = pcVar9 + 1;
                  pcVar10 = pcVar10 + 1;
                } while (bVar12);
                piVar6 = piStack_28;
                if (!bVar12) goto LAB_006dd1d6;
              }
LAB_006dd217:
              iStack_8 = iStack_8 + 1;
              piVar5 = piVar5 + 1;
            } while (iStack_8 < (int)piVar6);
          }
          piStack_28 = piStack_10;
          *piStack_30 = *piStack_30 + -1;
          if (*piStack_30 == 0) {
            (**(code **)(piStack_30[1] + 0x18))(piStack_30);
          }
          piStack_30 = piStack_4;
          piVar5 = piStack_14;
          if ((1 < iStack_24) &&
             ((((uStack_20 != 0 && (param_3 == 0)) || ((iStack_1c != 0 && (param_2 == 0)))) &&
              (0 < iStack_24)))) {
            piVar6 = piStack_34 + 3;
            iVar3 = 0;
            do {
              piVar11 = (int *)*piVar6;
              if (piVar11 != piStack_14) {
                if (piVar11[1] == 0xa1e968) {
                  if ((uStack_20 != 0) && (param_3 == 0)) {
                    param_3 = 1;
                  }
                  if ((iStack_1c != 0) && (param_2 == 0)) {
                    param_2 = 1;
                  }
                  break;
                }
                if (((uStack_20 != 0) && (param_3 == 0)) && (piVar11[0x24] != 0)) {
                  param_3 = 1;
                }
                if (((iStack_1c != 0) && (param_2 == 0)) && (piVar11[0x1a] != 0)) {
                  param_2 = 1;
                }
                if (((uStack_20 == 0) || (param_3 != 0)) && ((iStack_1c == 0 || (param_2 != 0))))
                break;
              }
              iVar3 = iVar3 + 1;
              piVar6 = piVar6 + 1;
            } while (iVar3 < iStack_24);
          }
          goto LAB_006dd34a;
        }
      }
    }
    else {
      FUN_006e15d0(PTR_DAT_00a16b7c,"nonempty __slots__ not supported for subtype of \'%s\'",
                   piVar5[3]);
    }
LAB_006dd292:
    *piStack_34 = *piStack_34 + -1;
    if (*piStack_34 == 0) {
      (**(code **)(piStack_34[1] + 0x18))(piStack_34);
    }
    *piStack_30 = *piStack_30 + -1;
    bVar12 = *piStack_30 == 0;
    piVar5 = piStack_30;
LAB_006dcf68:
    if (!bVar12) {
      return (int *)0x0;
    }
    (**(code **)(piVar5[1] + 0x18))(piVar5);
    return (int *)0x0;
  }
  param_3 = (uint)(uStack_20 != 0);
  piStack_30 = (int *)0x0;
  if (iStack_1c != 0) {
    param_2 = 1;
  }
LAB_006dd34a:
  piVar6 = (int *)(**(code **)(param_1 + 0x98))(param_1,piStack_28);
  if (piVar6 == (int *)0x0) {
    if ((piStack_30 != (int *)0x0) && (*piStack_30 = *piStack_30 + -1, *piStack_30 == 0)) {
      (**(code **)(piStack_30[1] + 0x18))(piStack_30);
    }
    *piStack_34 = *piStack_34 + -1;
    bVar12 = *piStack_34 == 0;
    piVar5 = piStack_34;
    goto LAB_006dcf68;
  }
  *piStack_18 = *piStack_18 + 1;
  piVar6[0x68] = (int)piStack_18;
  piVar6[0x69] = (int)piStack_30;
  piVar6[0x15] = 0x207eb;
  if ((piVar5[0x15] & 0x4000U) != 0) {
    piVar6[0x15] = 0x247eb;
  }
  if (((*(byte *)(piVar5 + 0x15) & 0x10) != 0) || (piVar5[0xc] == 0)) {
    piVar6[0x15] = piVar6[0x15] | 0x10;
  }
  piVar6[0xc] = (int)(piVar6 + 0x30);
  piVar6[0xd] = (int)(piVar6 + 0x5a);
  piVar6[0xe] = (int)(piVar6 + 0x57);
  piVar6[0x14] = (int)(piVar6 + 100);
  piVar6[3] = (int)(piStack_18 + 5);
  piVar6[0x2a] = (int)piStack_34;
  *piVar5 = *piVar5 + 1;
  piVar6[0x20] = (int)piVar5;
  iStack_2c = FUN_006fde60(iStack_2c);
  piVar6[0x21] = iStack_2c;
  if (iStack_2c == 0) {
    *piVar6 = *piVar6 + -1;
    if (*piVar6 == 0) {
      (**(code **)(piVar6[1] + 0x18))(piVar6);
      return (int *)0x0;
    }
    return (int *)0x0;
  }
  iVar3 = FUN_006fd8b0(iStack_2c,"__module__");
  if ((((iVar3 == 0) && (iVar3 = FUN_00708860(), iVar3 != 0)) &&
      (iVar3 = FUN_006fd8b0(iVar3,"__name__"), iVar3 != 0)) &&
     (iVar3 = FUN_006fd8f0(iStack_2c,"__module__",iVar3), iVar3 < 0)) {
    return (int *)0x0;
  }
  iVar3 = FUN_006fd8b0(iStack_2c,"__doc__");
  if ((iVar3 != 0) &&
     ((*(int *)(iVar3 + 4) == 0xa1b450 ||
      (iVar2 = FUN_006d5670(*(int *)(iVar3 + 4),0xa1b450), iVar2 != 0)))) {
    iVar2 = *(int *)(iVar3 + 8) + 1;
    iVar7 = FUN_00723860(iVar2);
    if (iVar7 == 0) goto LAB_006dd516;
    memcpy(iVar7,iVar3 + 0x14,iVar2);
    piVar6[0x16] = iVar7;
  }
  iVar3 = FUN_006fd8b0(iStack_2c,"__new__");
  if ((iVar3 != 0) && (*(int *)(iVar3 + 4) == 0xa249b8)) {
    piVar5 = (int *)FUN_00725d80(iVar3);
    if (piVar5 == (int *)0x0) goto LAB_006dd516;
    FUN_006fd8f0(iStack_2c,"__new__",piVar5);
    *piVar5 = *piVar5 + -1;
    if (*piVar5 == 0) {
      (**(code **)(piVar5[1] + 0x18))(piVar5);
    }
  }
  iVar3 = piStack_14[4];
  piVar5 = (int *)(*(int *)(piVar6[1] + 0x10) + (int)piVar6);
  if ((piStack_30 != (int *)0x0) && (0 < (int)piStack_28)) {
    piVar8 = piStack_30 + 3;
    piVar11 = piStack_28;
    do {
      iVar2 = *piVar8;
      piVar5[2] = iVar3;
      *piVar5 = iVar2 + 0x14;
      piVar5[1] = 0x10;
      iVar3 = iVar3 + 4;
      piVar8 = piVar8 + 1;
      piVar5 = piVar5 + 5;
      piVar11 = (int *)((int)piVar11 + -1);
    } while (piVar11 != (int *)0x0);
  }
  if (param_3 != 0) {
    if (piStack_14[5] == 0) {
      piVar6[0x24] = iVar3;
    }
    else {
      piVar6[0x24] = -4;
    }
    iVar3 = iVar3 + 4;
  }
  if (param_2 != 0) {
    piVar6[0x1a] = iVar3;
    iVar3 = iVar3 + 4;
  }
  piVar6[4] = iVar3;
  piVar6[5] = piStack_14[5];
  piVar6[0x1e] = *(int *)(piVar6[1] + 0x10) + (int)piVar6;
  iVar2 = piVar6[0x1a];
  if (iVar2 == 0) {
LAB_006dd65a:
    if (piVar6[0x24] == 0) {
LAB_006dd66c:
      piVar6[0x1f] = 0;
    }
    else {
      piVar6[0x1f] = 0xa152a4;
    }
  }
  else {
    if (piVar6[0x24] == 0) {
      if (iVar2 == 0) goto LAB_006dd65a;
      if (piVar6[0x24] == 0) {
        piVar6[0x1f] = 0xa152cc;
        goto LAB_006dd673;
      }
      if (iVar2 == 0) goto LAB_006dd65a;
      goto LAB_006dd66c;
    }
    piVar6[0x1f] = 0xa15268;
  }
LAB_006dd673:
  if ((piVar6[0x24] != 0) || (0 < (int)piStack_28)) {
    if ((piStack_14[8] == 0) && (piStack_14[0x12] == 0)) {
      piVar6[0x12] = (int)FUN_006de610;
    }
    if ((piStack_14[9] == 0) && (piStack_14[0x13] == 0)) {
      piVar6[0x13] = (int)FUN_006de870;
    }
  }
  piVar6[6] = (int)&UNK_006d5400;
  if ((iVar3 != 8) || (piVar6[5] != 0)) {
    piVar6[0x15] = piVar6[0x15] | 0x4000;
  }
  piVar6[0x26] = (int)FUN_006d5160;
  if ((piVar6[0x15] & 0x4000U) == 0) {
    piVar6[0x28] = (int)FUN_007239c0;
  }
  else {
    piVar6[0x28] = (int)FUN_006fefd0;
    piVar6[0x17] = (int)&UNK_006d52a0;
    piVar6[0x18] = (int)&UNK_006d53b0;
  }
  iVar3 = FUN_006da5c0(piVar6);
  if (-1 < iVar3) {
    FUN_006d9370();
    puVar1 = PTR_s___len___00a15590;
    while (puVar1 != (undefined *)0x0) {
      piVar5 = (int *)FUN_006d91a0(piVar6);
      puVar1 = (undefined *)*piVar5;
    }
    return piVar6;
  }
LAB_006dd516:
  *piVar6 = *piVar6 + -1;
  if (*piVar6 == 0) {
    (**(code **)(piVar6[1] + 0x18))(piVar6);
    return (int *)0x0;
  }
  return (int *)0x0;
}

