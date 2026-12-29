
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * FUN_00725ba0(int param_1,int param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  undefined4 *puVar6;
  
  piVar3 = *(int **)(param_1 + 8);
  if (piVar3 == (int *)0x0) {
    FUN_006e0f80(PTR_DAT_00a175e0,"uninitialized classmethod object");
    return (undefined4 *)0x0;
  }
  if (param_3 == (int *)0x0) {
    param_3 = *(int **)(param_2 + 4);
  }
  piVar4 = (int *)param_3[1];
  iVar5 = FUN_006df870(piVar3);
  puVar6 = _DAT_00a6d37c;
  if (iVar5 == 0) {
    FUN_006e1dc0("..\\Objects\\classobject.c",0x885);
    return (undefined4 *)0x0;
  }
  if (_DAT_00a6d37c == (undefined4 *)0x0) {
    puVar6 = (undefined4 *)FUN_006fef30(0xa1ed20);
    if (puVar6 == (undefined4 *)0x0) {
      return (undefined4 *)0x0;
    }
  }
  else {
    puVar1 = _DAT_00a6d37c + 1;
    _DAT_00a6d37c = (undefined4 *)_DAT_00a6d37c[3];
    *puVar1 = 0xa1ed20;
    *puVar6 = 1;
  }
  puVar6[5] = 0;
  *piVar3 = *piVar3 + 1;
  puVar6[2] = piVar3;
  if (param_3 != (int *)0x0) {
    *param_3 = *param_3 + 1;
  }
  puVar6[3] = param_3;
  if (piVar4 != (int *)0x0) {
    *piVar4 = *piVar4 + 1;
  }
  puVar1 = puVar6 + -4;
  puVar6[4] = piVar4;
  if (puVar6[-2] != -2) {
    FUN_006e86f0("GC object already tracked");
  }
  puVar6[-2] = 0xfffffffd;
  *puVar1 = PTR_LOOP_00a1d558;
  puVar2 = *(undefined4 **)(PTR_LOOP_00a1d558 + 4);
  puVar6[-3] = puVar2;
  *puVar2 = puVar1;
  *(undefined4 **)(PTR_LOOP_00a1d558 + 4) = puVar1;
  return puVar6;
}

