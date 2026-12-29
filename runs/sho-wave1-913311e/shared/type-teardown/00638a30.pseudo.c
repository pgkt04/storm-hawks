
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00638a30(int param_1)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  undefined4 uVar4;
  int *unaff_FS_OFFSET;
  undefined1 auStack_4c [2];
  undefined1 auStack_4a [26];
  undefined1 auStack_30 [32];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  if (param_1 == 0) {
    param_1 = 0;
  }
  else {
    param_1 = param_1 + -4;
  }
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0086be32;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)auStack_4c;
  uVar2 = _DAT_00a14188 ^ (uint)(auStack_4c + -0xc);
  *unaff_FS_OFFSET = (int)&iStack_c;
  if ((*(int *)(param_1 + 0x1c) == 0) ||
     (*(int *)(param_1 + 0x20) - *(int *)(param_1 + 0x1c) >> 2 == 0)) {
    thunk_FUN_006ecac0(&UNK_008c7fc4);
  }
  else {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z(&UNK_008c7fc0,uVar2);
    puStack_8 = (undefined1 *)0x0;
    for (uVar2 = 0;
        (iVar1 = *(int *)(param_1 + 0x1c), iVar1 != 0 &&
        (uVar2 < (uint)(*(int *)(param_1 + 0x20) - iVar1 >> 2))); uVar2 = uVar2 + 1) {
      piVar3 = (int *)FUN_006dddb0(*(undefined4 *)(iVar1 + uVar2 * 4));
      if (piVar3 == (int *)0x0) {
        puStack_8 = (undefined1 *)0xffffffff;
        __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        goto LAB_00636bb4;
      }
      if (uVar2 != 0) {
        __Y__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAEAAV01_PBD_Z
                  (&DAT_008aa2d0);
      }
      uVar4 = FUN_006ecc50(piVar3);
      __Y__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAEAAV01_PBD_Z(uVar4);
      *piVar3 = *piVar3 + -1;
      if (*piVar3 == 0) {
        (**(code **)(piVar3[1] + 0x18))(piVar3);
      }
    }
    uVar4 = ____HDU__char_traits_D_std__V__allocator_D_1__std__YA_AV__basic_string_DU__char_traits_D_std__V__allocator_D_2__0_ABV10_PBD_Z
                      (auStack_4c,auStack_30,&UNK_008aa2c8);
    puStack_8._0_1_ = 1;
    FUN_00656cf0(uVar4);
    puStack_8 = (undefined1 *)((uint)puStack_8._1_3_ << 8);
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    puStack_8 = (undefined1 *)0xffffffff;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
LAB_00636bb4:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

