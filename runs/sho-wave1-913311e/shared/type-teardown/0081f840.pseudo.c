
void FUN_0081f840(int param_1)

{
  undefined4 *puVar1;
  
  if ((param_1 != 0) && (puVar1 = (undefined4 *)(param_1 + -4), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = &UNK_00992a90;
    FUN_00520c80();
    _aligned_free(puVar1);
  }
  return;
}

