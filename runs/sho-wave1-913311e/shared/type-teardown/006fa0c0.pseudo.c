
undefined4 FUN_006fa0c0(undefined *param_1,undefined *param_2)

{
  int iVar1;
  int iVar2;
  code *pcVar3;
  undefined4 uVar4;
  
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
  iVar1 = *(int *)(param_1 + 4);
  if ((*(int *)(param_2 + 4) != 0xa1b450) &&
     (iVar2 = FUN_006d5670(*(int *)(param_2 + 4),0xa1b450), iVar2 == 0)) {
    if ((*(int *)(param_2 + 4) != 0xa23b20) &&
       (iVar2 = FUN_006d5670(*(int *)(param_2 + 4),0xa23b20), iVar2 == 0)) {
      FUN_006e15d0(PTR_DAT_00a16b7c,"attribute name must be string, not \'%.200s\'",
                   *(undefined4 *)(*(int *)(param_2 + 4) + 0xc));
      return 0;
    }
    param_2 = (undefined *)FUN_0071fc50(param_2,0);
    if (param_2 == (undefined *)0x0) {
      return 0;
    }
  }
  pcVar3 = *(code **)(iVar1 + 0x48);
  if (pcVar3 == (code *)0x0) {
    pcVar3 = *(code **)(iVar1 + 0x20);
    param_2 = param_2 + 0x14;
    if (pcVar3 == (code *)0x0) {
      FUN_006e15d0(PTR_DAT_00a178f0,"\'%.50s\' object has no attribute \'%.400s\'",
                   *(undefined4 *)(iVar1 + 0xc),param_2);
      return 0;
    }
  }
  uVar4 = (*pcVar3)(param_1,param_2);
  return uVar4;
}

