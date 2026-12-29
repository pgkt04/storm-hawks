
void FUN_006f9810(int param_1)

{
  if (*(int *)(param_1 + 0xc) == 0) {
    FUN_006f2070("<built-in function %s>",**(undefined4 **)(param_1 + 8));
    return;
  }
  FUN_006f2070("<built-in method %s of %s object at %p>",**(undefined4 **)(param_1 + 8),
               *(undefined4 *)(*(int *)(*(int *)(param_1 + 0xc) + 4) + 0xc),*(int *)(param_1 + 0xc))
  ;
  return;
}

