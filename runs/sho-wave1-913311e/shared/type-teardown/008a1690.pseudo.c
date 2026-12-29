
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a1690(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_00a67c58;
  if ((_DAT_00a67c58 != (undefined4 *)0x0) &&
     (_DAT_00a67c58[1] = _DAT_00a67c58[1] + -1, puVar1[1] == 0)) {
    (**(code **)*puVar1)(1);
  }
  _DAT_00a67c58 = (undefined4 *)0x0;
  return;
}

