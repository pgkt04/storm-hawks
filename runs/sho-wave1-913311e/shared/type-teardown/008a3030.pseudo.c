
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a3030(void)

{
  undefined4 *puVar1;
  
  puVar1 = _DAT_00a7008c;
  if ((_DAT_00a7008c != (undefined4 *)0x0) &&
     (_DAT_00a7008c[1] = _DAT_00a7008c[1] + -1, puVar1[1] == 0)) {
    (**(code **)*puVar1)(1);
  }
  _DAT_00a7008c = (undefined4 *)0x0;
  return;
}

