
void FUN_0044d430(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 0) {
    FUN_00656d60("isVideoWindowed",0,0);
    return;
  }
  uVar2 = FUN_005a74f0();
  if (*(int *)(uVar2 + 0xa8) == 0) {
    FUN_00656bd0(uVar2 & 0xffffff00);
    return;
  }
  iVar1 = FUN_005a74f0();
  FUN_00656bd0(*(undefined1 *)(iVar1 + 0x6c));
  return;
}

