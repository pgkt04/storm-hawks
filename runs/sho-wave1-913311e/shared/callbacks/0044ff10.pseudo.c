
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0044ff10(undefined4 param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iStack_4;
  
  iStack_4 = param_2;
  iVar2 = FUN_006e7c80(param_2,&UNK_008a87b0,&iStack_4);
  if (iVar2 == 0) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"py_cancelCallback: Argument parsing error.");
    return (undefined *)0x0;
  }
  iVar2 = _DAT_00a56150;
  if (_DAT_00a56150 != _DAT_00a56154) {
    while (*(int *)(iVar2 + 0x14) != iStack_4) {
      iVar2 = iVar2 + 0x18;
      if (iVar2 == _DAT_00a56154) {
        _DAT_00a163b8 = _DAT_00a163b8 + 1;
        return &DAT_00a163b8;
      }
    }
    **(int **)(iVar2 + 8) = **(int **)(iVar2 + 8) + -1;
    piVar1 = *(int **)(iVar2 + 8);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    **(int **)(iVar2 + 0xc) = **(int **)(iVar2 + 0xc) + -1;
    piVar1 = *(int **)(iVar2 + 0xc);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    FUN_0044f2b0(iVar2 + 0x14);
    func_0x0044c7a0(iVar2,_DAT_00a56154 + -0x18);
    if ((_DAT_00a56150 != 0) &&
       (iVar2 = _DAT_00a56154 - _DAT_00a56150 >> 0x1f,
       (_DAT_00a56154 - _DAT_00a56150) / 0x18 + iVar2 != iVar2)) {
      _DAT_00a56154 = _DAT_00a56154 + -0x18;
    }
  }
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  return &DAT_00a163b8;
}

