
int * FUN_006f59b0(int param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = *(int **)(param_1 + 0xc);
  if (piVar1 != (int *)0x0) {
    iVar2 = *(int *)(param_1 + 8);
    if (iVar2 < piVar1[2]) {
      piVar1 = *(int **)(piVar1[3] + iVar2 * 4);
      *(int *)(param_1 + 8) = iVar2 + 1;
      *piVar1 = *piVar1 + 1;
      return piVar1;
    }
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  return (int *)0x0;
}

