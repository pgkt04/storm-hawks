
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089ea40(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = _DAT_00a59220;
  if (_DAT_00a59220 == (undefined4 *)0x0) {
    _DAT_00a59220 = (undefined4 *)0x0;
    return;
  }
  iVar2 = FUN_00401ae0();
  if ((iVar2 == 1) && (puVar1 != (undefined4 *)0x0)) {
    (**(code **)*puVar1)(1);
  }
  _DAT_00a59220 = (undefined4 *)0x0;
  return;
}

