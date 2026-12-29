
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089b970(void)

{
  uint uVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00889541;
  uStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_c;
  *unaff_FS_OFFSET = &uStack_c;
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z(&UNK_008abdd0,uVar1);
  puStack_8 = (undefined1 *)0x0;
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z("Vertical Cylinder");
  uStack_c = CONCAT31(uStack_c._1_3_,1);
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z();
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z("Sphere");
  FUN_00694c8c(&UNK_008a32a0);
  *unaff_FS_OFFSET = &UNK_0098ea38;
  return;
}

