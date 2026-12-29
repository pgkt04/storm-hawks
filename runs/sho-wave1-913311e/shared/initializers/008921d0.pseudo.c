
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008921d0(void)

{
  uint uVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083f754;
  uStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_c;
  *unaff_FS_OFFSET = &uStack_c;
  FUN_005b62a0(uVar1);
  _DAT_00a57894 = &UNK_008b3c10;
  _DAT_00a578b0 = 0;
  DAT_00a578b4 = 0;
  DAT_00a578b5 = 0;
  _DAT_00a578bc = 0;
  _DAT_00a578c0 = 0;
  _DAT_00a578c4 = 0;
  FUN_00694c8c(&UNK_0089e620);
  *unaff_FS_OFFSET = uStack_c;
  return;
}

