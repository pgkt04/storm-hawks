
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_006fd350(int param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  
  if (*(int *)(param_1 + 4) != 0xa1d1b8) {
    iVar1 = FUN_006d5670(*(int *)(param_1 + 4),0xa1d1b8);
    if (iVar1 == 0) goto LAB_006fd393;
  }
  if (*(int *)(param_2 + 4) != 0xa1d1b8) {
    iVar1 = FUN_006d5670(*(int *)(param_2 + 4),0xa1d1b8);
    if (iVar1 == 0) goto LAB_006fd393;
  }
  if ((param_3 == 2) || (param_3 == 3)) {
    uVar2 = func_0x006fd270(param_1,param_2);
    if ((int)uVar2 < 0) {
      return (int *)0x0;
    }
    piVar3 = (int *)&DAT_00a191e4;
    if (uVar2 != (param_3 == 2)) {
      piVar3 = (int *)&DAT_00a191d8;
    }
    *piVar3 = *piVar3 + 1;
    return piVar3;
  }
LAB_006fd393:
  _DAT_00a16480 = _DAT_00a16480 + 1;
  return (int *)&DAT_00a16480;
}

