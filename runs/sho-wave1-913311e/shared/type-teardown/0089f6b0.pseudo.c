
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089f6b0(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0084ec08;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  uStack_4 = 0;
  FUN_0068b620(uVar1);
  uStack_4 = 0xffffffff;
  if (iRam00a5af14 != 0) {
    __3_YAXPAX_Z(iRam00a5af14);
  }
  iRam00a5af14 = 0;
  uRam00a5af18 = 0;
  uRam00a5af1c = 0;
  FUN_007dd450();
  __3_YAXPAX_Z(_DAT_00a5af08);
  _DAT_00a5af08 = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

