
undefined4 FUN_0044deb0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_1c;
  undefined1 auStack_18 [12];
  undefined1 auStack_c [12];
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 3) {
    uVar2 = FUN_00656d60("collide",3,3,"SpaceID","Vector3","Vector3");
    return uVar2;
  }
  uVar2 = FUN_006dfe60(param_2,0);
  iVar1 = FUN_00657610(uVar2,&uStack_1c,"() argument 1");
  if (iVar1 == 0) {
    uVar2 = FUN_006dfe60(param_2,1,auStack_c,"() argument 2");
    iVar1 = FUN_006578b0(uVar2);
    if (iVar1 == 0) {
      uVar2 = FUN_006dfe60(param_2,2,auStack_18,"() argument 3");
      iVar1 = FUN_006578b0(uVar2);
      if (iVar1 == 0) {
        uVar2 = FUN_0044dc40(uStack_1c);
        return uVar2;
      }
    }
  }
  return 0;
}

