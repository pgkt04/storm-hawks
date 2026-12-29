
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_006fa2d0(undefined *param_1,undefined *param_2)

{
  int iVar1;
  
  if (((*(int *)(param_1 + 4) == 0xa1c8e8) || (*(int *)(param_1 + 4) == 0xa1c9a8)) &&
     (param_1 = *(undefined **)(param_1 + 8), param_1 == &DAT_00a163b8)) {
    FUN_006e0f80(PTR_DAT_00a18724,"weakly-referenced object no longer exists");
    return -1;
  }
  if (((*(int *)(param_2 + 4) == 0xa1c8e8) || (*(int *)(param_2 + 4) == 0xa1c9a8)) &&
     (param_2 = *(undefined **)(param_2 + 8), param_2 == &DAT_00a163b8)) {
    FUN_006e0f80(PTR_DAT_00a18724,"weakly-referenced object no longer exists");
    return -1;
  }
  if ((param_1 == (undefined *)0x0) || (param_2 == (undefined *)0x0)) {
    FUN_006e1dc0("..\\Objects\\object.c",0x33d);
  }
  else {
    if (param_1 == param_2) {
      return 0;
    }
    *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + 1;
    _DAT_00a1e8ac = _DAT_00a1e8ac + -1;
    if ((*(int *)(_DAT_00a6d67c + 0xc) <= _DAT_00a1e8ac) ||
       (iVar1 = FUN_00706dc0(" in cmp"), iVar1 == 0)) {
      iVar1 = FUN_006df370();
      *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + -1;
      if (iVar1 < 0) {
        return -1;
      }
      goto LAB_006df44f;
    }
  }
  iVar1 = -1;
LAB_006df44f:
  return iVar1;
}

