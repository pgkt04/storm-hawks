
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00450130(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStack_9c [2];
  undefined1 auStack_9a [54];
  undefined1 auStack_64 [28];
  undefined1 auStack_48 [28];
  undefined1 auStack_2c [28];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  puStack_8 = &LAB_008346c6;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)auStack_9c;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_9c + -4);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006dfe20(param_2,uVar1);
  if (iVar2 == 4) {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    iStack_4 = 0;
    uVar3 = FUN_006dfe60(param_2,0,auStack_64,"() argument 1");
    iVar2 = FUN_006583e0(uVar3);
    if (iVar2 == 0) {
      __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      iStack_4._0_1_ = 1;
      uVar3 = FUN_006dfe60(param_2,1,auStack_48,"() argument 2");
      iVar2 = FUN_006583e0(uVar3);
      if (iVar2 == 0) {
        FUN_00450070();
        iStack_4._0_1_ = 2;
        uVar3 = FUN_006dfe60(param_2,2,auStack_9c,"() argument 3");
        iVar2 = FUN_0068d850(uVar3);
        if (iVar2 == 0) {
          __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
          iStack_4._0_1_ = 3;
          uVar3 = FUN_006dfe60(param_2,3,auStack_2c,"() argument 4");
          iVar2 = FUN_006583e0(uVar3);
          if (iVar2 == 0) {
            FUN_0044d610(auStack_9c,auStack_2c);
            _DAT_00a163b8 = _DAT_00a163b8 + 1;
            iStack_4._0_1_ = 2;
            __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
            iStack_4._0_1_ = 1;
            FUN_004500e0();
            iStack_4 = (uint)iStack_4._1_3_ << 8;
            __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
            iStack_4 = 0xffffffff;
            __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
            goto LAB_0045033f;
          }
          iStack_4._0_1_ = 2;
          __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        }
        iStack_4._0_1_ = 1;
        FUN_004500e0();
      }
      iStack_4 = (uint)iStack_4._1_3_ << 8;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    }
    iStack_4 = 0xffffffff;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
    FUN_00656d60("createTranslationOverrideAnim",4,4,"std::string","std::string","MyFunkySequence",
                 "std::string");
  }
LAB_0045033f:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

