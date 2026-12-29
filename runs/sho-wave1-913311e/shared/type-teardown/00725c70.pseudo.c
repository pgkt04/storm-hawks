
void FUN_00725c70(int param_1)

{
  int *piVar1;
  
  *(undefined4 *)(param_1 + -8) = 0xfffffffe;
  **(undefined4 **)(param_1 + -0xc) = *(undefined4 *)(param_1 + -0x10);
  *(undefined4 *)(*(int *)(param_1 + -0x10) + 4) = *(undefined4 *)(param_1 + -0xc);
  *(undefined4 *)(param_1 + -0x10) = 0;
  if (*(int *)(param_1 + 8) != 0) {
    **(int **)(param_1 + 8) = **(int **)(param_1 + 8) + -1;
    piVar1 = *(int **)(param_1 + 8);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  (**(code **)(*(int *)(param_1 + 4) + 0xa0))(param_1);
  return;
}

