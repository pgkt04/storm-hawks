
void FUN_007175d0(int param_1)

{
  int *piVar1;
  
  FUN_006fee80(param_1);
  if (*(int *)(param_1 + 8) != 0) {
    FUN_007173a0(param_1);
    **(int **)(param_1 + 8) = **(int **)(param_1 + 8) + -1;
    piVar1 = *(int **)(param_1 + 8);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  (**(code **)(*(int *)(param_1 + 4) + 0xa0))(param_1);
  return;
}

