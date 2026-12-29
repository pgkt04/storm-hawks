
void FUN_006d60c0(int param_1)

{
  int *piVar1;
  
  *(undefined4 *)(param_1 + -8) = 0xfffffffe;
  **(undefined4 **)(param_1 + -0xc) = *(undefined4 *)(param_1 + -0x10);
  *(undefined4 *)(*(int *)(param_1 + -0x10) + 4) = *(undefined4 *)(param_1 + -0xc);
  *(undefined4 *)(param_1 + -0x10) = 0;
  FUN_006fb590(param_1);
  if (*(int *)(param_1 + 0x80) != 0) {
    **(int **)(param_1 + 0x80) = **(int **)(param_1 + 0x80) + -1;
    piVar1 = *(int **)(param_1 + 0x80);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  if (*(int *)(param_1 + 0x84) != 0) {
    **(int **)(param_1 + 0x84) = **(int **)(param_1 + 0x84) + -1;
    piVar1 = *(int **)(param_1 + 0x84);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  if (*(int *)(param_1 + 0xa8) != 0) {
    **(int **)(param_1 + 0xa8) = **(int **)(param_1 + 0xa8) + -1;
    piVar1 = *(int **)(param_1 + 0xa8);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  if (*(int *)(param_1 + 0xac) != 0) {
    **(int **)(param_1 + 0xac) = **(int **)(param_1 + 0xac) + -1;
    piVar1 = *(int **)(param_1 + 0xac);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  if (*(int *)(param_1 + 0xb0) != 0) {
    **(int **)(param_1 + 0xb0) = **(int **)(param_1 + 0xb0) + -1;
    piVar1 = *(int **)(param_1 + 0xb0);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  if (*(int *)(param_1 + 0xb4) != 0) {
    **(int **)(param_1 + 0xb4) = **(int **)(param_1 + 0xb4) + -1;
    piVar1 = *(int **)(param_1 + 0xb4);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  FUN_007239c0(*(undefined4 *)(param_1 + 0x58));
  if (*(int *)(param_1 + 0x1a0) != 0) {
    **(int **)(param_1 + 0x1a0) = **(int **)(param_1 + 0x1a0) + -1;
    piVar1 = *(int **)(param_1 + 0x1a0);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  if (*(int *)(param_1 + 0x1a4) != 0) {
    **(int **)(param_1 + 0x1a4) = **(int **)(param_1 + 0x1a4) + -1;
    piVar1 = *(int **)(param_1 + 0x1a4);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  (**(code **)(*(int *)(param_1 + 4) + 0xa0))(param_1);
  return;
}

