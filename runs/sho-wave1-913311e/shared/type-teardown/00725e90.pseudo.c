
int FUN_00725e90(int param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = *(int **)(param_1 + 0xc);
  if (piVar1 != (int *)0x0) {
    iVar2 = FUN_00703180(piVar1,*(undefined4 *)(param_1 + 8));
    if (iVar2 != 0) {
      *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
      return iVar2;
    }
    iVar2 = FUN_006e1110(PTR_DAT_00a17ca4);
    if ((iVar2 == 0) && (iVar2 = FUN_006e1110(PTR_DAT_00a16d00), iVar2 == 0)) {
      return 0;
    }
    FUN_006e1160();
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  return 0;
}

