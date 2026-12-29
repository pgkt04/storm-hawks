
int FUN_006e0290(undefined4 *param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  piVar1 = (int *)((int)param_1 + 8);
  iVar5 = *piVar1 + -1;
  param_1 = (undefined4 *)((int)param_1 + 0xc);
  iVar3 = 0xf4243;
  uVar6 = 0x345678;
  if (-1 < iVar5) {
    iVar4 = *piVar1 + 0x14257 + iVar5;
    do {
      uVar2 = FUN_006de2e0(*param_1);
      param_1 = param_1 + 1;
      if (uVar2 == 0xffffffff) {
        return -1;
      }
      uVar6 = (uVar2 ^ uVar6) * iVar3;
      iVar3 = iVar3 + iVar4;
      iVar5 = iVar5 + -1;
      iVar4 = iVar4 + -2;
    } while (-1 < iVar5);
  }
  iVar3 = uVar6 + 0x17cfb;
  if (iVar3 == -1) {
    iVar3 = -2;
  }
  return iVar3;
}

