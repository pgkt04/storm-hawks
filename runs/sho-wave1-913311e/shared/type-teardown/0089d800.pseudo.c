
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089d800(void)

{
  int iVar1;
  
  while (iVar1 = _DAT_00a56140, _DAT_00a56148 != 0) {
    if ((_DAT_00a56148 != 0) && (_DAT_00a56148 = _DAT_00a56148 + -1, _DAT_00a56148 == 0)) {
      _DAT_00a56144 = 0;
    }
  }
  while (iVar1 != 0) {
    iVar1 = iVar1 + -1;
    if (*(int *)(_DAT_00a5613c + iVar1 * 4) != 0) {
      __3_YAXPAX_Z(*(undefined4 *)(_DAT_00a5613c + iVar1 * 4));
    }
  }
  if (_DAT_00a5613c != 0) {
    __3_YAXPAX_Z(_DAT_00a5613c);
  }
  _DAT_00a5613c = 0;
  _DAT_00a56140 = 0;
  return;
}

