
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004e4ac0(undefined4 param_1,char *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *unaff_FS_OFFSET;
  char *pcStack_44;
  undefined4 uStack_40;
  char *pcStack_34;
  undefined1 *puStack_30;
  undefined1 auStack_2c [28];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  puStack_8 = &LAB_00844841;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&pcStack_34;
  uStack_40 = _DAT_00a14188 ^ (uint)(auStack_2c + -0x10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  pcStack_44 = param_2;
  iVar1 = FUN_006dfe20();
  if (iVar1 == 2) {
    pcStack_44 = (char *)0x4e4b10;
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    pcStack_44 = "() argument 1";
    iStack_4 = 0;
    uVar2 = FUN_006dfe60(param_2,0,auStack_2c);
    iVar1 = FUN_006583e0(uVar2);
    if (iVar1 == 0) {
      pcStack_34 = (char *)0x0;
      pcStack_44 = "() argument 2";
      iStack_4._0_1_ = 1;
      uVar2 = FUN_006dfe60(param_2,1,&pcStack_34);
      iVar1 = FUN_006a56f0(uVar2);
      if (iVar1 == 0) {
        puStack_30 = (undefined1 *)&pcStack_44;
        pcStack_44 = pcStack_34;
        if (pcStack_34 != (char *)0x0) {
          *(int *)(pcStack_34 + 4) = *(int *)(pcStack_34 + 4) + 1;
        }
        FUN_004e4a20(auStack_2c);
        _DAT_00a163b8 = _DAT_00a163b8 + 1;
        iStack_4 = (uint)iStack_4._1_3_ << 8;
        pcStack_44 = (char *)0x4e4bbf;
        FUN_0043b810();
        iStack_4 = 0xffffffff;
        pcStack_44 = (char *)0x4e4bd1;
        __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        goto LAB_004e4bf3;
      }
      iStack_4 = (uint)iStack_4._1_3_ << 8;
      pcStack_44 = (char *)0x4e4b6f;
      FUN_0043b810();
    }
    iStack_4 = 0xffffffff;
    pcStack_44 = (char *)0x4e4b81;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
    pcStack_44 = "PyTextureProviderPtr";
    FUN_00656d60("addTextureFeed",2,2,"std::string");
  }
LAB_004e4bf3:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

