
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089d3c0(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_008324c8;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -6);
  *unaff_FS_OFFSET = (int)&iStack_c;
  uStack_4 = 0;
  __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ(uVar1);
  uStack_4 = 0xffffffff;
  FUN_00657370();
  *unaff_FS_OFFSET = iStack_c;
  return;
}

