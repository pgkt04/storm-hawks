
int FUN_0072f650(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iStack_4;
  
  iStack_4 = 0;
  if (param_1 == param_2) {
    return 0;
  }
  iVar1 = FUN_00701820(*(undefined4 *)(param_1 + 8),*(undefined4 *)(param_2 + 8),&iStack_4);
  if (iVar1 < 0) {
    return -2;
  }
  iVar1 = iStack_4;
  if (iStack_4 == 0) {
    iVar1 = FUN_00701820(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_2 + 0xc),&iStack_4);
    if (iVar1 < 0) {
      return -2;
    }
    iVar1 = iStack_4;
    if (iStack_4 == 0) {
      iVar2 = FUN_00701820(*(undefined4 *)(param_1 + 0x10),*(undefined4 *)(param_2 + 0x10),&iStack_4
                          );
      iVar1 = -2;
      if (-1 < iVar2) {
        iVar1 = iStack_4;
      }
    }
  }
  return iVar1;
}

