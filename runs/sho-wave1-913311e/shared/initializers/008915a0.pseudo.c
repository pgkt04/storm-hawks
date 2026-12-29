
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008915a0(void)

{
  _DAT_00a569bc = FUN_00811b80();
  *(undefined1 *)(_DAT_00a569bc + 0x2d) = 1;
  *(int *)(_DAT_00a569bc + 4) = _DAT_00a569bc;
  *(int *)_DAT_00a569bc = _DAT_00a569bc;
  *(int *)(_DAT_00a569bc + 8) = _DAT_00a569bc;
  _DAT_00a569c0 = 0;
  FUN_00694c8c(FUN_0089e020);
  return;
}

