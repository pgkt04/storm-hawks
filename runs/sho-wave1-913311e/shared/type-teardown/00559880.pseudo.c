
void FUN_00559880(int param_1)

{
  undefined4 *puVar1;
  
  if ((param_1 != 0) && (puVar1 = (undefined4 *)(param_1 + -4), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = &UNK_008bc9c8;
    FUN_00560ee0();
    _aligned_free(puVar1);
  }
  return;
}

