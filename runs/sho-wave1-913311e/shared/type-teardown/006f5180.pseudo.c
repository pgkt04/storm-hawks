
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_006f5180(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  bool bVar4;
  
  if (((*(int *)(param_1 + 4) != 0xa1baf0) &&
      (iVar1 = FUN_006d5670(*(int *)(param_1 + 4),0xa1baf0), iVar1 == 0)) ||
     ((*(int *)(param_2 + 4) != 0xa1baf0 &&
      (iVar1 = FUN_006d5670(*(int *)(param_2 + 4),0xa1baf0), iVar1 == 0)))) {
    _DAT_00a16480 = _DAT_00a16480 + 1;
    return (int *)&DAT_00a16480;
  }
  if (*(int *)(param_1 + 8) != *(int *)(param_2 + 8)) {
    if (param_3 == 2) {
      _DAT_00a191d8 = _DAT_00a191d8 + 1;
      return (int *)&DAT_00a191d8;
    }
    if (param_3 == 3) {
      _DAT_00a191e4 = _DAT_00a191e4 + 1;
      return (int *)&DAT_00a191e4;
    }
  }
  iVar1 = 0;
  if (0 < *(int *)(param_1 + 8)) {
    while (iVar1 < *(int *)(param_2 + 8)) {
      iVar2 = FUN_006df5a0(*(undefined4 *)(*(int *)(param_1 + 0xc) + iVar1 * 4),
                           *(undefined4 *)(*(int *)(param_2 + 0xc) + iVar1 * 4),2);
      if (iVar2 < 0) {
        return (int *)0x0;
      }
      if ((iVar2 == 0) || (iVar1 = iVar1 + 1, *(int *)(param_1 + 8) <= iVar1)) break;
    }
  }
  iVar2 = *(int *)(param_1 + 8);
  if ((iVar2 <= iVar1) || (*(int *)(param_2 + 8) <= iVar1)) {
    iVar1 = *(int *)(param_2 + 8);
    switch(param_3) {
    case 0:
      bVar4 = iVar2 < iVar1;
      break;
    case 1:
      bVar4 = iVar2 <= iVar1;
      break;
    case 2:
      bVar4 = iVar2 == iVar1;
      break;
    case 3:
      bVar4 = iVar2 != iVar1;
      break;
    case 4:
      bVar4 = iVar1 < iVar2;
      break;
    case 5:
      bVar4 = iVar1 <= iVar2;
      break;
    default:
      return (int *)0x0;
    }
    piVar3 = (int *)&DAT_00a191e4;
    if (!bVar4) {
      piVar3 = (int *)&DAT_00a191d8;
    }
    *piVar3 = *piVar3 + 1;
    return piVar3;
  }
  if (param_3 == 2) {
    _DAT_00a191d8 = _DAT_00a191d8 + 1;
    return (int *)&DAT_00a191d8;
  }
  if (param_3 == 3) {
    _DAT_00a191e4 = _DAT_00a191e4 + 1;
    return (int *)&DAT_00a191e4;
  }
  piVar3 = (int *)FUN_006df4c0(*(undefined4 *)(*(int *)(param_1 + 0xc) + iVar1 * 4),
                               *(undefined4 *)(*(int *)(param_2 + 0xc) + iVar1 * 4),param_3);
  return piVar3;
}

