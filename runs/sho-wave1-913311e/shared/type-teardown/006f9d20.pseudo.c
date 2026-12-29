
int FUN_006f9d20(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x10);
  if (iVar1 == -1) {
    if (*(undefined **)(param_1 + 8) == &DAT_00a163b8) {
      FUN_006e0f80(PTR_DAT_00a16b7c,"weak object has gone away");
      return -1;
    }
    iVar1 = FUN_006de2e0(*(undefined **)(param_1 + 8));
    *(int *)(param_1 + 0x10) = iVar1;
  }
  return iVar1;
}

