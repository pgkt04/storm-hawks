
int FUN_00738460(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined *puVar2;
  int iStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0;
  puVar2 = &DAT_008a698f;
  iVar1 = FUN_006ded20(param_1);
  if (iVar1 == 0) {
    fprintf(param_2,&UNK_008dc508,*(undefined4 *)(*(int *)(param_1 + 4) + 0xc));
    iVar1 = FUN_00738310(&iStack_8);
    while (iVar1 != 0) {
      fputs(puVar2,param_2);
      puVar2 = &DAT_008aa2d0;
      iVar1 = FUN_006defc0(*(undefined4 *)(iStack_8 + 4),param_2,0);
      if (iVar1 != 0) {
        FUN_006dedc0(param_1);
        return -1;
      }
      iVar1 = FUN_00738310(&iStack_8);
    }
    fputs(&UNK_008dc504,param_2);
    FUN_006dedc0(param_1);
    iVar1 = 0;
  }
  else if (-1 < iVar1) {
    fprintf(param_2,&UNK_008dc510,*(undefined4 *)(*(int *)(param_1 + 4) + 0xc));
    return 0;
  }
  return iVar1;
}

