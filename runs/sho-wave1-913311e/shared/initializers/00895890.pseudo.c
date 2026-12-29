
void FUN_00895890(void)

{
  int *piVar1;
  undefined4 *puStack_4;
  
  FUN_00422a90(&puStack_4,"Render/clipOutsideToPortal",&DAT_00a5be5d,2,
               "Clip outdoor chunks to indoor portals");
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  return;
}

