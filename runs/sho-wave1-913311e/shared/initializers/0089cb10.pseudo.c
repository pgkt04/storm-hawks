
void FUN_0089cb10(void)

{
  int *piVar1;
  undefined4 *puStack_4;
  
  FUN_00422a90(&puStack_4,"debug/collision",&DAT_00a74a90,2,0);
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  return;
}

