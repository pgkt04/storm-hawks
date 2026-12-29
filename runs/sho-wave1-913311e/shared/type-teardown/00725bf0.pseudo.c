
undefined4 FUN_00725bf0(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piStack_4;
  
  iVar1 = FUN_006e5ad0(param_2,"classmethod",1,1,&piStack_4);
  if (iVar1 != 0) {
    iVar1 = FUN_006e5c00("classmethod",param_3);
    if (iVar1 != 0) {
      iVar1 = FUN_006df870(piStack_4);
      if (iVar1 != 0) {
        *piStack_4 = *piStack_4 + 1;
        *(int **)(param_1 + 8) = piStack_4;
        return 0;
      }
      FUN_006e15d0(PTR_DAT_00a16b7c,"\'%s\' object is not callable",
                   *(undefined4 *)(piStack_4[1] + 0xc));
    }
  }
  return 0xffffffff;
}

