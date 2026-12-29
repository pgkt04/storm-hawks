
void FUN_00466f80(int param_1)

{
  undefined4 *puVar1;
  
  if ((param_1 != 0) && (puVar1 = (undefined4 *)(param_1 + -4), puVar1 != (undefined4 *)0x0)) {
    *puVar1 = &UNK_008af190;
    *(undefined **)(param_1 + 0x38) = &UNK_008ac480;
    if (*(int *)(param_1 + 0xc) != 0) {
      __3_YAXPAX_Z(*(int *)(param_1 + 0xc));
    }
    *(undefined4 *)(param_1 + 0xc) = 0;
    *(undefined4 *)(param_1 + 0x10) = 0;
    *(undefined4 *)(param_1 + 0x14) = 0;
    FUN_00520c80();
    __3_YAXPAX_Z(puVar1);
  }
  return;
}

