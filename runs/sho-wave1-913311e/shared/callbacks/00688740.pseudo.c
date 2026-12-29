
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00688740(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  int *unaff_FS_OFFSET;
  undefined1 auStack_5c [8];
  undefined4 uStack_54;
  char *pcStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  char *pcStack_44;
  char *pcStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  char acStack_2c [28];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_008776a9;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&uStack_34;
  uStack_3c = _DAT_00a14188 ^ (uint)(acStack_2c + -0xc);
  *unaff_FS_OFFSET = (int)&iStack_c;
  pcStack_40 = (char *)param_2;
  pcStack_44 = (char *)0x688779;
  iVar2 = FUN_006dfe20();
  if (iVar2 == 2) {
    pcStack_40 = (char *)0x68878f;
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    pcStack_40 = "() argument 1";
    pcStack_44 = acStack_2c;
    uStack_48 = 0;
    uStack_4c = param_2;
    uStack_4 = 0;
    pcStack_50 = (char *)0x6887a9;
    uStack_48 = FUN_006dfe60();
    uStack_4c = 0x6887b2;
    iVar2 = FUN_006583e0();
    if (iVar2 == 0) {
      pcStack_40 = "() argument 2";
      pcStack_44 = (char *)&uStack_34;
      uStack_48 = 1;
      uStack_4c = param_2;
      uStack_34 = 0;
      pcStack_50 = (char *)0x6887ec;
      uStack_48 = FUN_006dfe60();
      uStack_4c = 0x6887f5;
      iVar2 = FUN_006574a0();
      if (iVar2 == 0) {
        pcStack_40 = (char *)uStack_34;
        puStack_30 = auStack_5c;
        __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_ABV01__Z(acStack_2c);
        cVar1 = FUN_006885f0();
        uStack_4 = 0xffffffff;
        if (cVar1 != '\0') {
          _DAT_00a163b8 = _DAT_00a163b8 + 1;
          pcStack_40 = (undefined *)0x68883a;
          __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
          goto LAB_0068885c;
        }
      }
    }
    uStack_4 = 0xffffffff;
    pcStack_40 = (undefined *)0x6887cb;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
    pcStack_40 = "int";
    pcStack_44 = "std::string";
    uStack_48 = 2;
    uStack_4c = 2;
    pcStack_50 = "setGraphicsSetting";
    uStack_54 = 0x688859;
    FUN_00656d60();
  }
LAB_0068885c:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

