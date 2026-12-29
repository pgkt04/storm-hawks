
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00814e20(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int *unaff_FS_OFFSET;
  undefined4 uStack_30;
  int aiStack_2c [6];
  int iStack_14;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0088c574;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(aiStack_2c + -2);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006e7c80(param_2,&UNK_008b22ac,&uStack_30,uVar1);
  if (iVar2 != 0) {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z(uStack_30);
    puStack_8 = (undefined1 *)0x0;
    FUN_008113a0(aiStack_2c);
    iVar2 = FUN_008138e0();
    iStack_c = -1;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    if (iVar2 == 0) {
      uVar3 = FUN_00811750();
      *unaff_FS_OFFSET = iStack_14;
      return uVar3;
    }
    aiStack_2c[0] = __2_YAPAXI_Z(0x20);
    uStack_4 = 1;
    if (aiStack_2c[0] != 0) {
      uVar3 = FUN_00814620(iVar2,0xa536d0);
      *unaff_FS_OFFSET = iStack_14;
      return uVar3;
    }
  }
  *unaff_FS_OFFSET = iStack_c;
  return 0;
}

