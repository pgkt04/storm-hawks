
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00898d20(void)

{
  _DAT_00a6b5ac = (undefined4 *)__2_YAPAXI_Z(0x18);
  if (_DAT_00a6b5ac == (undefined4 *)0x0) {
    _DAT_00a6b5ac = (undefined4 *)0x0;
  }
  else {
    _DAT_00a6b5ac[1] = 0;
    *_DAT_00a6b5ac = &UNK_008cd848;
  }
  if (_DAT_00a6b5ac != (undefined4 *)0x0) {
    _DAT_00a6b5ac[1] = _DAT_00a6b5ac[1] + 1;
  }
  FUN_00694c8c(FUN_008a21e0);
  return;
}

