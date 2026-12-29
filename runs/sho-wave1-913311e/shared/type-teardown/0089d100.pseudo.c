
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089d100(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = _DAT_00a54238;
  if (_DAT_00a54238 == (undefined4 *)0x0) {
    _DAT_00a54238 = (undefined4 *)0x0;
    return;
  }
  iVar2 = FUN_00401ae0();
  if ((iVar2 == 1) && (puVar1 != (undefined4 *)0x0)) {
    (**(code **)*puVar1)(1);
  }
  _DAT_00a54238 = (undefined4 *)0x0;
  return;
}

