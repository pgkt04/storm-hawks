
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_00560850(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  int iStack_20;
  undefined4 uStack_1c;
  undefined1 auStack_18 [12];
  undefined1 auStack_c [12];
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 4) {
    puVar3 = (undefined *)FUN_00656d60("addDecal",4,4,"Vector3","Vector3","float",&UNK_008ac4fc);
    return puVar3;
  }
  uVar2 = FUN_006dfe60(param_2,0,auStack_c,"() argument 1");
  iVar1 = FUN_006578b0(uVar2);
  if (iVar1 == 0) {
    uVar2 = FUN_006dfe60(param_2,1,auStack_18,"() argument 2");
    iVar1 = FUN_006578b0(uVar2);
    if (iVar1 == 0) {
      uStack_1c = 0;
      uVar2 = FUN_006dfe60(param_2,2,&uStack_1c,"() argument 3");
      iStack_20 = FUN_006577d0(uVar2);
      if (iStack_20 == 0) {
        uVar2 = FUN_006dfe60(param_2,3,&iStack_20,"() argument 4");
        iVar1 = FUN_006574a0(uVar2);
        if (iVar1 == 0) {
          FUN_00560820(auStack_c,auStack_18,uStack_1c,iStack_20);
          _DAT_00a163b8 = _DAT_00a163b8 + 1;
          return &DAT_00a163b8;
        }
      }
    }
  }
  return (undefined *)0x0;
}

