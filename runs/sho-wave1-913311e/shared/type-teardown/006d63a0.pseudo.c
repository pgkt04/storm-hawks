
undefined4 FUN_006d63a0(int param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(code **)(param_1 + 0x94) == FUN_005360d0) {
    if (*(int *)(param_2 + 8) != 0) {
LAB_006d63ed:
      FUN_006e0f80(PTR_DAT_00a16b7c,"default __new__ takes no parameters");
      return 0;
    }
    if (param_3 != 0) {
      if (*(int *)(param_3 + 4) != 0xa1d1b8) {
        iVar1 = FUN_006d5670(*(int *)(param_3 + 4),0xa1d1b8);
        if (iVar1 == 0) goto LAB_006d6406;
      }
      iVar1 = FUN_006fcf20(param_3);
      if (iVar1 != 0) goto LAB_006d63ed;
    }
  }
LAB_006d6406:
  uVar2 = (**(code **)(param_1 + 0x98))(param_1,0);
  return uVar2;
}

