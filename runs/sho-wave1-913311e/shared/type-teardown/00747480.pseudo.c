
void FUN_00747480(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 8);
  *(undefined4 *)(param_1 + 0x34) = 0;
  if (piVar1 != (int *)0x0) {
    *piVar1 = *piVar1 + -1;
    piVar1 = *(int **)(param_1 + 8);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  piVar1 = *(int **)(param_1 + 0x10);
  if (piVar1 != (int *)0x0) {
    *piVar1 = *piVar1 + -1;
    piVar1 = *(int **)(param_1 + 0x10);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  piVar1 = *(int **)(param_1 + 0xc);
  if (piVar1 != (int *)0x0) {
    *piVar1 = *piVar1 + -1;
    piVar1 = *(int **)(param_1 + 0xc);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  piVar1 = *(int **)(param_1 + 0x14);
  if (piVar1 != (int *)0x0) {
    *piVar1 = *piVar1 + -1;
    piVar1 = *(int **)(param_1 + 0x14);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  piVar1 = *(int **)(param_1 + 0x18);
  if (piVar1 != (int *)0x0) {
    *piVar1 = *piVar1 + -1;
    piVar1 = *(int **)(param_1 + 0x18);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  FUN_007239c0(param_1);
  return;
}

