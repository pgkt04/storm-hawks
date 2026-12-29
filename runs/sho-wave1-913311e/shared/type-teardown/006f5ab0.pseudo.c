
int * FUN_006f5ab0(int param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = *(int *)(param_1 + 8);
  piVar2 = *(int **)(param_1 + 0xc);
  if ((-1 < iVar1) && (iVar1 < piVar2[2])) {
    piVar2 = *(int **)(piVar2[3] + iVar1 * 4);
    *(int *)(param_1 + 8) = iVar1 + -1;
    *piVar2 = *piVar2 + 1;
    return piVar2;
  }
  *(undefined4 *)(param_1 + 8) = 0xffffffff;
  if (piVar2 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0xc) = 0;
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
  }
  return (int *)0x0;
}

