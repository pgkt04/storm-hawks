
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0041fcd0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined4 uStack_4;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 1) {
    puVar3 = (undefined *)FUN_00656d60("selectBloomPreset",1,1,&UNK_008a873c);
    return puVar3;
  }
  uVar2 = FUN_006dfe60(param_2,0);
  iVar1 = FUN_00657610(uVar2,&uStack_4,"() argument 1");
  if (iVar1 == 0) {
    func_0x0041fc80();
    _DAT_00a163b8 = _DAT_00a163b8 + 1;
    return &DAT_00a163b8;
  }
  return (undefined *)0x0;
}

