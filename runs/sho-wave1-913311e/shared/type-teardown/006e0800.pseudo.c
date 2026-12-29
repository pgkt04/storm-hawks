
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_006e0800(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iStack_4;
  
  iStack_4 = 0;
  if (param_1 != 0xa16588) {
    piVar3 = (int *)func_0x006e08e0(param_1,param_2,param_3);
    return piVar3;
  }
  iVar4 = FUN_006e7b00(param_2,param_3,&UNK_008d1f30,0xa16490,&iStack_4);
  if (iVar4 == 0) {
    return (int *)0x0;
  }
  if (iStack_4 != 0) {
    piVar3 = (int *)FUN_00704ba0(iStack_4);
    return piVar3;
  }
  piVar3 = _DAT_00a6c4d0;
  if (_DAT_00a6c4d0 != (int *)0x0) {
    *_DAT_00a6c4d0 = *_DAT_00a6c4d0 + 1;
    return piVar3;
  }
  piVar3 = (int *)FUN_006fef50(0xa16588,0);
  if (piVar3 == (int *)0x0) {
    return (int *)0x0;
  }
  _DAT_00a6c520 = _DAT_00a6c520 + 1;
  _DAT_00a6c4d0 = piVar3;
  *piVar3 = *piVar3 + 1;
  piVar1 = piVar3 + -4;
  if (piVar3[-2] != -2) {
    FUN_006e86f0("GC object already tracked");
  }
  piVar3[-2] = -3;
  *piVar1 = (int)PTR_LOOP_00a1d558;
  piVar2 = *(int **)(PTR_LOOP_00a1d558 + 4);
  piVar3[-3] = (int)piVar2;
  *piVar2 = (int)piVar1;
  *(int **)(PTR_LOOP_00a1d558 + 4) = piVar1;
  return piVar3;
}

