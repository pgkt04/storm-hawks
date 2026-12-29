
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_00477bb0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined *puVar2;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 == 0) {
    FUN_004772c0();
    FUN_00476550();
    _DAT_00a163b8 = _DAT_00a163b8 + 1;
    return &DAT_00a163b8;
  }
  puVar2 = (undefined *)FUN_00656d60("resUpdateInstallAndRelaunch",0,0);
  return puVar2;
}

