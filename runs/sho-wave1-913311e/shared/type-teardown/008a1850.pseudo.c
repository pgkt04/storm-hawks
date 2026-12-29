
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a1850(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  uint uStack_4;
  
  puStack_8 = &LAB_0086b694;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -6);
  *unaff_FS_OFFSET = (int)&iStack_c;
  puRam00a692ac = &UNK_008c7808;
  uStack_4 = 1;
  FUN_00520c80(0xa692ac,uVar1);
  uStack_4 = uStack_4 & 0xffffff00;
  __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  puRam00a692ac = &UNK_008c7640;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

