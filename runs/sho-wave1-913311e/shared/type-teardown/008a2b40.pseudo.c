
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a2b40(void)

{
  int *piVar1;
  
  if (_DAT_00a6ecc8 != (int *)0x0) {
    do {
      piVar1 = (int *)*_DAT_00a6ecc8;
      ___V_YAXPAX_Z(_DAT_00a6ecc8);
      _DAT_00a6ecc8 = piVar1;
    } while (piVar1 != (int *)0x0);
    _DAT_00a6ecc8 = (int *)0x0;
  }
  CloseHandle(_DAT_00a6ecd0);
  return;
}

