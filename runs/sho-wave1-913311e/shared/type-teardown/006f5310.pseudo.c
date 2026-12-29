
undefined4 FUN_006f5310(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int iStack_4;
  
  iStack_4 = 0;
  iVar1 = FUN_006e7b00(param_2,param_3,&UNK_008d5254,0xa1b6f8,&iStack_4);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    FUN_006f3150(param_1);
  }
  if (iStack_4 != 0) {
    piVar2 = (int *)FUN_006f36d0(param_1,iStack_4);
    if (piVar2 == (int *)0x0) {
      return 0xffffffff;
    }
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
  }
  return 0;
}

