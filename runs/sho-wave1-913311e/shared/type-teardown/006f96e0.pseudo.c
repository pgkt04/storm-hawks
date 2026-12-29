
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f96e0(int param_1)

{
  int *piVar1;
  
  *(undefined4 *)(param_1 + -8) = 0xfffffffe;
  **(undefined4 **)(param_1 + -0xc) = *(undefined4 *)(param_1 + -0x10);
  *(undefined4 *)(*(int *)(param_1 + -0x10) + 4) = *(undefined4 *)(param_1 + -0xc);
  *(undefined4 *)(param_1 + -0x10) = 0;
  piVar1 = *(int **)(param_1 + 0xc);
  if (piVar1 != (int *)0x0) {
    *piVar1 = *piVar1 + -1;
    piVar1 = *(int **)(param_1 + 0xc);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  piVar1 = *(int **)(param_1 + 0x10);
  if (piVar1 == (int *)0x0) {
    *(int *)(param_1 + 0xc) = _DAT_00a6cbb0;
    _DAT_00a6cbb0 = param_1;
    return;
  }
  *piVar1 = *piVar1 + -1;
  piVar1 = *(int **)(param_1 + 0x10);
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
    *(int *)(param_1 + 0xc) = _DAT_00a6cbb0;
    _DAT_00a6cbb0 = param_1;
    return;
  }
  *(int *)(param_1 + 0xc) = _DAT_00a6cbb0;
  _DAT_00a6cbb0 = param_1;
  return;
}

