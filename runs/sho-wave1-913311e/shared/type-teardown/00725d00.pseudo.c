
undefined4 FUN_00725d00(int param_1)

{
  if (*(int *)(param_1 + 8) == 0) {
    FUN_006e0f80(PTR_DAT_00a175e0,"uninitialized staticmethod object");
    return 0;
  }
  **(int **)(param_1 + 8) = **(int **)(param_1 + 8) + 1;
  return *(undefined4 *)(param_1 + 8);
}

