
int * FUN_006fdbc0(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  int iVar6;
  
  piVar1 = *(int **)(param_1 + 8);
  piVar4 = *(int **)(param_1 + 0x14);
  if (piVar1 == (int *)0x0) {
    return (int *)0x0;
  }
  if (*(int *)(param_1 + 0xc) != piVar1[3]) {
    FUN_006e0f80(PTR_DAT_00a175e0,"dictionary changed size during iteration");
    *(undefined4 *)(param_1 + 0xc) = 0xffffffff;
    return (int *)0x0;
  }
  iVar6 = *(int *)(param_1 + 0x10);
  if (-1 < iVar6) {
    iVar2 = piVar1[4];
    iVar3 = piVar1[5];
    if (iVar6 <= iVar2) {
      piVar5 = (int *)(iVar3 + 8 + iVar6 * 0xc);
      do {
        if (*piVar5 != 0) break;
        iVar6 = iVar6 + 1;
        piVar5 = piVar5 + 3;
      } while (iVar6 <= iVar2);
    }
    *(int *)(param_1 + 0x10) = iVar6 + 1;
    if (iVar6 <= iVar2) {
      if (*piVar4 == 1) {
        *piVar4 = 2;
        *(int *)piVar4[3] = *(int *)piVar4[3] + -1;
        piVar1 = (int *)piVar4[3];
        if (*piVar1 == 0) {
          (**(code **)(piVar1[1] + 0x18))(piVar1);
        }
        *(int *)piVar4[4] = *(int *)piVar4[4] + -1;
        piVar1 = (int *)piVar4[4];
        if (*piVar1 == 0) {
          (**(code **)(piVar1[1] + 0x18))(piVar1);
        }
      }
      else {
        piVar4 = (int *)FUN_006dfd20(2);
        if (piVar4 == (int *)0x0) {
          return (int *)0x0;
        }
      }
      *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + -1;
      iVar3 = iVar3 + iVar6 * 0xc;
      piVar1 = *(int **)(iVar3 + 4);
      piVar5 = *(int **)(iVar3 + 8);
      *piVar1 = *piVar1 + 1;
      *piVar5 = *piVar5 + 1;
      piVar4[3] = (int)piVar1;
      piVar4[4] = (int)piVar5;
      return piVar4;
    }
  }
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  *(undefined4 *)(param_1 + 8) = 0;
  return (int *)0x0;
}

