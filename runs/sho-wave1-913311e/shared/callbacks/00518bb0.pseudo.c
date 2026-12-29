
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_00518bb0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iStack_8;
  undefined1 auStack_4 [4];
  
  iVar1 = FUN_006e7c80(param_2,&UNK_008a87b0,&iStack_8);
  if (iVar1 == 0) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"py_delFogEmitter: Argument parsing error.");
    return (undefined *)0x0;
  }
  iVar2 = FUN_00518ab0();
  iVar1 = *(int *)(iVar2 + 0x28);
  if (iVar1 != *(int *)(iVar2 + 0x2c)) {
    while (*(int *)(iVar1 + 0x18) != iStack_8) {
      iVar1 = iVar1 + 0x30;
      if (iVar1 == *(int *)(iVar2 + 0x2c)) {
        _DAT_00a163b8 = _DAT_00a163b8 + 1;
        return &DAT_00a163b8;
      }
    }
    FUN_005031d0(auStack_4,iVar1);
  }
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  return &DAT_00a163b8;
}

