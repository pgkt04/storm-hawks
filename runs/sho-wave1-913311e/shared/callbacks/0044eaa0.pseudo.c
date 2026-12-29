
undefined4 FUN_0044eaa0(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  float10 fVar4;
  undefined4 uStack_4;
  
  uVar1 = FUN_006dfe20(param_2);
  if (1 < uVar1) {
    uVar2 = FUN_00656d60("spaceLoadStatus",0,1,"float");
    return uVar2;
  }
  uStack_4 = 0xbf800000;
  if (0 < (int)uVar1) {
    uVar2 = FUN_006dfe60(param_2,0,&uStack_4,"() argument 1 optionally");
    iVar3 = FUN_006577d0(uVar2);
    if (iVar3 != 0) {
      return 0;
    }
  }
  fVar4 = (float10)FUN_0044e9a0(uStack_4);
  uVar2 = FUN_00656c30((float)fVar4);
  return uVar2;
}

