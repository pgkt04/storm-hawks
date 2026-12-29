
int * FUN_00732d20(int param_1)

{
  int *piVar1;
  
  if (*(int *)(param_1 + 8) == 0) {
    FUN_006e0f80(PTR_DAT_00a17e2c,"I/O operation on closed file");
    return (int *)0x0;
  }
  piVar1 = (int *)func_0x00732c20(param_1,0,0x2000);
  if (piVar1 != (int *)0x0) {
    if (piVar1[2] != 0) {
      return piVar1;
    }
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
  }
  return (int *)0x0;
}

