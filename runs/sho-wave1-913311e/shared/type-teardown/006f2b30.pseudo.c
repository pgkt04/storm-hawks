
int FUN_006f2b30(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = FUN_006ded20(param_1);
  if (iVar1 == 0) {
    fprintf(param_2,&UNK_008c7fc0);
    iVar1 = 0;
    if (0 < *(int *)(param_1 + 8)) {
      do {
        if (0 < iVar1) {
          fprintf(param_2,&DAT_008aa2d0);
        }
        iVar2 = FUN_006defc0(*(undefined4 *)(*(int *)(param_1 + 0xc) + iVar1 * 4),param_2,0);
        if (iVar2 != 0) {
          FUN_006dedc0(param_1);
          return -1;
        }
        iVar1 = iVar1 + 1;
      } while (iVar1 < *(int *)(param_1 + 8));
    }
    fprintf(param_2,&UNK_008aa2c8);
    FUN_006dedc0(param_1);
    iVar1 = 0;
  }
  else if (-1 < iVar1) {
    fprintf(param_2,&UNK_008ccd30);
    return 0;
  }
  return iVar1;
}

