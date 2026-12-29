
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00724920(int param_1,int param_2)

{
  int iVar1;
  
  if (*(uint *)(param_1 + 8) != *(uint *)(param_2 + 8)) {
    return (-(uint)(*(uint *)(param_1 + 8) < *(uint *)(param_2 + 8)) & 0xfffffffe) + 1;
  }
  if ((*(int *)(param_1 + 0xc) == 0) || (*(int *)(param_2 + 0xc) == 0)) {
    FUN_006e1dc0("..\\Objects\\object.c",0x33d);
LAB_006df44c:
    iVar1 = -1;
  }
  else {
    if (*(int *)(param_1 + 0xc) == *(int *)(param_2 + 0xc)) {
      return 0;
    }
    *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + 1;
    _DAT_00a1e8ac = _DAT_00a1e8ac + -1;
    if (_DAT_00a1e8ac < *(int *)(_DAT_00a6d67c + 0xc)) {
      iVar1 = FUN_00706dc0(" in cmp");
      if (iVar1 != 0) goto LAB_006df44c;
    }
    iVar1 = FUN_006df370();
    *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + -1;
    if (iVar1 < 0) {
      return -1;
    }
  }
  return iVar1;
}

