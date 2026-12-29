
int FUN_00717530(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined *puStack_8;
  undefined *puStack_4;
  
  puStack_8 = &DAT_00a163b8;
  puStack_4 = &DAT_00a163b8;
  iVar1 = FUN_006e7b00(param_2,param_3,"S|O:module.__init__",0xa21538,&puStack_8,&puStack_4);
  if (iVar1 == 0) {
    return -1;
  }
  iVar1 = *(int *)(param_1 + 8);
  if (iVar1 == 0) {
    iVar1 = FUN_006fdcc0();
    if (iVar1 == 0) {
      return -1;
    }
    *(int *)(param_1 + 8) = iVar1;
  }
  iVar2 = FUN_006fd8f0(iVar1,"__name__",puStack_8);
  if (iVar2 < 0) {
    return -1;
  }
  iVar1 = FUN_006fd8f0(iVar1,"__doc__",puStack_4);
  return (-1 < iVar1) - 1;
}

