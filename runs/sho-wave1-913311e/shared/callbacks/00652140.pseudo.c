
undefined4 FUN_00652140(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  iVar1 = FUN_006e7c80(param_2,&UNK_008a87b0,&uStack_8);
  if (iVar1 == 0) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"py_keyToString: Argument parsing error.");
    return 0;
  }
  uStack_4 = uStack_8;
  uVar2 = FUN_00652bd0(&uStack_4);
  uVar2 = FUN_006ecac0(uVar2);
  return uVar2;
}

