
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0068e9c0(void)

{
  int iVar1;
  int *unaff_FS_OFFSET;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0087861b;
  iStack_c = *unaff_FS_OFFSET;
  uStack_1c = _DAT_00a14188 ^ (int)register0x00000010 - 0x18U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  uStack_20 = 0xc;
  uStack_24 = 0x68e9eb;
  iVar1 = __2_YAPAXI_Z();
  uStack_4 = 0;
  if (iVar1 != 0) {
    uStack_20 = 0xa13758;
    FUN_004048c0(&uStack_24);
    FUN_004028e0();
    FUN_00680400();
  }
  *unaff_FS_OFFSET = iStack_c;
  return;
}

