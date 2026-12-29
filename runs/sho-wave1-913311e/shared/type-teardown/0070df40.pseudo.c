
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0070df40(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  
  piVar1 = (int *)FUN_006df760(param_1,"__call__");
  if (piVar1 == (int *)0x0) {
    iVar2 = FUN_006e1110(PTR_DAT_00a178f0);
    if (iVar2 != 0) {
      FUN_006e1160();
      uVar3 = FUN_006ecc50(*(undefined4 *)(*(int *)(param_1 + 8) + 0x10));
      FUN_006e15d0(PTR_DAT_00a178f0,"%.200s instance has no __call__ method",uVar3);
    }
    return 0;
  }
  *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + 1;
  _DAT_00a1e8ac = _DAT_00a1e8ac + -1;
  if (_DAT_00a1e8ac < *(int *)(_DAT_00a6d67c + 0xc)) {
    iVar2 = FUN_00706dc0(" in __call__");
    if (iVar2 != 0) {
      uVar3 = 0;
      goto LAB_0070dfea;
    }
  }
  uVar3 = FUN_00703710(piVar1,param_2,param_3);
  *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + -1;
LAB_0070dfea:
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  return uVar3;
}

