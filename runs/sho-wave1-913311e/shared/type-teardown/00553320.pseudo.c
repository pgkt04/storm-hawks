
void FUN_00553320(int param_1)

{
  undefined4 *puVar1;
  
  if ((param_1 != 0) && (puVar1 = (undefined4 *)(param_1 + -4), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = &UNK_008bc508;
    FUN_00520c80();
    __3_YAXPAX_Z(puVar1);
  }
  return;
}

