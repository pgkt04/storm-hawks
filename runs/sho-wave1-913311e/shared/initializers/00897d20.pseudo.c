
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00897d20(void)

{
  uint uVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0087018a;
  uStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_c;
  *unaff_FS_OFFSET = &uStack_c;
  uStack_4 = 0;
  FUN_0062eb60(0xa11dfc,uVar1);
  FUN_00694c8c(&UNK_008a1790);
  *unaff_FS_OFFSET = uStack_c;
  return;
}

