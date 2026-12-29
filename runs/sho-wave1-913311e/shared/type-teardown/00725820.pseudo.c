
void FUN_00725820(int param_1)

{
  int *piVar1;
  
  *(undefined4 *)(param_1 + -8) = 0xfffffffe;
  **(undefined4 **)(param_1 + -0xc) = *(undefined4 *)(param_1 + -0x10);
  *(undefined4 *)(*(int *)(param_1 + -0x10) + 4) = *(undefined4 *)(param_1 + -0xc);
  *(undefined4 *)(param_1 + -0x10) = 0;
  if (*(int *)(param_1 + 0x24) != 0) {
    FUN_006fb590(param_1);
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
  if (*(int *)(param_1 + 0x28) != 0) {
    **(int **)(param_1 + 0x28) = **(int **)(param_1 + 0x28) + -1;
    piVar1 = *(int **)(param_1 + 0x28);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  **(int **)(param_1 + 0x1c) = **(int **)(param_1 + 0x1c) + -1;
  piVar1 = *(int **)(param_1 + 0x1c);
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    **(int **)(param_1 + 0x10) = **(int **)(param_1 + 0x10) + -1;
    piVar1 = *(int **)(param_1 + 0x10);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  if (*(int *)(param_1 + 0x18) != 0) {
    **(int **)(param_1 + 0x18) = **(int **)(param_1 + 0x18) + -1;
    piVar1 = *(int **)(param_1 + 0x18);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  if (*(int *)(param_1 + 0x20) != 0) {
    **(int **)(param_1 + 0x20) = **(int **)(param_1 + 0x20) + -1;
    piVar1 = *(int **)(param_1 + 0x20);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  if (*(int *)(param_1 + 0x14) != 0) {
    **(int **)(param_1 + 0x14) = **(int **)(param_1 + 0x14) + -1;
    piVar1 = *(int **)(param_1 + 0x14);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  FUN_006fefd0(param_1);
  return;
}

