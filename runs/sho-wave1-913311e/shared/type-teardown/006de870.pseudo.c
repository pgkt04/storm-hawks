
/* WARNING: Removing unreachable block (ram,0x006dea2d) */

int FUN_006de870(int param_1,int *param_2,int param_3)

{
  undefined4 *puVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  char *pcVar9;
  int iStack_8;
  
  iVar6 = *(int *)(param_1 + 4);
  iStack_8 = -1;
  if ((param_2[1] == 0xa1b450) || (iVar4 = FUN_006d5670(param_2[1],0xa1b450), iVar4 != 0)) {
    *param_2 = *param_2 + 1;
  }
  else {
    if ((param_2[1] != 0xa23b20) && (iVar4 = FUN_006d5670(param_2[1],0xa23b20), iVar4 == 0)) {
      FUN_006e15d0(PTR_DAT_00a16b7c,"attribute name must be string, not \'%.200s\'",
                   *(undefined4 *)(param_2[1] + 0xc));
      return -1;
    }
    param_2 = (int *)FUN_0071fb20(param_2,0,0);
    if (param_2 == (int *)0x0) {
      return -1;
    }
  }
  if ((*(int *)(iVar6 + 0x84) == 0) && (iVar4 = FUN_006da5c0(iVar6), iVar4 < 0)) goto LAB_006dea67;
  iVar4 = FUN_006d6060(iVar6,param_2);
  if ((iVar4 != 0) &&
     (((*(uint *)(*(int *)(iVar4 + 4) + 0x54) & 0x100) != 0 &&
      (pcVar2 = *(code **)(*(int *)(iVar4 + 4) + 0x8c), pcVar2 != (code *)0x0)))) {
    iStack_8 = (*pcVar2)(iVar4,param_1,param_3);
    goto LAB_006dea67;
  }
  iVar3 = *(int *)(param_1 + 4);
  if ((*(uint *)(iVar3 + 0x54) & 0x100) != 0) {
    iVar7 = *(int *)(iVar3 + 0x90);
    if (iVar7 != 0) {
      if (iVar7 < 0) {
        iVar8 = *(int *)(param_1 + 8);
        if (iVar8 < 0) {
          iVar8 = -iVar8;
        }
        iVar7 = iVar7 + (*(int *)(iVar3 + 0x14) * iVar8 + 3 + *(int *)(iVar3 + 0x10) & 0xfffffffcU);
      }
      puVar1 = (undefined4 *)(iVar7 + param_1);
      if (puVar1 != (undefined4 *)0x0) {
        piVar5 = (int *)*puVar1;
        if (piVar5 == (int *)0x0) {
          if (param_3 == 0) goto LAB_006dea3f;
          piVar5 = (int *)FUN_006fdcc0();
          if (piVar5 == (int *)0x0) goto LAB_006dea67;
          *puVar1 = piVar5;
        }
        *piVar5 = *piVar5 + 1;
        if (param_3 == 0) {
          iStack_8 = FUN_006fbe60(piVar5,param_2);
        }
        else {
          iStack_8 = FUN_006fbd90(piVar5,param_2,param_3);
        }
        if ((iStack_8 < 0) && (iVar6 = FUN_006e1110(PTR_DAT_00a17e28), iVar6 != 0)) {
          FUN_006e0e90(PTR_DAT_00a178f0,param_2);
        }
        *piVar5 = *piVar5 + -1;
        if (*piVar5 == 0) {
          (**(code **)(piVar5[1] + 0x18))(piVar5);
        }
        goto LAB_006dea67;
      }
    }
  }
LAB_006dea3f:
  if (iVar4 == 0) {
    pcVar9 = "\'%.100s\' object has no attribute \'%.200s\'";
  }
  else {
    pcVar9 = "\'%.50s\' object attribute \'%.400s\' is read-only";
  }
  FUN_006e15d0(PTR_DAT_00a178f0,pcVar9,*(undefined4 *)(iVar6 + 0xc),param_2 + 5);
LAB_006dea67:
  *param_2 = *param_2 + -1;
  if (*param_2 == 0) {
    (**(code **)(param_2[1] + 0x18))(param_2);
  }
  return iStack_8;
}

