
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0070dec0(int param_1,int param_2)

{
  undefined *puVar1;
  
  if (*(int *)(param_1 + 4) == 0xa1eb98) {
    puVar1 = (undefined *)func_0x0070dde0(param_2);
    if (puVar1 != &DAT_00a16480) {
      return puVar1;
    }
    _DAT_00a16480 = _DAT_00a16480 + -1;
    if (_DAT_00a16480 == 0) {
      (**(code **)(iRam00a16484 + 0x18))(&DAT_00a16480);
    }
  }
  if (*(int *)(param_2 + 4) == 0xa1eb98) {
    puVar1 = (undefined *)func_0x0070dde0(param_1);
    if (puVar1 != &DAT_00a16480) {
      return puVar1;
    }
    _DAT_00a16480 = _DAT_00a16480 + -1;
    if (_DAT_00a16480 == 0) {
      (**(code **)(iRam00a16484 + 0x18))(&DAT_00a16480);
    }
  }
  _DAT_00a16480 = _DAT_00a16480 + 1;
  return &DAT_00a16480;
}

