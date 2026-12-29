
int * FUN_0070e110(int param_1,undefined4 param_2)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  int *piVar4;
  
  iVar1 = *(int *)(param_1 + 4);
  if ((*(uint *)(iVar1 + 0x54) & 0x100) != 0) {
    if (*(int *)(iVar1 + 0x84) == 0) {
      iVar3 = FUN_006da5c0(iVar1);
      if (iVar3 < 0) {
        return (int *)0x0;
      }
    }
    piVar4 = (int *)FUN_006d6060(iVar1,param_2);
    if (piVar4 != (int *)0x0) {
      if (((*(uint *)(piVar4[1] + 0x54) & 0x100) == 0) ||
         (pcVar2 = *(code **)(piVar4[1] + 0x88), pcVar2 == (code *)0x0)) {
        *piVar4 = *piVar4 + 1;
        return piVar4;
      }
      piVar4 = (int *)(*pcVar2)(piVar4,param_1,*(undefined4 *)(param_1 + 4));
      return piVar4;
    }
  }
  piVar4 = (int *)FUN_006de330(*(undefined4 *)(param_1 + 8),param_2);
  return piVar4;
}

