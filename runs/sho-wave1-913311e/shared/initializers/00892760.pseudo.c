
void FUN_00892760(void)

{
  int *piVar1;
  undefined4 *puStack_4;
  
  FUN_00422a90(&puStack_4,"Render/backgroundVPMinZ",&DAT_00a0f2c0,2,
               "MinZ value in viewport for background rendering");
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  return;
}

