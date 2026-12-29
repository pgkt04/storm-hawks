
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0073ab70(int param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 unaff_ESI;
  int *piVar3;
  int *piVar4;
  
  FUN_006fee80(param_1);
  if (0x31 < _DAT_00a6c4c4) {
    func_0x006dee40(param_1);
    return;
  }
  _DAT_00a6c4c4 = _DAT_00a6c4c4 + 1;
  piVar4 = *(int **)(param_1 + 0x20);
  for (piVar3 = (int *)(param_1 + 0x138); piVar3 < piVar4; piVar3 = piVar3 + 1) {
    piVar1 = (int *)*piVar3;
    if (piVar1 != (int *)0x0) {
      *piVar3 = 0;
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
    }
  }
  if ((*(int **)(param_1 + 0x24) != (int *)0x0) && (piVar4 < *(int **)(param_1 + 0x24))) {
    do {
      piVar3 = (int *)*piVar4;
      if (piVar3 != (int *)0x0) {
        *piVar3 = *piVar3 + -1;
        piVar3 = (int *)*piVar4;
        if (*piVar3 == 0) {
          (**(code **)(piVar3[1] + 0x18))(piVar3);
        }
      }
      piVar4 = piVar4 + 1;
    } while (piVar4 < *(int **)(param_1 + 0x24));
  }
  piVar3 = *(int **)(param_1 + 0xc);
  if (piVar3 != (int *)0x0) {
    *piVar3 = *piVar3 + -1;
    piVar3 = *(int **)(param_1 + 0xc);
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
  }
  **(int **)(param_1 + 0x14) = **(int **)(param_1 + 0x14) + -1;
  piVar3 = *(int **)(param_1 + 0x14);
  if (*piVar3 == 0) {
    (**(code **)(piVar3[1] + 0x18))(piVar3);
  }
  **(int **)(param_1 + 0x18) = **(int **)(param_1 + 0x18) + -1;
  piVar3 = *(int **)(param_1 + 0x18);
  if (*piVar3 == 0) {
    (**(code **)(piVar3[1] + 0x18))(piVar3);
  }
  piVar3 = *(int **)(param_1 + 0x1c);
  if (piVar3 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0x1c) = 0;
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
  }
  piVar3 = *(int **)(param_1 + 0x28);
  if (piVar3 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0x28) = 0;
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
  }
  piVar3 = *(int **)(param_1 + 0x2c);
  if (piVar3 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0x2c) = 0;
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
  }
  piVar3 = *(int **)(param_1 + 0x30);
  if (piVar3 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0x30) = 0;
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
  }
  piVar3 = *(int **)(param_1 + 0x34);
  if (piVar3 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0x34) = 0;
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
  }
  piVar3 = *(int **)(param_1 + 0x10);
  if (piVar3[0x10] == 0) {
    piVar3[0x10] = param_1;
  }
  else if (_DAT_00a6df34 < 200) {
    _DAT_00a6df34 = _DAT_00a6df34 + 1;
    *(int *)(param_1 + 0xc) = _DAT_00a6df30;
    _DAT_00a6df30 = param_1;
  }
  else {
    FUN_006fefd0(param_1);
  }
  *piVar3 = *piVar3 + -1;
  if (*piVar3 == 0) {
    (**(code **)(piVar3[1] + 0x18))(piVar3);
  }
  _DAT_00a6c4c4 = _DAT_00a6c4c4 + -1;
  if ((_DAT_00a6c4c8 == 0) || (0 < _DAT_00a6c4c4)) {
    return;
  }
  if (_DAT_00a6c4c8 != 0) {
    do {
      piVar3 = (int *)(_DAT_00a6c4c8 + 4);
      _DAT_00a6c4c4 = _DAT_00a6c4c4 + 1;
      iVar2 = _DAT_00a6c4c8;
      _DAT_00a6c4c8 = *(int *)(_DAT_00a6c4c8 + -0xc);
      (**(code **)(*piVar3 + 0x18))(iVar2,unaff_ESI);
      _DAT_00a6c4c4 = _DAT_00a6c4c4 + -1;
    } while (_DAT_00a6c4c8 != 0);
  }
  return;
}

