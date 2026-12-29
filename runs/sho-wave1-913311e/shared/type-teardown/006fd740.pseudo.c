
int FUN_006fd740(undefined4 param_1,code *param_2,undefined4 param_3)

{
  int iVar1;
  int iStack_c;
  int iStack_8;
  int iStack_4;
  
  iStack_4 = 0;
  iVar1 = FUN_006fc050(param_1,&iStack_4,&iStack_8,&iStack_c);
  while( true ) {
    if (iVar1 == 0) {
      return 0;
    }
    if ((iStack_8 != 0) && (iVar1 = (*param_2)(iStack_8,param_3), iVar1 != 0)) break;
    if ((iStack_c != 0) && (iVar1 = (*param_2)(iStack_c,param_3), iVar1 != 0)) {
      return iVar1;
    }
    iVar1 = FUN_006fc050(param_1,&iStack_4,&iStack_8,&iStack_c);
  }
  return iVar1;
}

