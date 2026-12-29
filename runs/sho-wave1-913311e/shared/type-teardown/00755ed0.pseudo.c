
int FUN_00755ed0(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int *piStack_4;
  
  iVar1 = FUN_006e5ad0(param_2,"reversed",1,1,&piStack_4);
  if (iVar1 != 0) {
    iVar1 = FUN_006df7c0(piStack_4,"__reversed__");
    if (iVar1 != 0) {
      iVar1 = FUN_007038e0(piStack_4,"__reversed__",0);
      return iVar1;
    }
    iVar1 = FUN_00704700(piStack_4);
    if (iVar1 != 0) {
      iVar1 = FUN_00703120(piStack_4);
      if (iVar1 != -1) {
        iVar2 = (**(code **)(param_1 + 0x98))(param_1,0);
        if (iVar2 != 0) {
          *(int *)(iVar2 + 8) = iVar1 + -1;
          *piStack_4 = *piStack_4 + 1;
          *(int **)(iVar2 + 0xc) = piStack_4;
          return iVar2;
        }
      }
      return 0;
    }
    FUN_006e0f80(PTR_DAT_00a16b7c,"argument to reversed() must be a sequence");
  }
  return 0;
}

