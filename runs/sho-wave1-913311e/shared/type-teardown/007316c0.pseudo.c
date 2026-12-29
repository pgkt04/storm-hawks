
int * FUN_007316c0(int *param_1)

{
  if (param_1[2] == 0) {
    FUN_006e0f80(PTR_DAT_00a17e2c,"I/O operation on closed file");
    return (int *)0x0;
  }
  *param_1 = *param_1 + 1;
  return param_1;
}

