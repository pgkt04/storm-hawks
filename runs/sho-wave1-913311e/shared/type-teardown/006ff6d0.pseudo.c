
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_006ff6d0(int param_1,int *param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  undefined *puVar7;
  int *piVar8;
  int *piVar9;
  float10 fVar10;
  float10 fVar11;
  float10 fVar12;
  undefined *puStack_5c;
  int iStack_58;
  undefined4 uStack_54;
  uint uStack_4c;
  double dStack_48;
  
  dStack_48 = *(double *)(param_1 + 8);
  if ((param_2[1] == 0xa1e4b8) || (iVar1 = FUN_006d5670(param_2[1],0xa1e4b8), iVar1 != 0)) {
    fVar10 = (float10)dStack_48;
    fVar11 = (float10)*(double *)(param_2 + 2);
    goto LAB_006ff76d;
  }
  iVar2 = _finite(SUB84(dStack_48,0),(int)((ulonglong)dStack_48 >> 0x20));
  iVar1 = param_2[1];
  if (iVar2 == 0) {
    if ((((iVar1 != 0xa1e7e8) && (iVar1 = FUN_006d5670(iVar1,0xa1e7e8), iVar1 == 0)) &&
        (param_2[1] != 0xa1f400)) && (iVar1 = FUN_006d5670(param_2[1],0xa1f400), iVar1 == 0)) {
LAB_006ff7bd:
      _DAT_00a16480 = _DAT_00a16480 + 1;
      return &DAT_00a16480;
    }
    fVar11 = (float10)0;
LAB_006ff767:
    fVar10 = (float10)dStack_48;
  }
  else {
    if ((iVar1 == 0xa1e7e8) || (iVar1 = FUN_006d5670(iVar1,0xa1e7e8), iVar1 != 0)) {
      fVar11 = (float10)param_2[2];
      goto LAB_006ff767;
    }
    if ((param_2[1] != 0xa1f400) && (iVar1 = FUN_006d5670(param_2[1],0xa1f400), iVar1 == 0))
    goto LAB_006ff7bd;
    if (dStack_48 == 0.0) {
      iVar1 = 0;
    }
    else if (0.0 <= dStack_48) {
      iVar1 = 1;
    }
    else {
      iVar1 = -1;
    }
    iStack_58 = FUN_00710c20(param_2);
    if (iVar1 == iStack_58) {
      uVar3 = FUN_00710c40(param_2);
      if (uVar3 == 0xffffffff) {
        iVar2 = FUN_006e0fc0();
        if (iVar2 != 0) {
          FUN_006e1160();
          fVar10 = (float10)iVar1;
          fVar11 = (float10)iStack_58 + (float10)iStack_58;
          goto LAB_006ff76d;
        }
      }
      else if (uVar3 < 0x31) {
        fVar11 = (float10)FUN_00711150(param_2);
        goto LAB_006ff767;
      }
      if (iVar1 < 0) {
        param_3 = *(int *)(param_3 * 4 + 0xa162c8);
        dStack_48 = -dStack_48;
      }
      frexp(SUB84(dStack_48,0),(int)((ulonglong)dStack_48 >> 0x20),&uStack_4c);
      if (((int)uStack_4c < 0) || (uStack_4c < uVar3)) {
        fVar10 = (float10)1;
        fVar11 = (float10)2.0;
      }
      else {
        if (uStack_4c <= uVar3) {
          piVar8 = (int *)0x0;
          puStack_5c = (undefined *)0x0;
          if (iStack_58 < 0) {
            param_2 = (int *)FUN_00702910(param_2);
            if (param_2 == (int *)0x0) {
              return (undefined *)0x0;
            }
          }
          else {
            *param_2 = *param_2 + 1;
          }
          fVar11 = (float10)modf(SUB84(dStack_48,0),(int)((ulonglong)dStack_48 >> 0x20),&iStack_58);
          dStack_48 = (double)fVar11;
          piVar4 = (int *)FUN_007107b0(iStack_58,uStack_54);
          if (piVar4 == (int *)0x0) goto LAB_006ff9fc;
          piVar5 = param_2;
          if (dStack_48 == 0.0) {
LAB_006ff9c2:
            iVar1 = FUN_006df5a0(piVar4,piVar5,param_3);
            piVar9 = piVar4;
            param_2 = piVar5;
            if (-1 < iVar1) {
              puStack_5c = (undefined *)FUN_006e5360(iVar1);
            }
          }
          else {
            piVar8 = (int *)FUN_007050a0(1);
            piVar9 = piVar4;
            if (piVar8 != (int *)0x0) {
              piVar5 = (int *)FUN_007021f0(param_2,piVar8);
              if (piVar5 != (int *)0x0) {
                *param_2 = *param_2 + -1;
                if (*param_2 == 0) {
                  (**(code **)(param_2[1] + 0x18))(param_2);
                }
                piVar6 = (int *)FUN_007021f0(piVar4,piVar8);
                param_2 = piVar5;
                if (piVar6 != (int *)0x0) {
                  *piVar4 = *piVar4 + -1;
                  if (*piVar4 == 0) {
                    (**(code **)(piVar4[1] + 0x18))(piVar4);
                  }
                  piVar4 = (int *)FUN_007020d0(piVar6,piVar8);
                  piVar9 = piVar6;
                  if (piVar4 != (int *)0x0) {
                    *piVar6 = *piVar6 + -1;
                    if (*piVar6 == 0) {
                      (**(code **)(piVar6[1] + 0x18))(piVar6);
                    }
                    goto LAB_006ff9c2;
                  }
                }
              }
            }
          }
          if ((piVar9 != (int *)0x0) && (*piVar9 = *piVar9 + -1, *piVar9 == 0)) {
            (**(code **)(piVar9[1] + 0x18))(piVar9);
          }
LAB_006ff9fc:
          if ((param_2 != (int *)0x0) && (*param_2 = *param_2 + -1, *param_2 == 0)) {
            (**(code **)(param_2[1] + 0x18))(param_2);
          }
          if ((piVar8 != (int *)0x0) && (*piVar8 = *piVar8 + -1, *piVar8 == 0)) {
            (**(code **)(piVar8[1] + 0x18))(piVar8);
          }
          return puStack_5c;
        }
        fVar10 = (float10)2.0;
        fVar11 = (float10)1;
      }
    }
    else {
      fVar10 = (float10)iVar1;
      fVar11 = (float10)iStack_58;
    }
  }
LAB_006ff76d:
  fVar12 = fVar11;
  switch(param_3) {
  case 2:
    if (fVar10 != fVar11) break;
    goto code_r0x006ffac6;
  case 3:
    if (fVar10 != fVar11) {
      puVar7 = (undefined *)FUN_006e5360(1);
      return puVar7;
    }
    break;
  case 4:
    fVar12 = fVar10;
    fVar10 = fVar11;
  case 0:
    if (fVar10 < fVar12) {
code_r0x006ffac6:
      puVar7 = (undefined *)FUN_006e5360(1);
      return puVar7;
    }
    break;
  case 5:
    fVar12 = fVar10;
    fVar10 = fVar11;
  case 1:
    if (fVar10 <= fVar12) {
      puVar7 = (undefined *)FUN_006e5360(1);
      return puVar7;
    }
    break;
  default:
    puVar7 = (undefined *)FUN_006e5360(0);
    return puVar7;
  }
  puVar7 = (undefined *)FUN_006e5360(0);
  return puVar7;
}

