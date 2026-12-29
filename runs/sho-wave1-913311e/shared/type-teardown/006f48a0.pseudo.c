
undefined4 FUN_006f48a0(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iStack_8;
  int iStack_4;
  
  iVar1 = FUN_006e5ad0(param_2,&DAT_008a698f,2,2,&iStack_4,&iStack_8);
  if (iVar1 == 0) {
    return 0;
  }
  if (((*(int *)(iStack_4 + 4) == 0xa1b538) ||
      (iVar1 = FUN_006d5670(*(undefined4 *)(iStack_4 + 4),0xa1b538), iVar1 != 0)) &&
     ((*(int *)(iStack_8 + 4) == 0xa1b538 ||
      (iVar1 = FUN_006d5670(*(undefined4 *)(iStack_8 + 4),0xa1b538), iVar1 != 0)))) {
    uVar2 = FUN_00703af0(*(undefined4 *)(param_1 + 8),*(undefined4 *)(iStack_4 + 8),
                         *(undefined4 *)(iStack_8 + 8),0);
    return uVar2;
  }
  FUN_006e0f80(PTR_DAT_00a16b7c,"expected a sortwrapperobject");
  return 0;
}

