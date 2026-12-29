
undefined4 FUN_0065b8c0(uint param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  int iVar4;
  uint uStack_4;
  
  uVar3 = param_2;
  if (param_1 == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = param_1 + -4;
  }
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 2) {
    uVar3 = FUN_00656d60(&UNK_008b183c,2,2,&UNK_008b26a4,&UNK_008b26a4);
    return uVar3;
  }
  param_1 = 0;
  uVar2 = FUN_006dfe60(uVar3,0,&param_1,"() argument 1");
  iVar1 = FUN_00657610(uVar2);
  if (iVar1 == 0) {
    uStack_4 = 0;
    uVar3 = FUN_006dfe60(uVar3,1,&uStack_4,"() argument 2");
    iVar1 = FUN_00657610(uVar3);
    if (iVar1 == 0) {
      uVar3 = FUN_00656c30(*(undefined4 *)(iVar4 + ((uStack_4 & 3) + 4 + (param_1 & 3) * 4) * 4));
      return uVar3;
    }
  }
  return 0;
}

