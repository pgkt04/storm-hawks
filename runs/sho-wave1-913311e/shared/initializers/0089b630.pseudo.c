
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089b630(void)

{
  uint uVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00888a4a;
  uStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_c;
  *unaff_FS_OFFSET = &uStack_c;
  FUN_007f7720(uVar1);
  uStack_4 = 0;
  FUN_007f8410();
  FUN_00694c8c(&UNK_008a3180);
  *unaff_FS_OFFSET = uStack_c;
  return;
}

