
undefined4 FUN_00751520(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_8 = 0;
  uStack_c = 0xffffffff;
  iVar1 = FUN_006e5c00("buffer()",param_3);
  if (iVar1 != 0) {
    iVar1 = FUN_006e7c80(param_2,"O|nn:buffer",&uStack_4,&uStack_8,&uStack_c);
    if (iVar1 != 0) {
      uVar2 = FUN_00751460(uStack_4,uStack_8,uStack_c);
      return uVar2;
    }
  }
  return 0;
}

