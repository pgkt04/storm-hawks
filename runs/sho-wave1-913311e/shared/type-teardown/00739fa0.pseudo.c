
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_00739fa0(int param_1,int param_2,int param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined *puVar4;
  
  iVar1 = *(int *)(param_2 + 4);
  if ((((iVar1 == 0xa2b490) || (iVar1 == 0xa2b6f8)) ||
      (iVar1 = FUN_006d5670(iVar1,0xa2b490), iVar1 != 0)) ||
     (iVar1 = FUN_006d5670(*(undefined4 *)(param_2 + 4),0xa2b6f8), iVar1 != 0)) {
    switch(param_3) {
    case 0:
      if (*(int *)(param_1 + 0xc) < *(int *)(param_2 + 0xc)) {
        puVar4 = (undefined *)func_0x00739de0(param_1,param_2);
        return puVar4;
      }
      break;
    case 1:
      puVar4 = (undefined *)func_0x00739de0(param_1,param_2);
      return puVar4;
    case 2:
      if ((*(int *)(param_1 + 0xc) == *(int *)(param_2 + 0xc)) &&
         (((*(int *)(param_1 + 0x5c) == -1 || (*(int *)(param_2 + 0x5c) == -1)) ||
          (*(int *)(param_1 + 0x5c) == *(int *)(param_2 + 0x5c))))) {
        puVar4 = (undefined *)func_0x00739de0(param_1,param_2);
        return puVar4;
      }
      break;
    case 3:
      piVar2 = (int *)FUN_00739fa0(param_1,param_2,2);
      if (piVar2 == (int *)0x0) {
        return (undefined *)0x0;
      }
      uVar3 = func_0x006deb00(piVar2);
      puVar4 = (undefined *)FUN_006e5360(uVar3);
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        (**(code **)(piVar2[1] + 0x18))(piVar2);
      }
      return puVar4;
    case 4:
      if (*(int *)(param_2 + 0xc) < *(int *)(param_1 + 0xc)) {
        puVar4 = (undefined *)func_0x00739f10(param_1,param_2);
        return puVar4;
      }
      break;
    case 5:
      puVar4 = (undefined *)func_0x00739f10(param_1,param_2);
      return puVar4;
    default:
      _DAT_00a16480 = _DAT_00a16480 + 1;
      return &DAT_00a16480;
    }
  }
  else if (param_3 != 2) {
    if (param_3 == 3) {
      _DAT_00a191e4 = _DAT_00a191e4 + 1;
      return &DAT_00a191e4;
    }
    FUN_006e0f80(PTR_DAT_00a16b7c,"can only compare to a set");
    return (undefined *)0x0;
  }
  _DAT_00a191d8 = _DAT_00a191d8 + 1;
  return &DAT_00a191d8;
}

