
undefined4 FUN_0073a540(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iStack_4;
  
  iVar1 = *(int *)(param_1 + 4);
  iStack_4 = 0;
  if ((((iVar1 != 0xa2b490) && (iVar1 != 0xa2b6f8)) &&
      (iVar1 = FUN_006d5670(iVar1,0xa2b490), iVar1 == 0)) &&
     (iVar1 = FUN_006d5670(*(undefined4 *)(param_1 + 4),0xa2b6f8), iVar1 == 0)) {
    return 0xffffffff;
  }
  iVar1 = FUN_006e5ad0(param_2,*(undefined4 *)(*(int *)(param_1 + 4) + 0xc),0,1,&iStack_4);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  FUN_00738230(param_1);
  *(undefined4 *)(param_1 + 0x5c) = 0xffffffff;
  if (iStack_4 == 0) {
    return 0;
  }
  uVar2 = FUN_007389b0();
  return uVar2;
}

