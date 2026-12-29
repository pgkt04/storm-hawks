
void FUN_0044d3e0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 0) {
    FUN_00656d60("videoModeIndex",0,0);
    return;
  }
  iVar1 = FUN_005a74f0();
  if (*(int *)(iVar1 + 0xa8) == 0) {
    thunk_FUN_007050a0(0);
    return;
  }
  iVar1 = FUN_005a74f0();
  thunk_FUN_007050a0(*(undefined4 *)(iVar1 + 0x7c));
  return;
}

