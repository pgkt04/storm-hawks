
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006fc180(int param_1)

{
  int *piVar1;
  undefined4 unaff_ESI;
  int *piVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 8);
  FUN_006fee80(param_1);
  if (_DAT_00a6c4c4 < 0x32) {
    _DAT_00a6c4c4 = _DAT_00a6c4c4 + 1;
    if (0 < iVar3) {
      piVar2 = (int *)(*(int *)(param_1 + 0x14) + 8);
      do {
        if (piVar2[-1] != 0) {
          *(int *)piVar2[-1] = *(int *)piVar2[-1] + -1;
          piVar1 = (int *)piVar2[-1];
          iVar3 = iVar3 + -1;
          if (*piVar1 == 0) {
            (**(code **)(piVar1[1] + 0x18))(piVar1);
          }
          if (*piVar2 != 0) {
            *(int *)*piVar2 = *(int *)*piVar2 + -1;
            piVar1 = (int *)*piVar2;
            if (*piVar1 == 0) {
              (**(code **)(piVar1[1] + 0x18))(piVar1);
            }
          }
        }
        piVar2 = piVar2 + 3;
      } while (0 < iVar3);
    }
    if (*(int *)(param_1 + 0x14) != param_1 + 0x1c) {
      free(*(int *)(param_1 + 0x14));
    }
    if ((_DAT_00a6ccfc < 0x50) && (*(int *)(param_1 + 4) == 0xa1d1b8)) {
      *(int *)(_DAT_00a6ccfc * 4 + 0xa6cbb8) = param_1;
      _DAT_00a6ccfc = _DAT_00a6ccfc + 1;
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
          iVar3 = _DAT_00a6c4c8;
          _DAT_00a6c4c8 = *(int *)(_DAT_00a6c4c8 + -0xc);
          (**(code **)(*piVar2 + 0x18))(iVar3,unaff_ESI);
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

