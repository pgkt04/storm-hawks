
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a2e50(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_00886208;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  uStack_4 = 0;
  FUN_0068b620(uVar1);
  uStack_4 = 0xffffffff;
  if (iRam00a6fd14 != 0) {
    __3_YAXPAX_Z(iRam00a6fd14);
  }
  iRam00a6fd14 = 0;
  uRam00a6fd18 = 0;
  uRam00a6fd1c = 0;
  FUN_007dd450();
  __3_YAXPAX_Z(_DAT_00a6fd08);
  _DAT_00a6fd08 = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

