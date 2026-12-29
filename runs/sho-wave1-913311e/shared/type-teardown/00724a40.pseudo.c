
undefined4 FUN_00724a40(int param_1,undefined4 param_2,int param_3)

{
  code *pcVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)(param_1 + 8) + 0x10);
  uVar2 = *(undefined4 *)(param_1 + 0xc);
  pcVar1 = *(code **)(iVar3 + 0xc);
  if ((*(byte *)(iVar3 + 0x14) & 1) != 0) {
    uVar2 = (*pcVar1)(uVar2,param_2,*(undefined4 *)(*(int *)(param_1 + 8) + 0x14),param_3);
    return uVar2;
  }
  if (param_3 != 0) {
    if (*(int *)(param_3 + 4) != 0xa1d1b8) {
      iVar3 = FUN_006d5670(*(int *)(param_3 + 4),0xa1d1b8);
      if (iVar3 == 0) goto LAB_00724aa6;
    }
    iVar3 = FUN_006fcf20(param_3);
    if (iVar3 != 0) {
LAB_00724aa6:
      FUN_006e15d0(PTR_DAT_00a16b7c,"wrapper %s doesn\'t take keyword arguments",
                   **(undefined4 **)(*(int *)(param_1 + 8) + 0x10));
      return 0;
    }
  }
  uVar2 = (*pcVar1)(uVar2,param_2,*(undefined4 *)(*(int *)(param_1 + 8) + 0x14));
  return uVar2;
}

