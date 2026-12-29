
undefined4 FUN_006f3150(int param_1)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = *(int *)(param_1 + 0xc);
  if (iVar1 != 0) {
    iVar2 = *(int *)(param_1 + 8);
    *(undefined4 *)(param_1 + 8) = 0;
    *(undefined4 *)(param_1 + 0xc) = 0;
    *(undefined4 *)(param_1 + 0x10) = 0;
    while (iVar2 = iVar2 + -1, -1 < iVar2) {
      if (*(int *)(iVar1 + iVar2 * 4) != 0) {
        piVar3 = *(int **)(iVar1 + iVar2 * 4);
        *piVar3 = *piVar3 + -1;
        piVar3 = *(int **)(iVar1 + iVar2 * 4);
        if (*piVar3 == 0) {
          (**(code **)(piVar3[1] + 0x18))(piVar3);
        }
      }
    }
    free(iVar1);
  }
  return 0;
}

