
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00717840(undefined4 *param_1)

{
  int *piVar1;
  
  if ((param_1[1] != 0xa23b20) || (0x3ff < _DAT_00a6d7ac)) {
    free(param_1[3]);
    piVar1 = (int *)param_1[5];
    if (piVar1 != (int *)0x0) {
      *piVar1 = *piVar1 + -1;
      piVar1 = (int *)param_1[5];
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
    }
    (**(code **)(param_1[1] + 0xa0))(param_1);
    return;
  }
  if (8 < (int)param_1[2]) {
    free(param_1[3]);
    param_1[3] = 0;
    param_1[2] = 0;
  }
  piVar1 = (int *)param_1[5];
  if (piVar1 != (int *)0x0) {
    *piVar1 = *piVar1 + -1;
    piVar1 = (int *)param_1[5];
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    param_1[5] = 0;
  }
  _DAT_00a6d7ac = _DAT_00a6d7ac + 1;
  *param_1 = _DAT_00a6dbb0;
  _DAT_00a6dbb0 = param_1;
  return;
}

