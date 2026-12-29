
int FUN_0070f250(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = func_0x0070f180(param_1,param_2);
  if ((iVar2 != 0) || (iVar1 = *(int *)(*(int *)(param_1 + 8) + 0x14), iVar1 == 0)) {
    return iVar2;
  }
  iVar2 = FUN_006e1110(PTR_DAT_00a178f0);
  if (iVar2 != 0) {
    FUN_006e1160();
    piVar3 = (int *)FUN_006dff80(2,param_1,param_2);
    if (piVar3 != (int *)0x0) {
      iVar2 = FUN_00707680(iVar1,piVar3,0);
      *piVar3 = *piVar3 + -1;
      if (*piVar3 == 0) {
        (**(code **)(piVar3[1] + 0x18))(piVar3);
        return iVar2;
      }
      return iVar2;
    }
  }
  return 0;
}

