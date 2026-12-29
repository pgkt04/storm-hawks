
void FUN_00561110(int param_1)

{
  undefined4 *puVar1;
  
  if ((param_1 != 0) && (puVar1 = (undefined4 *)(param_1 + -4), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = &UNK_008bcfcc;
    FUN_00520c80();
    __3_YAXPAX_Z(puVar1);
  }
  return;
}

