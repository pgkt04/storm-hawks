
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a09b0(void)

{
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)*_DAT_00a66474;
  *_DAT_00a66474 = (int)_DAT_00a66474;
  _DAT_00a66474[1] = (int)_DAT_00a66474;
  _DAT_00a66478 = 0;
  if (piVar2 != _DAT_00a66474) {
    do {
      piVar1 = (int *)*piVar2;
      __3_YAXPAX_Z(piVar2);
      piVar2 = piVar1;
    } while (piVar1 != _DAT_00a66474);
  }
  __3_YAXPAX_Z(_DAT_00a66474);
  _DAT_00a66474 = (int *)0x0;
  return;
}

