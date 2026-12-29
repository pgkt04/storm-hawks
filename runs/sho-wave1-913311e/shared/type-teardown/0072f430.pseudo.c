
undefined4 FUN_0072f430(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iStack_c;
  int iStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0;
  iStack_8 = 0;
  iStack_c = 0;
  iVar1 = FUN_006e5c00(&UNK_008dace8,param_3);
  if (iVar1 != 0) {
    iVar1 = FUN_006e5ad0(param_2,"slice",1,3,&iStack_c,&iStack_8,&uStack_4);
    if (iVar1 != 0) {
      if (iStack_8 == 0) {
        iStack_8 = iStack_c;
        iStack_c = 0;
      }
      uVar2 = FUN_0072f1e0(iStack_c,iStack_8,uStack_4);
      return uVar2;
    }
  }
  return 0;
}

