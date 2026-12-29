
int FUN_00725980(int param_1,code *param_2,undefined4 param_3)

{
  int iVar1;
  
  if ((*(int *)(param_1 + 8) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 8),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0xc) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 0xc),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0x28) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 0x28),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0x10) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 0x10),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0x18) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 0x18),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0x1c) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 0x1c),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0x20) != 0) &&
     (iVar1 = (*param_2)(*(int *)(param_1 + 0x20),param_3), iVar1 != 0)) {
    return iVar1;
  }
  if ((*(int *)(param_1 + 0x14) == 0) ||
     (iVar1 = (*param_2)(*(int *)(param_1 + 0x14),param_3), iVar1 == 0)) {
    return 0;
  }
  return iVar1;
}

