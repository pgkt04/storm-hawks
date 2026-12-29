
undefined4 FUN_00724160(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined4 uStack_4;
  
  iVar1 = func_0x007240a0(&uStack_4);
  if (iVar1 != 0) {
    return uStack_4;
  }
  iVar1 = *(int *)(param_1 + 0x10);
  if (*(int *)(iVar1 + 8) != 0) {
    uVar2 = (**(code **)(iVar1 + 8))(param_2,param_3,*(undefined4 *)(iVar1 + 0x10));
    return uVar2;
  }
  if (*(int *)(param_1 + 0xc) == 0) {
LAB_007241d0:
    puVar3 = &UNK_008d0e38;
  }
  else {
    iVar1 = *(int *)(*(int *)(param_1 + 0xc) + 4);
    if (iVar1 != 0xa1b450) {
      iVar1 = FUN_006d5670(iVar1,0xa1b450);
      if (iVar1 == 0) goto LAB_007241d0;
    }
    puVar3 = (undefined *)(*(int *)(param_1 + 0xc) + 0x14);
  }
  FUN_006e15d0(PTR_DAT_00a178f0,"attribute \'%.300s\' of \'%.100s\' objects is not writable",puVar3,
               *(undefined4 *)(*(int *)(param_1 + 8) + 0xc));
  return 0xffffffff;
}

