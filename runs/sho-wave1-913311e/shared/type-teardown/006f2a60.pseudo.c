
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f2a60(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  undefined4 unaff_ESI;
  
  FUN_006fee80(param_1);
  if (_DAT_00a6c4c4 < 0x32) {
    _DAT_00a6c4c4 = _DAT_00a6c4c4 + 1;
    if (*(int *)(param_1 + 0xc) != 0) {
      iVar1 = *(int *)(param_1 + 8);
      while (iVar1 = iVar1 + -1, -1 < iVar1) {
        if (*(int *)(*(int *)(param_1 + 0xc) + iVar1 * 4) != 0) {
          piVar2 = *(int **)(*(int *)(param_1 + 0xc) + iVar1 * 4);
          *piVar2 = *piVar2 + -1;
          if (**(int **)(*(int *)(param_1 + 0xc) + iVar1 * 4) == 0) {
            iVar3 = *(int *)(*(int *)(param_1 + 0xc) + iVar1 * 4);
            (**(code **)(*(int *)(iVar3 + 4) + 0x18))(iVar3);
          }
        }
      }
      free(*(undefined4 *)(param_1 + 0xc));
    }
    if ((_DAT_00a6cb80 < 0x50) && (*(int *)(param_1 + 4) == 0xa1baf0)) {
      *(int *)(_DAT_00a6cb80 * 4 + 0xa6ca40) = param_1;
      _DAT_00a6cb80 = _DAT_00a6cb80 + 1;
    }
    else {
      (**(code **)(*(int *)(param_1 + 4) + 0xa0))(param_1);
    }
    _DAT_00a6c4c4 = _DAT_00a6c4c4 + -1;
    if ((_DAT_00a6c4c8 != 0) && (_DAT_00a6c4c4 < 1)) {
      if (_DAT_00a6c4c8 != 0) {
        do {
          piVar2 = (int *)(_DAT_00a6c4c8 + 4);
          _DAT_00a6c4c4 = _DAT_00a6c4c4 + 1;
          iVar1 = _DAT_00a6c4c8;
          _DAT_00a6c4c8 = *(int *)(_DAT_00a6c4c8 + -0xc);
          (**(code **)(*piVar2 + 0x18))(iVar1,unaff_ESI);
          _DAT_00a6c4c4 = _DAT_00a6c4c4 + -1;
        } while (_DAT_00a6c4c8 != 0);
      }
      return;
    }
  }
  else {
    func_0x006dee40(param_1);
  }
  return;
}

