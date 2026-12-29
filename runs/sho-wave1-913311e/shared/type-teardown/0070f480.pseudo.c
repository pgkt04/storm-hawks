
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0070f480(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  
  if (_DAT_00a6d3c8 == 0) {
    _DAT_00a6d3c8 = FUN_006f1a70("__hash__");
    if (_DAT_00a6d3c8 == 0) {
      return 0xffffffff;
    }
  }
  piVar1 = (int *)FUN_0070f250(param_1,_DAT_00a6d3c8);
  if (piVar1 != (int *)0x0) {
    piVar4 = (int *)FUN_00707680(piVar1,0,0);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    if (piVar4 == (int *)0x0) {
      return 0xffffffff;
    }
    if ((((piVar4[1] == 0xa1e7e8) || (iVar2 = FUN_006d5670(piVar4[1],0xa1e7e8), iVar2 != 0)) ||
        (piVar4[1] == 0xa1f400)) || (iVar2 = FUN_006d5670(piVar4[1],0xa1f400), iVar2 != 0)) {
      uVar3 = (**(code **)(piVar4[1] + 0x3c))(piVar4);
    }
    else {
      FUN_006e0f80(PTR_DAT_00a16b7c,"__hash__() should return an int");
      uVar3 = 0xffffffff;
    }
    *piVar4 = *piVar4 + -1;
    if (*piVar4 == 0) {
      (**(code **)(piVar4[1] + 0x18))(piVar4);
    }
    return uVar3;
  }
  iVar2 = FUN_006e1110(PTR_DAT_00a178f0);
  if (iVar2 == 0) {
    return 0xffffffff;
  }
  FUN_006e1160();
  if ((_DAT_00a6d3dc == 0) && (_DAT_00a6d3dc = FUN_006f1a70(&UNK_008d0ba8), _DAT_00a6d3dc == 0)) {
    return 0xffffffff;
  }
  piVar1 = (int *)FUN_0070f250(param_1,_DAT_00a6d3dc);
  if (piVar1 == (int *)0x0) {
    iVar2 = FUN_006e1110(PTR_DAT_00a178f0);
    if (iVar2 == 0) {
      return 0xffffffff;
    }
    FUN_006e1160();
    if ((_DAT_00a6d3c4 == 0) && (_DAT_00a6d3c4 = FUN_006f1a70("__cmp__"), _DAT_00a6d3c4 == 0)) {
      return 0xffffffff;
    }
    piVar1 = (int *)FUN_0070f250(param_1,_DAT_00a6d3c4);
    if (piVar1 == (int *)0x0) {
      iVar2 = FUN_006e1110(PTR_DAT_00a178f0);
      if (iVar2 == 0) {
        return 0xffffffff;
      }
      FUN_006e1160();
      uVar3 = FUN_006de2d0(param_1);
      return uVar3;
    }
  }
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  FUN_006e0f80(PTR_DAT_00a16b7c,"unhashable instance");
  return 0xffffffff;
}

