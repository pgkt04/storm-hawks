
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0068ed10(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *unaff_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 auStack_2c [28];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_008786e9;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&uStack_30;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_2c + -0xc);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006dfe20(param_2,uVar1);
  if (1 < iVar2 - 1U) {
    FUN_00656d60("purge",1,2,"std::string",&UNK_008ab758);
    goto LAB_0068ee1d;
  }
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  uStack_4 = 0;
  uVar3 = FUN_006dfe60(param_2,0,auStack_2c,"() argument 1");
  iVar4 = FUN_006583e0(uVar3);
  if (iVar4 == 0) {
    uStack_30 = uStack_30 & 0xffffff00;
    if (1 < iVar2) {
      uVar3 = FUN_006dfe60(param_2,1,&uStack_30,"() argument 2 optionally");
      iVar2 = FUN_00656570(uVar3);
      if (iVar2 != 0) goto LAB_0068ed8f;
    }
    FUN_0068ecb0(uStack_30);
    _DAT_00a163b8 = _DAT_00a163b8 + 1;
    uStack_4 = 0xffffffff;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
LAB_0068ed8f:
    uStack_4 = 0xffffffff;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
LAB_0068ee1d:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

