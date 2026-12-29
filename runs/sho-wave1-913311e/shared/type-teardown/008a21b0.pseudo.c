
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a21b0(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_00a6b5a8;
  if ((_DAT_00a6b5a8 != (undefined4 *)0x0) &&
     (_DAT_00a6b5a8[1] = _DAT_00a6b5a8[1] + -1, puVar1[1] == 0)) {
    (**(code **)*puVar1)(1);
  }
  _DAT_00a6b5a8 = (undefined4 *)0x0;
  return;
}

