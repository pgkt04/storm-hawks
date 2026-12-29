
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0070e310(int param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  
  iVar3 = FUN_006df3d0(*(undefined4 *)(param_1 + 8),*(undefined4 *)(param_2 + 8));
  if (iVar3 != 0) {
    return iVar3;
  }
  uVar1 = *(uint *)(param_1 + 0xc);
  uVar2 = *(uint *)(param_2 + 0xc);
  if (uVar1 == uVar2) {
    return 0;
  }
  if ((uVar1 == 0) || (uVar2 == 0)) {
    return (-(uint)(uVar1 < uVar2) & 0xfffffffe) + 1;
  }
  if ((uVar1 == 0) || (uVar2 == 0)) {
    FUN_006e1dc0("..\\Objects\\object.c",0x33d,unaff_EDI,unaff_ESI);
  }
  else {
    if (uVar1 == uVar2) {
      return 0;
    }
    *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + 1;
    _DAT_00a1e8ac = _DAT_00a1e8ac + -1;
    if ((*(int *)(_DAT_00a6d67c + 0xc) <= _DAT_00a1e8ac) ||
       (iVar3 = FUN_00706dc0(" in cmp"), iVar3 == 0)) {
      iVar3 = FUN_006df370();
      *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + -1;
      if (iVar3 < 0) {
        return -1;
      }
      return iVar3;
    }
  }
  return -1;
}

