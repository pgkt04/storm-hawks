
int * FUN_006fdb20(int param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  
  piVar1 = *(int **)(param_1 + 8);
  if (piVar1 != (int *)0x0) {
    if (*(int *)(param_1 + 0xc) == piVar1[3]) {
      iVar3 = *(int *)(param_1 + 0x10);
      if ((-1 < iVar3) && (iVar3 <= piVar1[4])) {
        puVar4 = (undefined4 *)(piVar1[5] + 8 + iVar3 * 0xc);
        piVar2 = (int *)*puVar4;
        while( true ) {
          if (piVar2 != (int *)0x0) {
            *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + -1;
            *(int *)(param_1 + 0x10) = iVar3 + 1;
            *piVar2 = *piVar2 + 1;
            return piVar2;
          }
          iVar3 = iVar3 + 1;
          puVar4 = puVar4 + 3;
          if (piVar1[4] < iVar3) break;
          piVar2 = (int *)*puVar4;
        }
      }
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
      *(undefined4 *)(param_1 + 8) = 0;
      return (int *)0x0;
    }
    FUN_006e0f80(PTR_DAT_00a175e0,"dictionary changed size during iteration");
    *(undefined4 *)(param_1 + 0xc) = 0xffffffff;
  }
  return (int *)0x0;
}

