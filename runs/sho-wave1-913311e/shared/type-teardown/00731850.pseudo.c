
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00731850(int param_1)

{
  int *piVar1;
  int iVar2;
  
  if (_DAT_00a6dcd4 == (int *)0x0) {
    _DAT_00a6dcd4 = (int *)FUN_006ecac0("<uninitialized file>");
    if (_DAT_00a6dcd4 == (int *)0x0) {
      return;
    }
  }
  iVar2 = (**(code **)(param_1 + 0x98))(param_1,0);
  piVar1 = _DAT_00a6dcd4;
  if (iVar2 != 0) {
    *_DAT_00a6dcd4 = *_DAT_00a6dcd4 + 1;
    *(int **)(iVar2 + 0xc) = piVar1;
    *piVar1 = *piVar1 + 1;
    *(int **)(iVar2 + 0x10) = piVar1;
    _DAT_00a163b8 = _DAT_00a163b8 + 1;
    *(undefined **)(iVar2 + 0x3c) = &DAT_00a163b8;
    *(undefined4 *)(iVar2 + 0x40) = 0;
  }
  return;
}

