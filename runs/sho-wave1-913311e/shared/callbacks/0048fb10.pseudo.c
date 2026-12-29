
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0048fb10(void)

{
  uint uVar1;
  int iVar2;
  int *unaff_FS_OFFSET;
  int iStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083b0fb;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&iStack_10;
  *unaff_FS_OFFSET = (int)&iStack_c;
  iStack_10 = __2_YAPAXI_Z(0x54,uVar1);
  uStack_4 = 0;
  if (iStack_10 != 0) {
    iVar2 = FUN_0048f900(0xa0e110);
    if (iVar2 != 0) {
      *unaff_FS_OFFSET = iStack_c;
      return iVar2 + 8;
    }
  }
  *unaff_FS_OFFSET = iStack_c;
  return 0;
}

