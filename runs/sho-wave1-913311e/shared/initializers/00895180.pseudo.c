
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00895180(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  int iStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00852e3b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&iStack_10;
  *unaff_FS_OFFSET = (int)&iStack_c;
  iStack_10 = __2_YAPAXI_Z(0x44,uVar1);
  uStack_4 = 0;
  if (iStack_10 == 0) {
    _DAT_00a5b920 = 0;
  }
  else {
    _DAT_00a5b920 = FUN_00560960(4,4,0x40);
  }
  if (_DAT_00a5b920 != 0) {
    FUN_00401ad0();
  }
  FUN_00694c8c(&UNK_0089fa00);
  *unaff_FS_OFFSET = iStack_c;
  return;
}

