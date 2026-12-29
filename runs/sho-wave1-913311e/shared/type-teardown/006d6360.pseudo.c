
undefined4 FUN_006d6360(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0xac);
  if (piVar1 != (int *)0x0) {
    *(undefined4 *)(param_1 + 0xac) = 0;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  return 0;
}

