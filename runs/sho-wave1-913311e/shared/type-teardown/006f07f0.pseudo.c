
void FUN_006f07f0(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iStack_4;
  
  iStack_4 = 0;
  if (param_1 != 0xa1b450) {
    func_0x006f0860(param_1,param_2,param_3);
    return;
  }
  iVar1 = FUN_006e7b90(param_2,param_3,&UNK_008d4e64,0xa1b208,&iStack_4);
  if (iVar1 == 0) {
    return;
  }
  if (iStack_4 == 0) {
    FUN_006ecac0(&DAT_008a698f);
    return;
  }
  FUN_006ddf70(iStack_4);
  return;
}

