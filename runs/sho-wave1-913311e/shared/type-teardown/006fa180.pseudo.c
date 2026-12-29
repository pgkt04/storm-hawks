
undefined4 FUN_006fa180(undefined *param_1,undefined *param_2,undefined *param_3)

{
  undefined4 uVar1;
  
  if (((*(int *)(param_1 + 4) == 0xa1c8e8) || (*(int *)(param_1 + 4) == 0xa1c9a8)) &&
     (param_1 = *(undefined **)(param_1 + 8), param_1 == &DAT_00a163b8)) {
    FUN_006e0f80(PTR_DAT_00a18724,"weakly-referenced object no longer exists");
    return 0;
  }
  if (((*(int *)(param_2 + 4) == 0xa1c8e8) || (*(int *)(param_2 + 4) == 0xa1c9a8)) &&
     (param_2 = *(undefined **)(param_2 + 8), param_2 == &DAT_00a163b8)) {
    FUN_006e0f80(PTR_DAT_00a18724,"weakly-referenced object no longer exists");
    return 0;
  }
  if (((param_3 == (undefined *)0x0) ||
      ((*(int *)(param_3 + 4) != 0xa1c8e8 && (*(int *)(param_3 + 4) != 0xa1c9a8)))) ||
     (param_3 = *(undefined **)(param_3 + 8), param_3 != &DAT_00a163b8)) {
    uVar1 = FUN_00707680(param_1,param_2,param_3);
    return uVar1;
  }
  FUN_006e0f80(PTR_DAT_00a18724,"weakly-referenced object no longer exists");
  return 0;
}

