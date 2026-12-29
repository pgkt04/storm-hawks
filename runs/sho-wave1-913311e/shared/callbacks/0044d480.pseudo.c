
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0044d480(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 1) {
    puVar3 = (undefined *)FUN_00656d60("changeFullScreenAspectRatio",1,1,"float");
    return puVar3;
  }
  uStack_8 = 0;
  uVar2 = FUN_006dfe60(param_2,0,&uStack_8,"() argument 1");
  iVar1 = FUN_006577d0(uVar2);
  if (iVar1 != 0) {
    return (undefined *)0x0;
  }
  uStack_4 = uStack_8;
  iVar1 = FUN_005a74f0();
  if (*(int *)(iVar1 + 0xa8) != 0) {
    iVar1 = FUN_005a74f0();
    *(undefined4 *)(iVar1 + 0x84) = uStack_4;
  }
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  return &DAT_00a163b8;
}

