
undefined4 FUN_006f47c0(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(int *)(param_2 + 4) != 0xa1b538) {
    iVar1 = FUN_006d5670(*(int *)(param_2 + 4),0xa1b538);
    if (iVar1 == 0) {
      FUN_006e0f80(PTR_DAT_00a16b7c,"expected a sortwrapperobject");
      return 0;
    }
  }
  uVar2 = FUN_006df4c0(*(undefined4 *)(param_1 + 8),*(undefined4 *)(param_2 + 8),param_3);
  return uVar2;
}

