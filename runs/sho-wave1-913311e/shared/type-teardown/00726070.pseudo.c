
int * FUN_00726070(int param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  if ((*(int *)(param_1 + 8) != 0) && (piVar1 = (int *)FUN_006dfd20(0), piVar1 != (int *)0x0)) {
    piVar2 = (int *)FUN_00703710(*(undefined4 *)(param_1 + 8),piVar1,0);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    if (piVar2 == (int *)0x0) {
      iVar3 = FUN_006e1110(PTR_DAT_00a16d00);
      if (iVar3 == 0) {
        return (int *)0x0;
      }
      FUN_006e1160();
    }
    else {
      iVar3 = FUN_006df5a0(piVar2,*(undefined4 *)(param_1 + 0xc),2);
      if (iVar3 == 0) {
        return piVar2;
      }
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        (**(code **)(piVar2[1] + 0x18))(piVar2);
      }
      if (iVar3 < 1) {
        return (int *)0x0;
      }
    }
    piVar1 = *(int **)(param_1 + 8);
    if (piVar1 != (int *)0x0) {
      *(undefined4 *)(param_1 + 8) = 0;
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
    }
    piVar1 = *(int **)(param_1 + 0xc);
    if (piVar1 != (int *)0x0) {
      *(undefined4 *)(param_1 + 0xc) = 0;
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
    }
  }
  return (int *)0x0;
}

