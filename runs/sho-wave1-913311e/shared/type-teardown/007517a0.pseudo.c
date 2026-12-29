
void FUN_007517a0(int param_1)

{
  char *pcVar1;
  
  pcVar1 = "read-only";
  if (*(int *)(param_1 + 0x18) == 0) {
    pcVar1 = "read-write";
  }
  if (*(int *)(param_1 + 8) == 0) {
    FUN_006f2070("<%s buffer ptr %p, size %zd at %p>",pcVar1,*(undefined4 *)(param_1 + 0xc),
                 *(undefined4 *)(param_1 + 0x10),param_1);
    return;
  }
  FUN_006f2070("<%s buffer for %p, size %zd, offset %zd at %p>",pcVar1,*(int *)(param_1 + 8),
               *(undefined4 *)(param_1 + 0x10),*(undefined4 *)(param_1 + 0x14),param_1);
  return;
}

