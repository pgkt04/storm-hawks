
undefined4 FUN_008974a0(void)

{
  int *piVar1;
  undefined4 *puStack_4;
  
  puStack_4 = (undefined4 *)0xa67b62;
  FUN_00422a90(&puStack_4,"version/major",&DAT_00a11688,1,0);
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  FUN_00422a90(&puStack_4,"version/minor",&DAT_00a1168c,1,0);
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  FUN_00422a90(&puStack_4,"version/patch",&DAT_00a67b60,1,0);
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  FUN_00422a90(&puStack_4,"version/reserved",&DAT_00a11690,1,0);
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  FUN_00422a90(&puStack_4,"version/string",0xa67b64,1,0);
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  func_0x0061fcd0();
  return 0xa67b62;
}

