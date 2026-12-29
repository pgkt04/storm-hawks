
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006e5310(int param_1)

{
  int *piVar1;
  
  if (*(int *)(param_1 + 8) == 0) {
    piVar1 = _DAT_00a6c58c;
    if (_DAT_00a6c58c != (int *)0x0) goto LAB_006e5353;
    piVar1 = (int *)FUN_006f1a70("False");
    _DAT_00a6c58c = piVar1;
  }
  else {
    piVar1 = _DAT_00a6c590;
    if (_DAT_00a6c590 != (int *)0x0) goto LAB_006e5353;
    piVar1 = (int *)FUN_006f1a70(&UNK_008d35cc);
    _DAT_00a6c590 = piVar1;
  }
  if (piVar1 == (int *)0x0) {
    return;
  }
LAB_006e5353:
  *piVar1 = *piVar1 + 1;
  return;
}

