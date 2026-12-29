
uint FUN_00705740(int param_1,int param_2)

{
  if (*(int *)(param_1 + 8) < *(int *)(param_2 + 8)) {
    return 0xffffffff;
  }
  return (uint)(*(int *)(param_2 + 8) < *(int *)(param_1 + 8));
}

