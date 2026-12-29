
int FUN_006e0d60(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  
  if (param_1[1] != 0xa16588) {
    iVar3 = FUN_006d5670(param_1[1],0xa16588);
    if (iVar3 == 0) {
      FUN_006e1dc0("..\\Objects\\tupleobject.c",0x36f);
      return 0;
    }
  }
  iVar3 = FUN_006fef30(0xa166a0);
  if (iVar3 == 0) {
    return 0;
  }
  *(undefined4 *)(iVar3 + 8) = 0;
  *param_1 = *param_1 + 1;
  *(int **)(iVar3 + 0xc) = param_1;
  puVar1 = (undefined4 *)(iVar3 + -0x10);
  if (*(int *)(iVar3 + -8) != -2) {
    FUN_006e86f0("GC object already tracked");
  }
  *(undefined4 *)(iVar3 + -8) = 0xfffffffd;
  *puVar1 = PTR_LOOP_00a1d558;
  piVar2 = *(int **)(PTR_LOOP_00a1d558 + 4);
  *(int **)(iVar3 + -0xc) = piVar2;
  *piVar2 = (int)puVar1;
  *(undefined4 **)(PTR_LOOP_00a1d558 + 4) = puVar1;
  return iVar3;
}

