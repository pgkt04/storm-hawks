
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0069e750(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 == 0) {
    FUN_0069d450();
    FUN_0069e340();
    _DAT_00a163b8 = _DAT_00a163b8 + 1;
    return &DAT_00a163b8;
  }
  FUN_006e0f80(PTR_DAT_00a16b7c,"GUI.draw: Argument parsing error: Expected no arguments");
  return (undefined *)0x0;
}

