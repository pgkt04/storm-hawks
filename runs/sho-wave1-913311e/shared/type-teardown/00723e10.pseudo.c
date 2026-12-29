
undefined4 FUN_00723e10(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined *puVar2;
  undefined4 uVar3;
  
  if (param_3 == 0) {
    if (param_2 == 0) {
      if (*(int *)(param_1 + 0xc) == 0) {
LAB_00723ea7:
        puVar2 = &UNK_008d0e38;
      }
      else {
        iVar1 = *(int *)(*(int *)(param_1 + 0xc) + 4);
        if (iVar1 != 0xa1b450) {
          iVar1 = FUN_006d5670(iVar1,0xa1b450);
          if (iVar1 == 0) goto LAB_00723ea7;
        }
        puVar2 = (undefined *)(*(int *)(param_1 + 0xc) + 0x14);
      }
      FUN_006e15d0(PTR_DAT_00a16b7c,
                   "descriptor \'%s\' for type \'%s\' needs either an object or a type",puVar2,
                   *(undefined4 *)(*(int *)(param_1 + 8) + 0xc));
      return 0;
    }
    param_3 = *(int *)(param_2 + 4);
  }
  if (*(int *)(param_3 + 4) != 0xa15380) {
    iVar1 = FUN_006d5670(*(int *)(param_3 + 4),0xa15380);
    if (iVar1 == 0) {
      if (*(int *)(param_1 + 0xc) == 0) {
LAB_00723ecc:
        puVar2 = &UNK_008d0e38;
      }
      else {
        iVar1 = *(int *)(*(int *)(param_1 + 0xc) + 4);
        if (iVar1 != 0xa1b450) {
          iVar1 = FUN_006d5670(iVar1,0xa1b450);
          if (iVar1 == 0) goto LAB_00723ecc;
        }
        puVar2 = (undefined *)(*(int *)(param_1 + 0xc) + 0x14);
      }
      FUN_006e15d0(PTR_DAT_00a16b7c,
                   "descriptor \'%s\' for type \'%s\' needs a type, not a \'%s\' as arg 2",puVar2,
                   *(undefined4 *)(*(int *)(param_1 + 8) + 0xc),
                   *(undefined4 *)(*(int *)(param_3 + 4) + 0xc));
      return 0;
    }
  }
  iVar1 = FUN_006d5670(param_3,*(undefined4 *)(param_1 + 8));
  if (iVar1 != 0) {
    uVar3 = FUN_006f94a0(*(undefined4 *)(param_1 + 0x10),param_3,0);
    return uVar3;
  }
  if (*(int *)(param_1 + 0xc) == 0) {
LAB_00723f38:
    puVar2 = &UNK_008d0e38;
  }
  else {
    iVar1 = *(int *)(*(int *)(param_1 + 0xc) + 4);
    if (iVar1 != 0xa1b450) {
      iVar1 = FUN_006d5670(iVar1,0xa1b450);
      if (iVar1 == 0) goto LAB_00723f38;
    }
    puVar2 = (undefined *)(*(int *)(param_1 + 0xc) + 0x14);
  }
  FUN_006e15d0(PTR_DAT_00a16b7c,"descriptor \'%s\' for type \'%s\' doesn\'t apply to type \'%s\'",
               puVar2,*(undefined4 *)(*(int *)(param_1 + 8) + 0xc),*(undefined4 *)(param_3 + 0xc));
  return 0;
}

