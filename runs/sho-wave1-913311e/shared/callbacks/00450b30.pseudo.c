
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_00450b30(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined4 uStack_4;
  
  iVar2 = FUN_006dfe20(param_2);
  if (iVar2 != 1) {
    puVar4 = (undefined *)FUN_00656d60("releaseSpace",1,1,"SpaceID");
    return puVar4;
  }
  uVar3 = FUN_006dfe60(param_2,0);
  iVar2 = FUN_00657610(uVar3,&uStack_4,"() argument 1");
  if (iVar2 == 0) {
    cVar1 = FUN_00450a50();
    if (cVar1 != '\0') {
      _DAT_00a163b8 = _DAT_00a163b8 + 1;
      return &DAT_00a163b8;
    }
  }
  return (undefined *)0x0;
}

