
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00747410(int param_1)

{
  undefined1 auStack_104 [256];
  uint uStack_4;
  
  uStack_4 = _DAT_00a14188 ^ (uint)auStack_104;
  FUN_00724fe0(auStack_104,0x100,"<symtable entry %.100s(%ld), line %d>",
               *(int *)(param_1 + 0x10) + 0x14,*(undefined4 *)(*(int *)(param_1 + 8) + 8),
               *(undefined4 *)(param_1 + 0x28));
  FUN_006ecac0(auStack_104);
  FUN_00694b8e();
  return;
}

