
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0044ca50(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  iVar2 = FUN_006dfe20(param_2);
  if (iVar2 != 2) {
    puVar4 = (undefined *)FUN_00656d60("resizeWindow",2,2,&UNK_008ac4fc,&UNK_008ac4fc);
    return puVar4;
  }
  uStack_4 = 0;
  uVar3 = FUN_006dfe60(param_2,0,&uStack_4,"() argument 1");
  iVar2 = FUN_006574a0(uVar3);
  if (iVar2 == 0) {
    uStack_8 = 0;
    uVar3 = FUN_006dfe60(param_2,1,&uStack_8,"() argument 2");
    iVar2 = FUN_006574a0(uVar3);
    uVar1 = uStack_4;
    uVar3 = uStack_8;
    if (iVar2 == 0) {
      iVar2 = FUN_005a74f0();
      if (*(char *)(iVar2 + 0x6c) != '\0') {
        FUN_00422080(uVar1,uVar3);
      }
      _DAT_00a163b8 = _DAT_00a163b8 + 1;
      return &DAT_00a163b8;
    }
  }
  return (undefined *)0x0;
}

