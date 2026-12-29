
int * FUN_006d9d90(int param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  if (*(code **)(param_1 + 0x9c) == (code *)0x0) {
    FUN_006e15d0(PTR_DAT_00a16b7c,"cannot create \'%.100s\' instances",
                 *(undefined4 *)(param_1 + 0xc));
    return (int *)0x0;
  }
  piVar1 = (int *)(**(code **)(param_1 + 0x9c))(param_1,param_2,param_3);
  if (piVar1 == (int *)0x0) {
    return (int *)0x0;
  }
  if ((param_1 == 0xa15380) &&
     (((*(int *)(param_2 + 4) == 0xa16588 ||
       (iVar2 = FUN_006d5670(*(int *)(param_2 + 4),0xa16588), iVar2 != 0)) &&
      (*(int *)(param_2 + 8) == 1)))) {
    if (param_3 == 0) {
      return piVar1;
    }
    if (((*(int *)(param_3 + 4) == 0xa1d1b8) ||
        (iVar2 = FUN_006d5670(*(int *)(param_3 + 4),0xa1d1b8), iVar2 != 0)) &&
       (iVar2 = FUN_006fcf20(param_3), iVar2 == 0)) {
      return piVar1;
    }
  }
  iVar2 = piVar1[1];
  iVar3 = FUN_006d5670(iVar2,param_1);
  if (((iVar3 != 0) && ((*(uint *)(iVar2 + 0x54) & 0x100) != 0)) &&
     ((*(code **)(iVar2 + 0x94) != (code *)0x0 &&
      (iVar2 = (**(code **)(iVar2 + 0x94))(piVar1,param_2,param_3), iVar2 < 0)))) {
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    piVar1 = (int *)0x0;
  }
  return piVar1;
}

