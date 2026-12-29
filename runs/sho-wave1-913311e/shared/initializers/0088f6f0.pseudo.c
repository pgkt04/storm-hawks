
undefined4 FUN_0088f6f0(void)

{
  int *piVar1;
  undefined4 *puStack_4;
  
  puStack_4 = (undefined4 *)0xa55769;
  FUN_00422a90(&puStack_4,"debug/stand still",&DAT_00a55768,2,0);
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  FUN_00422a90(&puStack_4,"debug/reverse collision check",&DAT_00a0d278,2,0);
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  FUN_00422a90(&puStack_4,"debug/uphill slow down",&DAT_00a0d279,2,
               "Toggle whether or not player entities slow down as they move up hill.");
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  return 0xa55769;
}

