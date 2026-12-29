
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00724880(int param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 unaff_ESI;
  
  FUN_006fee80(param_1);
  if (_DAT_00a6c4c4 < 0x32) {
    _DAT_00a6c4c4 = _DAT_00a6c4c4 + 1;
    if (*(int *)(param_1 + 8) != 0) {
      **(int **)(param_1 + 8) = **(int **)(param_1 + 8) + -1;
      piVar1 = *(int **)(param_1 + 8);
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
    }
    if (*(int *)(param_1 + 0xc) != 0) {
      **(int **)(param_1 + 0xc) = **(int **)(param_1 + 0xc) + -1;
      piVar1 = *(int **)(param_1 + 0xc);
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
    }
    FUN_006fefd0(param_1);
    _DAT_00a6c4c4 = _DAT_00a6c4c4 + -1;
    if ((_DAT_00a6c4c8 != 0) && (_DAT_00a6c4c4 < 1)) {
      if (_DAT_00a6c4c8 != 0) {
        do {
          piVar1 = (int *)(_DAT_00a6c4c8 + 4);
          _DAT_00a6c4c4 = _DAT_00a6c4c4 + 1;
          iVar2 = _DAT_00a6c4c8;
          _DAT_00a6c4c8 = *(int *)(_DAT_00a6c4c8 + -0xc);
          (**(code **)(*piVar1 + 0x18))(iVar2,unaff_ESI);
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

