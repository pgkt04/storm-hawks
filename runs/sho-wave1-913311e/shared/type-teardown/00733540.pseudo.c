
int FUN_00733540(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_006df620(*(undefined8 *)(param_1 + 8));
  if (iVar1 != -1) {
    iVar2 = FUN_006df620(*(undefined8 *)(param_1 + 0x10));
    if (iVar2 != -1) {
      iVar1 = iVar2 * 0xf4243 + iVar1;
      if (iVar1 == -1) {
        iVar1 = -2;
      }
      return iVar1;
    }
  }
  return -1;
}

