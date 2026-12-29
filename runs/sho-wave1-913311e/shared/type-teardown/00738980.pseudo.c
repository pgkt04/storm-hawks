
void FUN_00738980(int *param_1)

{
  int iVar1;
  
  iVar1 = FUN_006ddd80(0xa2acf8);
  if (iVar1 == 0) {
    return;
  }
  *param_1 = *param_1 + 1;
  *(int **)(iVar1 + 8) = param_1;
  *(int *)(iVar1 + 0xc) = param_1[3];
  *(undefined4 *)(iVar1 + 0x10) = 0;
  *(int *)(iVar1 + 0x14) = param_1[3];
  return;
}

