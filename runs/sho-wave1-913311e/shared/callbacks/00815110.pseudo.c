
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_00815110(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  undefined *puVar3;
  undefined4 uStack_4;
  
  uStack_4 = param_2;
  iVar2 = FUN_006e7c80(param_2,&UNK_008b8bdc,&uStack_4);
  if (iVar2 == 0) {
    return (undefined *)0x0;
  }
  FUN_008113a0(uStack_4);
  cVar1 = func_0x00811640();
  if (cVar1 == '\0') {
    puVar3 = (undefined *)FUN_00811750();
    return puVar3;
  }
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  return &DAT_00a163b8;
}

