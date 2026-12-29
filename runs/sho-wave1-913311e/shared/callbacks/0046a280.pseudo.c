
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0046a280(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iStack_4;
  
  iVar1 = FUN_006e7c80(param_2,&UNK_008a87b0,&iStack_4);
  if (iVar1 == 0) {
    return (undefined *)0x0;
  }
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  DAT_00a5681c = iStack_4 != 0;
  return &DAT_00a163b8;
}

