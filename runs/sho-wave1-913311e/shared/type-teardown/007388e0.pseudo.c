
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_007388e0(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  
  piVar1 = *(int **)(param_1 + 8);
  if (piVar1 != (int *)0x0) {
    if (*(int *)(param_1 + 0xc) == piVar1[3]) {
      iVar4 = *(int *)(param_1 + 0x10);
      iVar2 = piVar1[4];
      iVar3 = piVar1[5];
      if (iVar4 <= iVar2) {
        piVar5 = (int *)(iVar3 + 4 + iVar4 * 8);
        do {
          if ((*piVar5 != 0) && (*piVar5 != _DAT_00a6df20)) break;
          iVar4 = iVar4 + 1;
          piVar5 = piVar5 + 2;
        } while (iVar4 <= iVar2);
      }
      *(int *)(param_1 + 0x10) = iVar4 + 1;
      if (iVar4 <= iVar2) {
        *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + -1;
        piVar1 = *(int **)(iVar3 + 4 + iVar4 * 8);
        *piVar1 = *piVar1 + 1;
        return piVar1;
      }
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
      *(undefined4 *)(param_1 + 8) = 0;
      return (int *)0x0;
    }
    FUN_006e0f80(PTR_DAT_00a175e0,"Set changed size during iteration");
    *(undefined4 *)(param_1 + 0xc) = 0xffffffff;
  }
  return (int *)0x0;
}

