
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00738cb0(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int *piStack_4;
  
  piStack_4 = (int *)0x0;
  if ((param_1 == 0xa2b6f8) && (iVar1 = FUN_006e5c00("frozenset()",param_3), iVar1 == 0)) {
    return (int *)0x0;
  }
  iVar1 = FUN_006e5ad0(param_2,*(undefined4 *)(param_1 + 0xc),0,1,&piStack_4);
  if (iVar1 == 0) {
    return (int *)0x0;
  }
  if (param_1 != 0xa2b6f8) {
    piVar2 = (int *)FUN_00738bb0(piStack_4);
    return piVar2;
  }
  if (piStack_4 != (int *)0x0) {
    if (piStack_4[1] == 0xa2b6f8) {
      *piStack_4 = *piStack_4 + 1;
      return piStack_4;
    }
    piVar2 = (int *)FUN_00738bb0(piStack_4);
    if (piVar2 == (int *)0x0) {
      return (int *)0x0;
    }
    if (piVar2[3] != 0) {
      return piVar2;
    }
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
  }
  if ((_DAT_00a6df28 == (int *)0x0) &&
     (_DAT_00a6df28 = (int *)FUN_00738bb0(0), _DAT_00a6df28 == (int *)0x0)) {
    return (int *)0x0;
  }
  piVar2 = _DAT_00a6df28;
  *_DAT_00a6df28 = *_DAT_00a6df28 + 1;
  return piVar2;
}

