
int FUN_006f9cc0(int param_1,code *param_2,undefined4 param_3)

{
  int iVar1;
  
  if ((*(int *)(param_1 + 0xc) == 0) ||
     (iVar1 = (*param_2)(*(int *)(param_1 + 0xc),param_3), iVar1 == 0)) {
    return 0;
  }
  return iVar1;
}

