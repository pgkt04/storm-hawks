
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00897a00(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined4 uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0086ad0b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_10;
  *unaff_FS_OFFSET = (int)&iStack_c;
  _DAT_00a691e0 = __2_YAPAXI_Z(0x10,uVar1);
  if (_DAT_00a691e0 == 0) {
    _DAT_00a691e0 = 0;
    *unaff_FS_OFFSET = iStack_c;
    return;
  }
  *(undefined4 *)(_DAT_00a691e0 + 4) = 0;
  *(undefined4 *)(_DAT_00a691e0 + 8) = 0;
  *(undefined4 *)(_DAT_00a691e0 + 0xc) = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

