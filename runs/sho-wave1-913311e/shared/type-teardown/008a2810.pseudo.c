
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a2810(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0087e878;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  uStack_4 = 0;
  FUN_0068b620(uVar1);
  uStack_4 = 0xffffffff;
  if (iRam00a6bf44 != 0) {
    __3_YAXPAX_Z(iRam00a6bf44);
  }
  iRam00a6bf44 = 0;
  uRam00a6bf48 = 0;
  uRam00a6bf4c = 0;
  FUN_007dd450();
  __3_YAXPAX_Z(_DAT_00a6bf38);
  _DAT_00a6bf38 = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

