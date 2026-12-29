
undefined4 FUN_00485c40(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uStack_10;
  undefined1 auStack_c [12];
  
  iVar1 = FUN_006dfe20(param_2);
  if (1 < iVar1 - 1U) {
    uVar2 = FUN_00656d60("findChunkFromPoint",1,2,"Vector3","SpaceID");
    return uVar2;
  }
  uVar2 = FUN_006dfe60(param_2,0,auStack_c,"() argument 1");
  iVar3 = FUN_006578b0(uVar2);
  if (iVar3 != 0) {
    return 0;
  }
  uVar2 = 0;
  if (1 < iVar1) {
    uVar2 = FUN_006dfe60(param_2,1);
    iVar1 = FUN_00657610(uVar2,&uStack_10,"() argument 2 optionally");
    uVar2 = uStack_10;
    if (iVar1 != 0) {
      return 0;
    }
  }
  uVar2 = FUN_004857d0(auStack_c,uVar2);
  return uVar2;
}

