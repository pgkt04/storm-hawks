
void FUN_0074faf0(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  
  piVar2 = param_1 + -4;
  param_1[-2] = -2;
  *(int *)param_1[-3] = param_1[-4];
  *(int *)(*piVar2 + 4) = param_1[-3];
  *piVar2 = 0;
  if (param_1[4] != 0) {
    FUN_006fb590(param_1);
  }
  if (param_1[-2] != -2) {
    FUN_006e86f0("GC object already tracked");
  }
  param_1[-2] = -3;
  *piVar2 = (int)PTR_LOOP_00a1d558;
  puVar1 = *(undefined4 **)(PTR_LOOP_00a1d558 + 4);
  param_1[-3] = (int)puVar1;
  *puVar1 = piVar2;
  *(int **)(PTR_LOOP_00a1d558 + 4) = piVar2;
  if (((param_1[2] != 0) && (*(int *)(param_1[2] + 0x24) != 0)) &&
     ((**(code **)(param_1[1] + 0xbc))(param_1), 0 < *param_1)) {
    return;
  }
  param_1[-2] = -2;
  *(int *)param_1[-3] = *piVar2;
  *(int *)(*piVar2 + 4) = param_1[-3];
  *piVar2 = 0;
  piVar2 = (int *)param_1[2];
  if (piVar2 != (int *)0x0) {
    param_1[2] = 0;
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
  }
  FUN_006fefd0(param_1);
  return;
}

