
int FUN_006f5130(int param_1,code *param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 8);
  do {
    iVar1 = iVar1 + -1;
    if (iVar1 < 0) {
      return 0;
    }
  } while ((*(int *)(*(int *)(param_1 + 0xc) + iVar1 * 4) == 0) ||
          (iVar2 = (*param_2)(*(undefined4 *)(*(int *)(param_1 + 0xc) + iVar1 * 4),param_3),
          iVar2 == 0));
  return iVar2;
}

