
void FUN_00723d50(int param_1)

{
  int iVar1;
  undefined *puVar2;
  
  if (*(int *)(param_1 + 0xc) == 0) {
LAB_00723d80:
    puVar2 = &UNK_008d0e38;
  }
  else {
    iVar1 = *(int *)(*(int *)(param_1 + 0xc) + 4);
    if (iVar1 != 0xa1b450) {
      iVar1 = FUN_006d5670(iVar1,0xa1b450);
      if (iVar1 == 0) goto LAB_00723d80;
    }
    puVar2 = (undefined *)(*(int *)(param_1 + 0xc) + 0x14);
  }
  FUN_006f2070("<slot wrapper \'%s\' of \'%s\' objects>",puVar2,
               *(undefined4 *)(*(int *)(param_1 + 8) + 0xc));
  return;
}

