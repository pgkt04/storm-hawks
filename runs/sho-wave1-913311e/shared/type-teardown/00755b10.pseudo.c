
void FUN_00755b10(int param_1)

{
  if (*(int *)(param_1 + 8) == 0) {
    if (*(int *)(param_1 + 0xc) == 1) {
      FUN_006f2070("xrange(%ld)",*(undefined4 *)(param_1 + 0x10));
      return;
    }
  }
  else if (*(int *)(param_1 + 0xc) == 1) {
    FUN_006f2070("xrange(%ld, %ld)",*(int *)(param_1 + 8),
                 *(int *)(param_1 + 0x10) + *(int *)(param_1 + 8));
    return;
  }
  FUN_006f2070("xrange(%ld, %ld, %ld)",*(int *)(param_1 + 8),
               *(int *)(param_1 + 0x10) * *(int *)(param_1 + 0xc) + *(int *)(param_1 + 8),
               *(int *)(param_1 + 0xc));
  return;
}

