
int * FUN_00755dd0(int param_1)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  
  piVar4 = *(int **)(param_1 + 0x10);
  if (*(int *)(param_1 + 8) == 0x7fffffff) {
    FUN_006e0f80(PTR_DAT_00a18598,"enumerate() is limited to LONG_MAX items");
    return (int *)0x0;
  }
  piVar2 = (int *)(**(code **)(*(int *)(*(int *)(param_1 + 0xc) + 4) + 0x70))
                            (*(int *)(param_1 + 0xc));
  if (piVar2 == (int *)0x0) {
    return (int *)0x0;
  }
  piVar3 = (int *)FUN_007050a0(*(undefined4 *)(param_1 + 8));
  if (piVar3 == (int *)0x0) {
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
      return (int *)0x0;
    }
    return (int *)0x0;
  }
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
  if (*piVar4 == 1) {
    *piVar4 = 2;
    *(int *)piVar4[3] = *(int *)piVar4[3] + -1;
    piVar1 = (int *)piVar4[3];
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    *(int *)piVar4[4] = *(int *)piVar4[4] + -1;
    piVar1 = (int *)piVar4[4];
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  else {
    piVar4 = (int *)FUN_006dfd20(2);
    if (piVar4 == (int *)0x0) {
      *piVar3 = *piVar3 + -1;
      if (*piVar3 == 0) {
        (**(code **)(piVar3[1] + 0x18))(piVar3);
      }
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        (**(code **)(piVar2[1] + 0x18))(piVar2);
        return (int *)0x0;
      }
      return (int *)0x0;
    }
  }
  piVar4[3] = (int)piVar3;
  piVar4[4] = (int)piVar2;
  return piVar4;
}

