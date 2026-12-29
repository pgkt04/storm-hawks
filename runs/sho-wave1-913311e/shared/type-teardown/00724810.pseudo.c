
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_00724810(int param_1,int param_2,undefined4 param_3)

{
  code *pcVar1;
  int iVar2;
  undefined *puVar3;
  int iVar4;
  
  iVar4 = *(int *)(param_1 + 8);
  *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + 1;
  _DAT_00a1e8ac = _DAT_00a1e8ac + -1;
  if (_DAT_00a1e8ac < *(int *)(_DAT_00a6d67c + 0xc)) {
    iVar2 = FUN_00706dc0(" in cmp");
    if (iVar2 != 0) {
      return (undefined *)0x0;
    }
  }
  iVar2 = *(int *)(iVar4 + 4);
  if ((iVar2 == *(int *)(param_2 + 4)) && (iVar2 != 0xa1eb98)) {
    if (((*(byte *)(iVar2 + 0x54) & 0x20) != 0) && (*(code **)(iVar2 + 100) != (code *)0x0)) {
      puVar3 = (undefined *)(**(code **)(iVar2 + 100))(iVar4,param_2,param_3);
      if (puVar3 != &DAT_00a16480) goto LAB_006df58f;
      _DAT_00a16480 = _DAT_00a16480 + -1;
      if (_DAT_00a16480 == 0) {
        (**(code **)(iRam00a16484 + 0x18))(&DAT_00a16480);
      }
    }
    pcVar1 = *(code **)(*(int *)(iVar4 + 4) + 0x28);
    if (pcVar1 != (code *)0x0) {
      (*pcVar1)(iVar4,param_2);
      iVar4 = FUN_006ddfe0();
      if (iVar4 == -2) {
        *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + -1;
        return (undefined *)0x0;
      }
      puVar3 = (undefined *)FUN_006de250();
      *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + -1;
      return puVar3;
    }
  }
  puVar3 = (undefined *)FUN_006df460(param_3);
LAB_006df58f:
  *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + -1;
  return puVar3;
}

