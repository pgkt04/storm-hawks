
int FUN_00540ed0(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uVar1 = FUN_006dfe20(param_2);
  if (1 < uVar1) {
    iVar3 = FUN_00656d60("PySplodge",0,1,"Vector3");
    return iVar3;
  }
  uStack_c = 0;
  uStack_8 = 0;
  uStack_4 = 0;
  if (0 < (int)uVar1) {
    uVar2 = FUN_006dfe60(param_2,0,&uStack_c,"() argument 1 optionally");
    iVar3 = FUN_006578b0(uVar2);
    if (iVar3 != 0) {
      return 0;
    }
  }
  iVar3 = FUN_00540d80(uStack_c,uStack_8,uStack_4);
  if (iVar3 == 0) {
    return 0;
  }
  return iVar3 + 4;
}

