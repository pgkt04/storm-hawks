
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a1d90(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_008746d8;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  uStack_4 = 0;
  FUN_0068b620(uVar1);
  uStack_4 = 0xffffffff;
  if (iRam00a69bc4 != 0) {
    __3_YAXPAX_Z(iRam00a69bc4);
  }
  iRam00a69bc4 = 0;
  uRam00a69bc8 = 0;
  uRam00a69bcc = 0;
  FUN_007dd450();
  __3_YAXPAX_Z(_DAT_00a69bb8);
  _DAT_00a69bb8 = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

