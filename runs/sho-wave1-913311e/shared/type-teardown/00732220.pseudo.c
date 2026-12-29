
void FUN_00732220(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  
  if (*(int *)(param_1 + 0x40) != 0) {
    FUN_006fb590(param_1);
  }
  if ((*(int *)(param_1 + 8) != 0) && (*(int *)(param_1 + 0x14) != 0)) {
    uVar2 = FUN_00706be0();
    iVar3 = (**(code **)(param_1 + 0x14))(*(undefined4 *)(param_1 + 8));
    FUN_00706c20(uVar2);
    if (iVar3 == -1) {
      puVar4 = (undefined4 *)_errno();
      puVar5 = (undefined4 *)_errno();
      uVar2 = strerror(*puVar4);
      FUN_00716b20("close failed: [Errno %d] %s\n",*puVar5,uVar2);
    }
  }
  free(*(undefined4 *)(param_1 + 0x2c));
  piVar1 = *(int **)(param_1 + 0xc);
  if (piVar1 != (int *)0x0) {
    *piVar1 = *piVar1 + -1;
    piVar1 = *(int **)(param_1 + 0xc);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  piVar1 = *(int **)(param_1 + 0x10);
  if (piVar1 != (int *)0x0) {
    *piVar1 = *piVar1 + -1;
    piVar1 = *(int **)(param_1 + 0x10);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  piVar1 = *(int **)(param_1 + 0x3c);
  if (piVar1 != (int *)0x0) {
    *piVar1 = *piVar1 + -1;
    piVar1 = *(int **)(param_1 + 0x3c);
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  if (*(int *)(param_1 + 0x20) != 0) {
    free(*(int *)(param_1 + 0x20));
    *(undefined4 *)(param_1 + 0x20) = 0;
  }
  (**(code **)(*(int *)(param_1 + 4) + 0xa0))(param_1);
  return;
}

