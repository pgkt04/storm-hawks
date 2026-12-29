
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00896a40(void)

{
  uint uVar1;
  uint uVar2;
  int *unaff_FS_OFFSET;
  undefined4 uStack_4c;
  int iStack_48;
  undefined1 auStack_30 [36];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0085ca9f;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_30 + -0x24);
  *unaff_FS_OFFSET = (int)&iStack_c;
  uVar2 = 0;
  uStack_4c = 0;
  iStack_48 = __2_YAPAXI_Z(0x7c,uVar1);
  uStack_4 = 0;
  if (iStack_48 == 0) {
    _DAT_00a62cc0 = 0;
  }
  else {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z
              ("TERRAIN_SPECULAR_ENABLE");
    puStack_8 = (undefined1 *)CONCAT31(puStack_8._1_3_,1);
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z("TERRAIN_SPECULAR");
    uVar2 = 3;
    iStack_c = 2;
    _DAT_00a62cc0 = FUN_005c2240(&uStack_4c,auStack_30,FUN_005b3fb0);
  }
  uStack_4 = 3;
  if ((uVar2 & 2) != 0) {
    uVar2 = uVar2 & 0xfffffffd;
    uStack_4c = uVar2;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  uStack_4 = 0xffffffff;
  if ((uVar2 & 1) != 0) {
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  *unaff_FS_OFFSET = iStack_c;
  return;
}

