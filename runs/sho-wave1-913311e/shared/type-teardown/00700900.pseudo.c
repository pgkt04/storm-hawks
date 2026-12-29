
void FUN_00700900(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined *puStack_4;
  
  puStack_4 = &DAT_00a191d8;
  if (param_1 != 0xa1e4b8) {
    func_0x00700990(param_1,param_2,param_3);
    return;
  }
  iVar1 = FUN_006e7b00(param_2,param_3,&UNK_008d6954,0xa1e010,&puStack_4);
  if (iVar1 == 0) {
    return;
  }
  if ((*(int *)(puStack_4 + 4) == 0xa1b450) ||
     (iVar1 = FUN_006d5670(*(undefined4 *)(puStack_4 + 4),0xa1b450), iVar1 != 0)) {
    FUN_006ff0a0(puStack_4,0);
    return;
  }
  FUN_00703050(puStack_4);
  return;
}

