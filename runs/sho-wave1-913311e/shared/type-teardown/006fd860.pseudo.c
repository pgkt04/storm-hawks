
void FUN_006fd860(int param_1)

{
  int iVar1;
  
  iVar1 = (**(code **)(param_1 + 0x98))(param_1,0);
  if (iVar1 != 0) {
    *(int *)(iVar1 + 0x14) = iVar1 + 0x1c;
    *(undefined4 *)(iVar1 + 0x10) = 7;
    *(undefined **)(iVar1 + 0x18) = &UNK_006fb960;
  }
  return;
}

