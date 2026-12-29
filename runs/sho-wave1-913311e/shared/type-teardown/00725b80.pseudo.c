
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * FUN_00725b80(int *param_1,int *param_2,int *param_3)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  
  if (param_2 == (int *)&DAT_00a163b8) {
    param_2 = (int *)0x0;
  }
  iVar3 = FUN_006df870(param_1);
  puVar4 = _DAT_00a6d37c;
  if (iVar3 == 0) {
    FUN_006e1dc0("..\\Objects\\classobject.c",0x885);
    return (undefined4 *)0x0;
  }
  if (_DAT_00a6d37c == (undefined4 *)0x0) {
    puVar4 = (undefined4 *)FUN_006fef30(0xa1ed20);
    if (puVar4 == (undefined4 *)0x0) {
      return (undefined4 *)0x0;
    }
  }
  else {
    puVar1 = _DAT_00a6d37c + 1;
    _DAT_00a6d37c = (undefined4 *)_DAT_00a6d37c[3];
    *puVar1 = 0xa1ed20;
    *puVar4 = 1;
  }
  puVar4[5] = 0;
  *param_1 = *param_1 + 1;
  puVar4[2] = param_1;
  if (param_2 != (int *)0x0) {
    *param_2 = *param_2 + 1;
  }
  puVar4[3] = param_2;
  if (param_3 != (int *)0x0) {
    *param_3 = *param_3 + 1;
  }
  puVar1 = puVar4 + -4;
  puVar4[4] = param_3;
  if (puVar4[-2] != -2) {
    FUN_006e86f0("GC object already tracked");
  }
  puVar4[-2] = 0xfffffffd;
  *puVar1 = PTR_LOOP_00a1d558;
  puVar2 = *(undefined4 **)(PTR_LOOP_00a1d558 + 4);
  puVar4[-3] = puVar2;
  *puVar2 = puVar1;
  *(undefined4 **)(PTR_LOOP_00a1d558 + 4) = puVar1;
  return puVar4;
}

