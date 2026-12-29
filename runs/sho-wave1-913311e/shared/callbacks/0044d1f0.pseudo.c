
undefined4 FUN_0044d1f0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  uint uStack_8;
  undefined4 uStack_4;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 2) {
    uVar2 = FUN_00656d60("changeVideoMode",2,2,&UNK_008ac4fc,&UNK_008ab758);
    return uVar2;
  }
  uStack_4 = 0;
  uVar2 = FUN_006dfe60(param_2,0,&uStack_4,"() argument 1");
  iVar1 = FUN_006574a0(uVar2);
  if (iVar1 == 0) {
    uStack_8 = uStack_8 & 0xffffff00;
    uVar2 = FUN_006dfe60(param_2,1,&uStack_8,"() argument 2");
    iVar1 = FUN_00656570(uVar2);
    if (iVar1 == 0) {
      uVar2 = FUN_0044d1b0(uStack_4,uStack_8);
      uVar2 = FUN_00656bd0(uVar2);
      return uVar2;
    }
  }
  return 0;
}

