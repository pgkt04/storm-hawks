
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_005322a0(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 unaff_EDI;
  int *unaff_FS_OFFSET;
  undefined1 auStack_60 [8];
  undefined4 uStack_58;
  char *pcStack_54;
  undefined4 uStack_50;
  undefined1 *puStack_4c;
  undefined1 **ppuStack_48;
  char *pcStack_44;
  undefined4 uStack_40;
  undefined1 *puStack_34;
  undefined1 auStack_30 [32];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0084d909;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&puStack_34;
  uStack_40 = _DAT_00a14188 ^ (uint)(auStack_30 + -0xc);
  *unaff_FS_OFFSET = (int)&iStack_c;
  pcStack_44 = (char *)param_2;
  ppuStack_48 = (undefined1 **)0x5322da;
  uVar1 = FUN_006dfe20();
  if (uVar1 < 3) {
    puStack_34 = (undefined1 *)((uint)puStack_34 & 0xffffff00);
    if (0 < (int)uVar1) {
      pcStack_44 = "() argument 1 optionally";
      ppuStack_48 = &puStack_34;
      puStack_4c = (undefined1 *)0x0;
      uStack_50 = param_2;
      pcStack_54 = (char *)0x532304;
      puStack_4c = (undefined1 *)FUN_006dfe60();
      uStack_50 = 0x53230d;
      iVar2 = FUN_00656570();
      if (iVar2 != 0) goto LAB_005323c5;
    }
    pcStack_44 = "";
    ppuStack_48 = (undefined1 **)0x532323;
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z();
    puStack_8 = (undefined1 *)0x0;
    if (1 < (int)uVar1) {
      ppuStack_48 = (undefined1 **)0x8a8ecc;
      puStack_4c = auStack_30;
      uStack_50 = 1;
      pcStack_54 = (char *)param_2;
      uStack_58 = 0x532342;
      uStack_50 = FUN_006dfe60();
      pcStack_54 = (char *)0x53234b;
      iVar2 = FUN_006583e0();
      if (iVar2 != 0) {
        puStack_8 = (undefined1 *)0xffffffff;
        ppuStack_48 = (undefined1 **)0x532364;
        __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        goto LAB_005323c5;
      }
    }
    puStack_34 = auStack_60;
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_ABV01__Z(auStack_30);
    FUN_00532200(unaff_EDI);
    iStack_c = -1;
    puStack_4c = (undefined1 *)0x5323a6;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
    pcStack_44 = "std::string";
    ppuStack_48 = (undefined1 **)&UNK_008ab758;
    puStack_4c = (undefined1 *)0x2;
    uStack_50 = 0;
    pcStack_54 = "FootTrigger";
    uStack_58 = 0x5323c2;
    FUN_00656d60();
  }
LAB_005323c5:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

