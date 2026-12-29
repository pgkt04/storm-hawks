
undefined4 FUN_0070ca70(int param_1,undefined4 param_2,int *param_3)

{
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  int *piVar5;
  char *pcVar6;
  char *pcVar7;
  bool bVar8;
  
  pcVar1 = (char *)FUN_006ecc50(param_2);
  if ((((*pcVar1 == '_') && (pcVar1[1] == '_')) &&
      (iVar2 = FUN_006ecc00(param_2), pcVar1[iVar2 + -1] == '_')) && (pcVar1[iVar2 + -2] == '_')) {
    iVar2 = 9;
    bVar8 = true;
    pcVar6 = pcVar1;
    pcVar7 = "__dict__";
    do {
      if (iVar2 == 0) break;
      iVar2 = iVar2 + -1;
      bVar8 = *pcVar6 == *pcVar7;
      pcVar6 = pcVar6 + 1;
      pcVar7 = pcVar7 + 1;
    } while (bVar8);
    if (bVar8) {
      iVar2 = FUN_007075d0();
      if (iVar2 != 0) {
        FUN_006e0f80(PTR_DAT_00a175e0,"__dict__ not accessible in restricted mode");
        return 0xffffffff;
      }
      if ((param_3 == (int *)0x0) ||
         ((param_3[1] != 0xa1d1b8 && (iVar2 = FUN_006d5670(param_3[1],0xa1d1b8), iVar2 == 0)))) {
        FUN_006e0f80(PTR_DAT_00a16b7c,"__dict__ must be set to a dictionary");
        return 0xffffffff;
      }
      piVar4 = *(int **)(param_1 + 0xc);
      *param_3 = *param_3 + 1;
      *(int **)(param_1 + 0xc) = param_3;
      *piVar4 = *piVar4 + -1;
      if (*piVar4 == 0) {
        (**(code **)(piVar4[1] + 0x18))(piVar4);
        return 0;
      }
      return 0;
    }
    iVar2 = 10;
    bVar8 = true;
    pcVar6 = "__class__";
    do {
      if (iVar2 == 0) break;
      iVar2 = iVar2 + -1;
      bVar8 = *pcVar1 == *pcVar6;
      pcVar1 = pcVar1 + 1;
      pcVar6 = pcVar6 + 1;
    } while (bVar8);
    if (bVar8) {
      iVar2 = FUN_007075d0();
      if (iVar2 != 0) {
        FUN_006e0f80(PTR_DAT_00a175e0,"__class__ not accessible in restricted mode");
        return 0xffffffff;
      }
      if ((param_3 == (int *)0x0) || (param_3[1] != 0xa1e968)) {
        FUN_006e0f80(PTR_DAT_00a16b7c,"__class__ must be set to a class");
        return 0xffffffff;
      }
      piVar4 = *(int **)(param_1 + 8);
      *param_3 = *param_3 + 1;
      *(int **)(param_1 + 8) = param_3;
      *piVar4 = *piVar4 + -1;
      if (*piVar4 == 0) {
        (**(code **)(piVar4[1] + 0x18))(piVar4);
        return 0;
      }
      return 0;
    }
  }
  if (param_3 == (int *)0x0) {
    iVar2 = *(int *)(*(int *)(param_1 + 8) + 0x1c);
  }
  else {
    iVar2 = *(int *)(*(int *)(param_1 + 8) + 0x18);
  }
  if (iVar2 == 0) {
    uVar3 = func_0x0070ca10();
    return uVar3;
  }
  if (param_3 == (int *)0x0) {
    piVar4 = (int *)FUN_006dff80(2,param_1,param_2);
  }
  else {
    piVar4 = (int *)FUN_006dff80(3,param_1,param_2,param_3);
  }
  if (piVar4 != (int *)0x0) {
    piVar5 = (int *)FUN_00707680(iVar2,piVar4,0);
    *piVar4 = *piVar4 + -1;
    if (*piVar4 == 0) {
      (**(code **)(piVar4[1] + 0x18))(piVar4);
    }
    if (piVar5 != (int *)0x0) {
      *piVar5 = *piVar5 + -1;
      if (*piVar5 == 0) {
        (**(code **)(piVar5[1] + 0x18))(piVar5);
      }
      return 0;
    }
  }
  return 0xffffffff;
}

