
int * FUN_0070e7c0(int *param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  
  if (param_1[3] != 0) {
    *param_1 = *param_1 + 1;
    return param_1;
  }
  if ((param_1[4] != 0) && (param_3 != 0)) {
    iVar1 = FUN_00704020(param_3,param_1[4]);
    if (iVar1 < 0) {
      return (int *)0x0;
    }
    if (iVar1 == 0) {
      *param_1 = *param_1 + 1;
      return param_1;
    }
  }
  piVar2 = (int *)FUN_0070e000(param_1[2],param_2,param_3);
  return piVar2;
}

