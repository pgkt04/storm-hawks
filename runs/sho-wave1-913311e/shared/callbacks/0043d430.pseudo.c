
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_0043d430(undefined4 param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = FUN_006dfe20(param_2);
  if (iVar2 == 0) {
    iVar2 = FUN_0043d330();
    piVar1 = *(int **)(iVar2 + 0x10);
    if (piVar1 != (int *)0x0) {
      *piVar1 = *piVar1 + 1;
      return piVar1;
    }
  }
  else {
    iVar2 = FUN_006dfe60(param_2,0);
    if (iVar2 == 0) {
LAB_0043d3fe:
      FUN_006e0f80(PTR_DAT_00a16b7c,"BigWorld.player: Expected an entity\n");
      return (int *)0x0;
    }
    if (*(int *)(iVar2 + 4) != 0xa0e808) {
      iVar3 = FUN_006d5670(*(int *)(iVar2 + 4),0xa0e808);
      if (iVar3 == 0) goto LAB_0043d3fe;
    }
    FUN_0043d330(iVar2);
    FUN_0043d0d0();
  }
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  return (int *)&DAT_00a163b8;
}

