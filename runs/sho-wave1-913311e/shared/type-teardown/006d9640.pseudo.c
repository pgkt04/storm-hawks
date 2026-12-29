
void FUN_006d9640(int param_1)

{
  int iVar1;
  undefined *puVar2;
  
  iVar1 = *(int *)(param_1 + 8);
  if (*(int *)(param_1 + 0x10) != 0) {
    if (iVar1 == 0) {
      puVar2 = &UNK_008a7d24;
    }
    else {
      puVar2 = *(undefined **)(iVar1 + 0xc);
    }
    FUN_006f2070("<super: <class \'%s\'>, <%s object>>",puVar2,
                 *(undefined4 *)(*(int *)(param_1 + 0x10) + 0xc));
    return;
  }
  if (iVar1 == 0) {
    FUN_006f2070("<super: <class \'%s\'>, NULL>",&UNK_008a7d24);
    return;
  }
  FUN_006f2070("<super: <class \'%s\'>, NULL>",*(undefined4 *)(iVar1 + 0xc));
  return;
}

