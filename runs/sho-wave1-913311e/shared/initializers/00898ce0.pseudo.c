
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00898ce0(void)

{
  _DAT_00a6b5a8 = (undefined4 *)__2_YAPAXI_Z(8);
  if (_DAT_00a6b5a8 == (undefined4 *)0x0) {
    _DAT_00a6b5a8 = (undefined4 *)0x0;
  }
  else {
    _DAT_00a6b5a8[1] = 0;
    *_DAT_00a6b5a8 = &UNK_008cd854;
  }
  if (_DAT_00a6b5a8 != (undefined4 *)0x0) {
    _DAT_00a6b5a8[1] = _DAT_00a6b5a8[1] + 1;
  }
  FUN_00694c8c(FUN_008a21b0);
  return;
}

