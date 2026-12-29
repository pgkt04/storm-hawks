
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_007104e0(undefined4 param_1)

{
  int *piVar1;
  int iVar2;
  
  if (_DAT_00a6d39c == 0) {
    _DAT_00a6d39c = FUN_006f1a70(&UNK_008cfed0);
    if (_DAT_00a6d39c == 0) {
      return 0;
    }
  }
  piVar1 = (int *)FUN_0070f250(param_1,_DAT_00a6d39c);
  if (piVar1 == (int *)0x0) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"instance has no next() method");
    return 0;
  }
  iVar2 = FUN_00707680(piVar1,0,0);
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  if (iVar2 != 0) {
    return iVar2;
  }
  iVar2 = FUN_006e1110(PTR_DAT_00a16d00);
  if (iVar2 != 0) {
    FUN_006e1160();
  }
  return 0;
}

