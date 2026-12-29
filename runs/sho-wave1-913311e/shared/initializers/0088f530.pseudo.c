
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0088f530(void)

{
  uint uVar1;
  uint *unaff_FS_OFFSET;
  uint uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00831bca;
  uStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_c;
  *unaff_FS_OFFSET = (uint)&uStack_c;
  FUN_0081ddf0(&PTR_PTR_00a0d1b8);
  FUN_0081dfa0();
  PTR_PTR_00a0d1b8 = &UNK_008aa2d4;
  _DAT_00a0d1bc = 0;
  _DAT_00a0d1c4 = 0;
  _DAT_00a0d1c8 = 0;
  _DAT_00a0d1cc = 0;
  FUN_00694c8c(&UNK_0089d240);
  *unaff_FS_OFFSET = uVar1;
  return;
}

