
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_006d98f0(int *param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  if (((param_2 == (int *)0x0) || (param_2 == (int *)&DAT_00a163b8)) || (param_1[3] != 0)) {
    *param_1 = *param_1 + 1;
    return param_1;
  }
  if (param_1[1] != 0xa16208) {
    piVar2 = (int *)FUN_00703af0(param_1[1],param_1[2],param_2,0);
    return piVar2;
  }
  iVar3 = FUN_006d9800(param_1[2]);
  if (iVar3 != 0) {
    piVar2 = (int *)(*_DAT_00a162a4)(0xa16208,0,0);
    if (piVar2 != (int *)0x0) {
      *(int *)param_1[2] = *(int *)param_1[2] + 1;
      *param_2 = *param_2 + 1;
      iVar1 = param_1[2];
      piVar2[4] = iVar3;
      piVar2[3] = (int)param_2;
      piVar2[2] = iVar1;
      return piVar2;
    }
  }
  return (int *)0x0;
}

