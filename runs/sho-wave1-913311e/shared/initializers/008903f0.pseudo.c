
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008903f0(void)

{
  uint uVar1;
  uint *unaff_FS_OFFSET;
  uint uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0083555a;
  uStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_c;
  *unaff_FS_OFFSET = (uint)&uStack_c;
  uStack_4 = 0;
  FUN_00458e70(0x100);
  FUN_00694c8c(&UNK_0089dcf0);
  *unaff_FS_OFFSET = uVar1;
  return;
}

