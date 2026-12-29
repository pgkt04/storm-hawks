
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00898500(void)

{
  uint uVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_008758aa;
  uStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_c;
  *unaff_FS_OFFSET = &uStack_c;
  FUN_00673020(uVar1);
  uStack_4 = 0;
  FUN_0067bc80();
  FUN_00694c8c(&UNK_008a1cc0);
  *unaff_FS_OFFSET = uStack_c;
  return;
}

