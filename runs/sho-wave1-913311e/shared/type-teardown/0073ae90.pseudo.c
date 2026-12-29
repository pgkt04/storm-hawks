
void FUN_0073ae90(int param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  
  puVar1 = *(undefined4 **)(param_1 + 0x24);
  piVar2 = *(int **)(param_1 + 0x2c);
  *(undefined4 *)(param_1 + 0x24) = 0;
  if (piVar2 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0x2c) = 0;
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
  }
  piVar2 = *(int **)(param_1 + 0x30);
  if (piVar2 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0x30) = 0;
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
  }
  piVar2 = *(int **)(param_1 + 0x34);
  if (piVar2 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0x34) = 0;
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
  }
  piVar2 = *(int **)(param_1 + 0x28);
  if (piVar2 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0x28) = 0;
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
  }
  iVar3 = *(int *)(param_1 + 0x10);
  puVar4 = (undefined4 *)(param_1 + 0x138);
  for (iVar3 = *(int *)(*(int *)(iVar3 + 0x2c) + 8) + *(int *)(*(int *)(iVar3 + 0x28) + 8) + -1 +
               *(int *)(iVar3 + 0xc); -1 < iVar3; iVar3 = iVar3 + -1) {
    piVar2 = (int *)*puVar4;
    if (piVar2 != (int *)0x0) {
      *puVar4 = 0;
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        (**(code **)(piVar2[1] + 0x18))(piVar2);
      }
    }
    puVar4 = puVar4 + 1;
  }
  if (puVar1 != (undefined4 *)0x0) {
    for (puVar4 = *(undefined4 **)(param_1 + 0x20); puVar4 < puVar1; puVar4 = puVar4 + 1) {
      piVar2 = (int *)*puVar4;
      if (piVar2 != (int *)0x0) {
        *puVar4 = 0;
        *piVar2 = *piVar2 + -1;
        if (*piVar2 == 0) {
          (**(code **)(piVar2[1] + 0x18))(piVar2);
        }
      }
    }
  }
  return;
}

