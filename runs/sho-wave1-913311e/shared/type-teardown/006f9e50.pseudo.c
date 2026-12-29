
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

int * FUN_006f9e50(int param_1,int param_2,int param_3)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  int *piVar4;
  
  if (param_3 != 2) {
LAB_006f9ea6:
    _DAT_00a16480 = _DAT_00a16480 + 1;
    return (int *)&DAT_00a16480;
  }
  if (*(int *)(param_1 + 4) != *(int *)(param_2 + 4)) goto LAB_006f9ea6;
  puVar1 = *(undefined **)(param_1 + 8);
  if ((puVar1 == &DAT_00a163b8) || (puVar2 = *(undefined **)(param_2 + 8), puVar2 == &DAT_00a163b8))
  {
    piVar4 = (int *)&DAT_00a191e4;
    if (param_1 != param_2) {
      piVar4 = (int *)&DAT_00a191d8;
    }
    *piVar4 = *piVar4 + 1;
    return piVar4;
  }
  *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + 1;
  _DAT_00a1e8ac = _DAT_00a1e8ac + -1;
  if (_DAT_00a1e8ac < *(int *)(_DAT_00a6d67c + 0xc)) {
    iVar3 = FUN_00706dc0(" in cmp");
    if (iVar3 != 0) {
      return (int *)0x0;
    }
  }
  iVar3 = *(int *)(puVar1 + 4);
  if ((iVar3 == *(int *)(puVar2 + 4)) && (iVar3 != 0xa1eb98)) {
    if (((*(byte *)(iVar3 + 0x54) & 0x20) != 0) && (*(code **)(iVar3 + 100) != (code *)0x0)) {
      piVar4 = (int *)(**(code **)(iVar3 + 100))(puVar1,puVar2,2);
      if (piVar4 != (int *)&DAT_00a16480) goto LAB_006df58f;
      _DAT_00a16480 = _DAT_00a16480 + -1;
      if (_DAT_00a16480 == 0) {
        (**(code **)(iRam00a16484 + 0x18))(&DAT_00a16480);
      }
    }
    if (*(code **)(*(int *)(puVar1 + 4) + 0x28) != (code *)0x0) {
      (**(code **)(*(int *)(puVar1 + 4) + 0x28))(puVar1,puVar2);
      iVar3 = FUN_006ddfe0();
      if (iVar3 == -2) {
        *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + -1;
        return (int *)0x0;
      }
      piVar4 = (int *)FUN_006de250();
      *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + -1;
      return piVar4;
    }
  }
  piVar4 = (int *)FUN_006df460(2);
LAB_006df58f:
  *(int *)(_DAT_00a6d67c + 0xc) = *(int *)(_DAT_00a6d67c + 0xc) + -1;
  return piVar4;
}

