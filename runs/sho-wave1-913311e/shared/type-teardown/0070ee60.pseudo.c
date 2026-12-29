
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_0070ee60(undefined4 param_1,int param_2,int param_3)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  
  if (_DAT_00a6d404 == 0) {
    _DAT_00a6d404 = FUN_006f1a70("__init__");
    if (_DAT_00a6d404 == 0) {
      return (int *)0x0;
    }
  }
  piVar1 = (int *)FUN_0070c7d0(param_1,0);
  if (piVar1 == (int *)0x0) {
    return (int *)0x0;
  }
  piVar2 = (int *)FUN_0070c960();
  if (piVar2 == (int *)0x0) {
    iVar3 = FUN_006e0fc0();
    if (iVar3 != 0) {
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
      return (int *)0x0;
    }
    if (((param_2 != 0) &&
        (((*(int *)(param_2 + 4) != 0xa16588 &&
          (iVar3 = FUN_006d5670(*(int *)(param_2 + 4),0xa16588), iVar3 == 0)) ||
         (iVar3 = FUN_006dfe20(param_2), iVar3 != 0)))) ||
       ((param_3 != 0 &&
        (((*(int *)(param_3 + 4) != 0xa1d1b8 &&
          (iVar3 = FUN_006d5670(*(int *)(param_3 + 4),0xa1d1b8), iVar3 == 0)) ||
         (iVar3 = FUN_006fcf20(param_3), iVar3 != 0)))))) {
      FUN_006e0f80(PTR_DAT_00a16b7c,"this constructor takes no arguments");
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
      return (int *)0x0;
    }
  }
  else {
    piVar4 = (int *)FUN_00707680(piVar2,param_2,param_3);
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
    if (piVar4 == (int *)0x0) {
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
      return (int *)0x0;
    }
    if (piVar4 != (int *)&DAT_00a163b8) {
      FUN_006e0f80(PTR_DAT_00a16b7c,"__init__() should return None");
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
      piVar1 = (int *)0x0;
    }
    *piVar4 = *piVar4 + -1;
    if (*piVar4 == 0) {
      (**(code **)(piVar4[1] + 0x18))(piVar4);
    }
  }
  return piVar1;
}

