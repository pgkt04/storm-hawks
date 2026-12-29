
undefined4 FUN_0044dbb0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 auStack_10 [4];
  undefined1 auStack_c [12];
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 2) {
    uVar2 = FUN_00656d60("findDropPoint",2,2,"SpaceID","Vector3");
    return uVar2;
  }
  uVar2 = FUN_006dfe60(param_2,0);
  iVar1 = FUN_00657610(uVar2,auStack_10,"() argument 1");
  if (iVar1 == 0) {
    uVar2 = FUN_006dfe60(param_2,1,auStack_c,"() argument 2");
    iVar1 = FUN_006578b0(uVar2);
    if (iVar1 == 0) {
      uVar2 = FUN_0044d980();
      return uVar2;
    }
  }
  return 0;
}

