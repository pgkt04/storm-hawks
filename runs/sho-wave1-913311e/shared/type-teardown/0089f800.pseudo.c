
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089f800(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_00850698;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  uStack_4 = 0;
  FUN_0068b620(uVar1);
  uStack_4 = 0xffffffff;
  if (iRam00a5b344 != 0) {
    __3_YAXPAX_Z(iRam00a5b344);
  }
  iRam00a5b344 = 0;
  uRam00a5b348 = 0;
  uRam00a5b34c = 0;
  FUN_007dd450();
  __3_YAXPAX_Z(_DAT_00a5b338);
  _DAT_00a5b338 = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

