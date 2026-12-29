
int * FUN_006fa140(undefined *param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  
  if (((*(int *)(param_1 + 4) == 0xa1c8e8) || (*(int *)(param_1 + 4) == 0xa1c9a8)) &&
     (param_1 = *(undefined **)(param_1 + 8), param_1 == &DAT_00a163b8)) {
    FUN_006e0f80(PTR_DAT_00a18724,"weakly-referenced object no longer exists");
    return (int *)0x0;
  }
  piVar1 = (int *)FUN_006ddeb0(param_1);
  if (piVar1 == (int *)0x0) {
    return (int *)0x0;
  }
  if ((piVar1[1] != 0xa23b20) && (iVar2 = FUN_006d5670(piVar1[1],0xa23b20), iVar2 == 0)) {
    return piVar1;
  }
  piVar3 = (int *)FUN_0071fb20(piVar1,0,0);
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  if (piVar3 == (int *)0x0) {
    return (int *)0x0;
  }
  return piVar3;
}

