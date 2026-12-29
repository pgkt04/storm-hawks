
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00899610(void)

{
  int *unaff_FS_OFFSET;
  uint uStack_2c;
  undefined1 auStack_28 [16];
  int iStack_18;
  undefined4 uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0087cdd9;
  iStack_c = *unaff_FS_OFFSET;
  uStack_2c = _DAT_00a14188 ^ (uint)auStack_28;
  *unaff_FS_OFFSET = (int)&iStack_c;
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z("gui/mouse_cursors.xml")
  ;
  puStack_8 = (undefined1 *)0x0;
  FUN_007b2c20("gui/cursorsDefinitions",&uStack_2c);
  uStack_10 = 0xffffffff;
  __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  FUN_00694c8c(&UNK_008a2660);
  *unaff_FS_OFFSET = iStack_18;
  return;
}

