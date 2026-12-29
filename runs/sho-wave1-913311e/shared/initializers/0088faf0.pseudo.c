
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0088faf0(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  int iStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00833fa8;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&iStack_10;
  *unaff_FS_OFFSET = (int)&iStack_c;
  FUN_0081ddf0(&PTR_PTR_00a0d580,uVar1);
  FUN_0081dfa0();
  _DAT_00a0d584 = 0;
  _DAT_00a0d58c = 0;
  _DAT_00a0d590 = 0;
  _DAT_00a0d594 = 0;
  PTR_PTR_00a0d580 = &UNK_008ac2b0;
  FUN_00694c8c(&UNK_0089d550);
  *unaff_FS_OFFSET = iStack_10;
  return;
}

