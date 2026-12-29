
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006dffc0(int param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 unaff_ESI;
  int *piVar3;
  int iVar4;
  
  iVar1 = *(int *)(param_1 + 8);
  FUN_006fee80(param_1);
  if (0x31 < _DAT_00a6c4c4) {
    func_0x006dee40(param_1);
    return;
  }
  _DAT_00a6c4c4 = _DAT_00a6c4c4 + 1;
  if (0 < iVar1) {
    iVar4 = iVar1 + -1;
    if (-1 < iVar4) {
      piVar3 = (int *)(param_1 + 0xc + iVar4 * 4);
      do {
        if (*piVar3 != 0) {
          *(int *)*piVar3 = *(int *)*piVar3 + -1;
          piVar2 = (int *)*piVar3;
          if (*piVar2 == 0) {
            (**(code **)(piVar2[1] + 0x18))(piVar2);
          }
        }
        iVar4 = iVar4 + -1;
        piVar3 = piVar3 + -1;
      } while (-1 < iVar4);
    }
    if (((iVar1 < 0x14) && (*(int *)(&DAT_00a6c520 + iVar1 * 4) < 2000)) &&
       (*(int *)(param_1 + 4) == 0xa16588)) {
      *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(&DAT_00a6c4d0 + iVar1 * 4);
      *(int *)(&DAT_00a6c520 + iVar1 * 4) = *(int *)(&DAT_00a6c520 + iVar1 * 4) + 1;
      *(int *)(&DAT_00a6c4d0 + iVar1 * 4) = param_1;
      goto LAB_006e0069;
    }
  }
  (**(code **)(*(int *)(param_1 + 4) + 0xa0))(param_1);
LAB_006e0069:
  _DAT_00a6c4c4 = _DAT_00a6c4c4 + -1;
  if ((_DAT_00a6c4c8 == 0) || (0 < _DAT_00a6c4c4)) {
    return;
  }
  if (_DAT_00a6c4c8 != 0) {
    do {
      piVar3 = (int *)(_DAT_00a6c4c8 + 4);
      _DAT_00a6c4c4 = _DAT_00a6c4c4 + 1;
      iVar1 = _DAT_00a6c4c8;
      _DAT_00a6c4c8 = *(int *)(_DAT_00a6c4c8 + -0xc);
      (**(code **)(*piVar3 + 0x18))(iVar1,unaff_ESI);
      _DAT_00a6c4c4 = _DAT_00a6c4c4 + -1;
    } while (_DAT_00a6c4c8 != 0);
  }
  return;
}

