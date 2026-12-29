
int FUN_006d62e0(int param_1,code *param_2,undefined4 param_3)

{
  int iVar1;
  
  if ((*(int *)(param_1 + 0x84) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 0x84),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0xb0) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 0xb0),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0xac) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 0xac),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0xa8) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 0xa8),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0x80) == 0) ||
     (iVar1 = (*param_2)(*(int *)(param_1 + 0x80),param_3), iVar1 == 0)) {
    return 0;
  }
  return iVar1;
}

