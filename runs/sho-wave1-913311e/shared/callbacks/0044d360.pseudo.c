
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0044d360(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  uint uStack_4;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 1) {
    puVar3 = (undefined *)FUN_00656d60("setVideoVSync",1,1,&UNK_008ab758);
    return puVar3;
  }
  uStack_4 = uStack_4 & 0xffffff00;
  uVar2 = FUN_006dfe60(param_2,0,&uStack_4,"() argument 1");
  iVar1 = FUN_00656570(uVar2);
  if (iVar1 == 0) {
    func_0x0044d300(uStack_4);
    _DAT_00a163b8 = _DAT_00a163b8 + 1;
    return &DAT_00a163b8;
  }
  return (undefined *)0x0;
}

