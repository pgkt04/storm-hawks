
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0044e7e0(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined4 uStack_8;
  undefined1 auStack_4 [4];
  
  iVar2 = FUN_006dfe20(param_2);
  if (iVar2 != 2) {
    puVar4 = (undefined *)FUN_00656d60("delSpaceGeometryMapping",2,2,"SpaceID",&UNK_008a873c);
    return puVar4;
  }
  uVar3 = FUN_006dfe60(param_2,0);
  iVar2 = FUN_00657610(uVar3,&uStack_8,"() argument 1");
  if (iVar2 == 0) {
    uVar3 = FUN_006dfe60(param_2,1);
    iVar2 = FUN_00657610(uVar3,auStack_4,"() argument 2");
    if (iVar2 == 0) {
      cVar1 = FUN_0044e680(uStack_8);
      if (cVar1 != '\0') {
        _DAT_00a163b8 = _DAT_00a163b8 + 1;
        return &DAT_00a163b8;
      }
    }
  }
  return (undefined *)0x0;
}

