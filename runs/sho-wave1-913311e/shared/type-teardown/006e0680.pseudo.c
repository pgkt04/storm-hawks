
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_006e0680(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 *puVar5;
  int iVar6;
  bool bVar7;
  
  if (((*(int *)(param_1 + 4) != 0xa16588) &&
      (iVar2 = FUN_006d5670(*(int *)(param_1 + 4),0xa16588), iVar2 == 0)) ||
     ((*(int *)(param_2 + 4) != 0xa16588 &&
      (iVar2 = FUN_006d5670(*(int *)(param_2 + 4),0xa16588), iVar2 == 0)))) {
    _DAT_00a16480 = _DAT_00a16480 + 1;
    return (int *)&DAT_00a16480;
  }
  iVar2 = *(int *)(param_2 + 8);
  iVar1 = *(int *)(param_1 + 8);
  iVar6 = 0;
  if (0 < iVar1) {
    puVar5 = (undefined4 *)(param_1 + 0xc);
    do {
      if (iVar2 <= iVar6) {
LAB_006e0733:
        if ((iVar6 < iVar1) && (iVar6 < iVar2)) {
          if (param_3 == 2) {
            _DAT_00a191d8 = _DAT_00a191d8 + 1;
            return (int *)&DAT_00a191d8;
          }
          if (param_3 == 3) {
            _DAT_00a191e4 = _DAT_00a191e4 + 1;
            return (int *)&DAT_00a191e4;
          }
          piVar4 = (int *)FUN_006df4c0(*(undefined4 *)(param_1 + 0xc + iVar6 * 4),
                                       *(undefined4 *)(param_2 + 0xc + iVar6 * 4),param_3);
          return piVar4;
        }
        break;
      }
      iVar3 = FUN_006df5a0(*puVar5,*(undefined4 *)((param_2 - param_1) + (int)puVar5),2);
      if (iVar3 < 0) {
        return (int *)0x0;
      }
      if (iVar3 == 0) goto LAB_006e0733;
      iVar6 = iVar6 + 1;
      puVar5 = puVar5 + 1;
    } while (iVar6 < iVar1);
  }
  switch(param_3) {
  case 0:
    bVar7 = iVar1 < iVar2;
    break;
  case 1:
    bVar7 = iVar1 <= iVar2;
    break;
  case 2:
    bVar7 = iVar1 == iVar2;
    break;
  case 3:
    bVar7 = iVar1 != iVar2;
    break;
  case 4:
    bVar7 = iVar2 < iVar1;
    break;
  case 5:
    bVar7 = iVar2 <= iVar1;
    break;
  default:
    return (int *)0x0;
  }
  piVar4 = (int *)&DAT_00a191e4;
  if (!bVar7) {
    piVar4 = (int *)&DAT_00a191d8;
  }
  *piVar4 = *piVar4 + 1;
  return piVar4;
}

