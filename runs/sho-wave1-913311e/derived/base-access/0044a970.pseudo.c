
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0044a970(void)

{
  uint uVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_00833cce;
  uStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_c;
  *unaff_FS_OFFSET = &uStack_c;
  if ((_DAT_00a55cd0 & 1) == 0) {
    _DAT_00a55cd0 = _DAT_00a55cd0 | 1;
    uStack_4 = 0;
    FUN_0044a830(uVar1);
    FUN_00694c8c(&UNK_0089d5a0);
  }
  *unaff_FS_OFFSET = uStack_c;
  return 0xa55c58;
}

