
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a02b0(void)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)*_DAT_00a6322c;
  *_DAT_00a6322c = (int)_DAT_00a6322c;
  _DAT_00a6322c[1] = (int)_DAT_00a6322c;
  _DAT_00a63230 = 0;
  if (piVar2 != _DAT_00a6322c) {
    do {
      piVar1 = (int *)*piVar2;
      __3_YAXPAX_Z(piVar2);
      piVar2 = piVar1;
    } while (piVar1 != _DAT_00a6322c);
  }
  __3_YAXPAX_Z(_DAT_00a6322c);
  _DAT_00a6322c = (int *)0x0;
  return;
}

