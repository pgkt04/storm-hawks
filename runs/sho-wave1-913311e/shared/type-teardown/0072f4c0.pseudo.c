
void FUN_0072f4c0(int param_1)

{
  int *piVar1;
  
  **(int **)(param_1 + 0x10) = **(int **)(param_1 + 0x10) + -1;
  piVar1 = *(int **)(param_1 + 0x10);
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  **(int **)(param_1 + 8) = **(int **)(param_1 + 8) + -1;
  piVar1 = *(int **)(param_1 + 8);
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  **(int **)(param_1 + 0xc) = **(int **)(param_1 + 0xc) + -1;
  piVar1 = *(int **)(param_1 + 0xc);
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  FUN_007239c0(param_1);
  return;
}

