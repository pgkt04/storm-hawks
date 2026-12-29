
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00705150(int param_1)

{
  if (*(int *)(param_1 + 4) == 0xa1e7e8) {
    *(int *)(param_1 + 4) = _DAT_00a6d15c;
    _DAT_00a6d15c = param_1;
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00705178. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(int *)(param_1 + 4) + 0xa0))();
  return;
}

