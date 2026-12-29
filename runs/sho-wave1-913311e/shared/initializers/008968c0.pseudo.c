
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008968c0(void)

{
  _DAT_00a62c5c = FUN_00811b80();
  *(undefined1 *)(_DAT_00a62c5c + 0x2d) = 1;
  *(int *)(_DAT_00a62c5c + 4) = _DAT_00a62c5c;
  *(int *)_DAT_00a62c5c = _DAT_00a62c5c;
  *(int *)(_DAT_00a62c5c + 8) = _DAT_00a62c5c;
  _DAT_00a62c60 = 0;
  FUN_00694c8c(FUN_008a0240);
  return;
}

