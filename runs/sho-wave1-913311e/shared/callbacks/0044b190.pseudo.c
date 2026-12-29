
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_0044b190(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  int iStack_8;
  undefined4 uStack_4;
  
  iStack_8 = 0;
  iVar1 = FUN_006e7c80(param_2,&UNK_008ac374,&uStack_4,&iStack_8);
  if (iVar1 == 0) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"py_entity: Argument parsing error.");
    return (int *)0x0;
  }
  FUN_0044a970(uStack_4,iStack_8 != 0);
  piVar2 = (int *)FUN_004444e0();
  if (piVar2 == (int *)0x0) {
    _DAT_00a163b8 = _DAT_00a163b8 + 1;
    return (int *)&DAT_00a163b8;
  }
  *piVar2 = *piVar2 + 1;
  return piVar2;
}

