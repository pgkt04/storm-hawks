
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089e5f0(void)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = _DAT_00a578c8;
  if (_DAT_00a578c8 != 0) {
    piVar2 = (int *)(_DAT_00a578c8 + 4);
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(*(int *)(iVar1 + 8) + 0x18))(piVar2);
    }
  }
  _DAT_00a578c8 = 0;
  return;
}

