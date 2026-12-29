
uint FUN_006339c0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uStack_4;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 == 1) {
    uStack_4 = 0;
    uVar2 = FUN_006dfe60(param_2,0,&uStack_4,"() argument 1");
    iVar1 = FUN_00657b10(uVar2);
    return ~-(uint)(iVar1 != 0) & uStack_4;
  }
  uVar3 = FUN_00656d60("PickleResolve",1,1,"PyObject *");
  return uVar3;
}

