
void FUN_00750520(int param_1)

{
  if (*(int *)(param_1 + 8) == 0) {
    FUN_006f2070("<cell at %p: empty>",param_1);
    return;
  }
  FUN_006f2070("<cell at %p: %.80s object at %p>",param_1,
               *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + 4) + 0xc),*(int *)(param_1 + 8));
  return;
}

