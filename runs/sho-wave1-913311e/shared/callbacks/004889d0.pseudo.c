
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004889d0(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *unaff_FS_OFFSET;
  undefined4 uStack_4c;
  undefined1 auStack_48 [28];
  undefined1 auStack_2c [28];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  uint uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083a062;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&uStack_4c;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_48 + -0x10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006dfe20(param_2,uVar1);
  if (1 < iVar2 - 2U) {
    FUN_00656d60("chunkInhabitant",2,3,"std::string","std::string","SpaceID");
    goto LAB_00488b2d;
  }
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  uStack_4 = 0;
  uVar3 = FUN_006dfe60(param_2,0,auStack_48,"() argument 1");
  iVar4 = FUN_006583e0(uVar3);
  if (iVar4 == 0) {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    uStack_4 = CONCAT31(uStack_4._1_3_,1);
    uVar3 = FUN_006dfe60(param_2,1,auStack_2c,"() argument 2");
    iVar4 = FUN_006583e0(uVar3);
    if (iVar4 == 0) {
      uStack_4c = 0;
      if (2 < iVar2) {
        uVar3 = FUN_006dfe60(param_2,2,&uStack_4c,"() argument 3 optionally");
        iVar2 = FUN_0041f2d0(uVar3);
        if (iVar2 != 0) goto LAB_00488a7e;
      }
      FUN_00488840(auStack_48,auStack_2c,uStack_4c);
      uStack_4 = uStack_4 & 0xffffff00;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      uStack_4 = 0xffffffff;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      goto LAB_00488b2d;
    }
LAB_00488a7e:
    uStack_4 = uStack_4 & 0xffffff00;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  uStack_4 = 0xffffffff;
  __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
LAB_00488b2d:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

