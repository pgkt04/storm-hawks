
undefined4 FUN_00894770(void)

{
  int *piVar1;
  undefined4 *puStack_4;
  
  puStack_4 = (undefined4 *)0xa5aef9;
  FUN_00422a90(&puStack_4,"tracker/trace",&DAT_00a5aef8,2,
               "Enables debugging output statements for trackers.");
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  FUN_00422a90(&puStack_4,"tracker/blendNodes",&DAT_00a0fa74,2,
               "Enables blending for the trackers, when enabled, the trackers will blend smoothly between different directions."
              );
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  return 0xa5aef9;
}

