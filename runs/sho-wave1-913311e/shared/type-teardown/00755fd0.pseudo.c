
int FUN_00755fd0(int param_1)

{
  int *piVar1;
  int iVar2;
  
  if (-1 < *(int *)(param_1 + 8)) {
    iVar2 = FUN_00703180(*(undefined4 *)(param_1 + 0xc),*(int *)(param_1 + 8));
    if (iVar2 != 0) {
      *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + -1;
      return iVar2;
    }
    iVar2 = FUN_006e1110(PTR_DAT_00a17ca4);
    if (iVar2 == 0) {
      iVar2 = FUN_006e1110(PTR_DAT_00a16d00);
      if (iVar2 == 0) goto LAB_0075601e;
    }
    FUN_006e1160();
  }
LAB_0075601e:
  piVar1 = *(int **)(param_1 + 0xc);
  *(undefined4 *)(param_1 + 8) = 0xffffffff;
  if (piVar1 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0xc) = 0;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  return 0;
}

