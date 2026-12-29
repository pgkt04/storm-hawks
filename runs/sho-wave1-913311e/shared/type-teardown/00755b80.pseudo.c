
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00755b80(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = *(int *)(param_1 + 8);
  if (*(int *)(param_1 + 0x14) <= iVar1) {
    return (int *)0x0;
  }
  iVar3 = *(int *)(param_1 + 0x10) * iVar1 + *(int *)(param_1 + 0xc);
  *(int *)(param_1 + 8) = iVar1 + 1;
  if (iVar3 + 5U < 0x106) {
    piVar2 = *(int **)(iVar3 * 4 + 0xa6cd54);
    *piVar2 = *piVar2 + 1;
    return piVar2;
  }
  piVar2 = _DAT_00a6d15c;
  if (_DAT_00a6d15c == (int *)0x0) {
    piVar2 = (int *)FUN_00705050();
    _DAT_00a6d15c = piVar2;
    if (piVar2 == (int *)0x0) {
      return (int *)0x0;
    }
  }
  _DAT_00a6d15c = (int *)piVar2[1];
  piVar2[2] = iVar3;
  piVar2[1] = 0xa1e7e8;
  *piVar2 = 1;
  return piVar2;
}

