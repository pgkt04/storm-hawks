
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0070f3f0(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (_DAT_00a6d398 == 0) {
    _DAT_00a6d398 = FUN_006f1a70("__str__");
    if (_DAT_00a6d398 == 0) {
      return 0;
    }
  }
  piVar1 = (int *)FUN_0070f250(param_1,_DAT_00a6d398);
  if (piVar1 == (int *)0x0) {
    iVar2 = FUN_006e1110(PTR_DAT_00a178f0);
    if (iVar2 == 0) {
      return 0;
    }
    FUN_006e1160();
    uVar3 = FUN_0070f2d0(param_1);
    return uVar3;
  }
  uVar3 = FUN_00707680(piVar1,0,0);
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  return uVar3;
}

