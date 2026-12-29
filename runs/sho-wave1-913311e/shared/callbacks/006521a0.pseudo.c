
undefined4 FUN_006521a0(undefined4 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iStack_4;
  
  iStack_4 = param_2;
  iVar1 = FUN_006e7c80(param_2,&UNK_008a87b0,&iStack_4);
  if (iVar1 == 0) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"py_axisDirection: Argument parsing error.");
    return 0;
  }
  uVar2 = FUN_007050a0(*(undefined4 *)(iStack_4 * 4 + 0xa69718));
  return uVar2;
}

