
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00895f30(void)

{
  int *unaff_FS_OFFSET;
  uint uStack_2c;
  undefined1 auStack_28 [12];
  int iStack_1c;
  undefined4 uStack_14;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00857879;
  iStack_c = *unaff_FS_OFFSET;
  uStack_2c = _DAT_00a14188 ^ (uint)auStack_28;
  *unaff_FS_OFFSET = (int)&iStack_c;
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z("water");
  puStack_8 = (undefined1 *)0x0;
  FUN_0059ce00(&uStack_2c,0,FUN_00585f70);
  uStack_14 = 0xffffffff;
  __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  *unaff_FS_OFFSET = iStack_1c;
  return;
}

