
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0041fe40(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined *puVar2;
  uint uVar3;
  int iStack_4;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 == 1) {
    FUN_006e7c80(param_2,&UNK_008a87b0,&iStack_4);
    DAT_00a0d150 = iStack_4 != 0;
    uVar3 = 0;
    do {
      FUN_006233b0(*(undefined4 *)(&UNK_008a8608 + uVar3));
      iVar1 = func_0x006238e0();
      if (iVar1 != 0) {
        *(char *)(iVar1 + 4) = DAT_00a0d150;
      }
      uVar3 = uVar3 + 4;
    } while (uVar3 < 0x14);
    if (DAT_00a0d150 == '\0') {
      FUN_00401730(0);
    }
    _DAT_00a163b8 = _DAT_00a163b8 + 1;
    return &DAT_00a163b8;
  }
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 == 0) {
    puVar2 = (undefined *)FUN_006e5360(DAT_00a0d150);
    return puVar2;
  }
  FUN_006e0f80(PTR_DAT_00a16b7c,"py_worldDrawEnabled expects one boolean or no arguments.");
  return (undefined *)0x0;
}

