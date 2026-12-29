
undefined4 FUN_0044cfd0(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  int iVar3;
  float fVar4;
  float fVar5;
  
  iVar3 = FUN_006dfe20(param_2);
  if (iVar3 == 0) {
    iVar3 = FUN_005a74f0();
    fVar4 = *(float *)(iVar3 + 0x21c) + *(float *)(iVar3 + 0x21c);
    iVar3 = FUN_005a74f0();
    fVar5 = *(float *)(iVar3 + 0x220) + *(float *)(iVar3 + 0x220);
    uVar1 = FUN_006dfd20(2);
    uVar2 = FUN_00656c30(fVar4);
    FUN_006dfec0(uVar1,0,uVar2);
    uVar2 = FUN_00656c30(fVar5);
    FUN_006dfec0(uVar1,1,uVar2);
    return uVar1;
  }
  uVar1 = FUN_00656d60("screenSize",0,0);
  return uVar1;
}

