
void FUN_0044c570(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 0) {
    FUN_00656d60("connectedEntity",0,0);
    return;
  }
  uVar2 = 0;
  iVar1 = FUN_0044a970();
  if (*(int *)(iVar1 + 4) != 0) {
    iVar1 = FUN_0044a970();
    uVar2 = *(undefined4 *)(*(int *)(iVar1 + 4) + 0xcc);
  }
  FUN_0044a970(uVar2,0);
  uVar2 = FUN_004444e0();
  func_0x00496d70(uVar2);
  return;
}

