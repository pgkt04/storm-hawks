
int FUN_00735380(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = FUN_006df3d0(*(undefined4 *)(param_1 + 0x34),*(undefined4 *)(param_2 + 0x34));
  if (iVar1 == 0) {
    iVar1 = *(int *)(param_1 + 8) - *(int *)(param_2 + 8);
    if ((((iVar1 != 0) || (iVar1 = *(int *)(param_1 + 0xc) - *(int *)(param_2 + 0xc), iVar1 != 0))
        || (iVar1 = *(int *)(param_1 + 0x14) - *(int *)(param_2 + 0x14), iVar1 != 0)) ||
       (iVar1 = *(int *)(param_1 + 0x38) - *(int *)(param_2 + 0x38), iVar1 != 0)) {
      if (iVar1 < 1) {
        return (-1 < iVar1) - 1;
      }
      return 1;
    }
    iVar1 = FUN_006df3d0(*(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_2 + 0x18));
    if (iVar1 == 0) {
      iVar1 = FUN_006df3d0(*(undefined4 *)(param_1 + 0x1c),*(undefined4 *)(param_2 + 0x1c));
      if (iVar1 == 0) {
        iVar1 = FUN_006df3d0(*(undefined4 *)(param_1 + 0x20),*(undefined4 *)(param_2 + 0x20));
        if (iVar1 == 0) {
          iVar1 = FUN_006df3d0(*(undefined4 *)(param_1 + 0x24),*(undefined4 *)(param_2 + 0x24));
          if (iVar1 == 0) {
            iVar1 = FUN_006df3d0(*(undefined4 *)(param_1 + 0x28),*(undefined4 *)(param_2 + 0x28));
            if (iVar1 == 0) {
              iVar1 = FUN_006df3d0(*(undefined4 *)(param_1 + 0x2c),*(undefined4 *)(param_2 + 0x2c));
            }
          }
        }
      }
    }
  }
  return iVar1;
}

