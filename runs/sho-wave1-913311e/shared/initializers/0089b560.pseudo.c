
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089b560(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  int iStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00888a1b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&iStack_10;
  *unaff_FS_OFFSET = (int)&iStack_c;
  iStack_10 = _aligned_malloc(0x2e8,0x10,uVar1);
  uStack_4 = 0;
  if (iStack_10 == 0) {
    _DAT_00a7019c = 0;
  }
  else {
    _DAT_00a7019c = FUN_007f7330();
  }
  if (_DAT_00a7019c != 0) {
    *(int *)(_DAT_00a7019c + 4) = *(int *)(_DAT_00a7019c + 4) + 1;
  }
  FUN_00694c8c(&UNK_008a30d0);
  *unaff_FS_OFFSET = iStack_c;
  return;
}

