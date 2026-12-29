
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006ff3b0(int param_1)

{
  if (*(int *)(param_1 + 4) == 0xa1e4b8) {
    *(int *)(param_1 + 4) = _DAT_00a6cd30;
    _DAT_00a6cd30 = param_1;
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x006ff3d8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(param_1 + 4) + 0xa0))();
  return;
}

