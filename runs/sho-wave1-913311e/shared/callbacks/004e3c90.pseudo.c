
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004e3c90(undefined4 param_1,int *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  int *unaff_FS_OFFSET;
  int *piStack_40;
  uint uStack_3c;
  int iStack_34;
  undefined1 *puStack_30;
  int aiStack_2c [7];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  puStack_8 = &LAB_008445c1;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&iStack_34;
  uStack_3c = _DAT_00a14188 ^ (uint)(aiStack_2c + -3);
  *unaff_FS_OFFSET = (int)&iStack_c;
  piStack_40 = param_2;
  iVar1 = FUN_006dfe20();
  if (iVar1 == 1) {
    piStack_40 = (int *)0x4e3cdf;
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    piStack_40 = (int *)0x8a8744;
    iStack_4 = 0;
    uVar2 = FUN_006dfe60(param_2,0,aiStack_2c);
    iVar1 = FUN_006583e0(uVar2);
    piStack_40 = aiStack_2c;
    if (iVar1 == 0) {
      piVar3 = (int *)FUN_004e3a50(&iStack_34);
      piStack_40 = (int *)*piVar3;
      puStack_30 = (undefined1 *)&piStack_40;
      iStack_4._0_1_ = 1;
      if (piStack_40 != (int *)0x0) {
        piStack_40[1] = piStack_40[1] + 1;
      }
      FUN_006a3e00();
      iStack_4 = (uint)iStack_4._1_3_ << 8;
      if (iStack_34 != 0) {
        piStack_40 = (int *)(iStack_34 + 4);
        *piStack_40 = *piStack_40 + -1;
        if (*piStack_40 == 0) {
          (**(code **)(*(int *)(iStack_34 + 8) + 0x18))();
        }
      }
      iStack_34 = 0;
      iStack_4 = 0xffffffff;
      piStack_40 = (int *)0x4e3d8c;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    }
    else {
      iStack_4 = 0xffffffff;
      piStack_40 = (int *)0x4e3d1b;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    }
  }
  else {
    piStack_40 = (int *)0x8a8e84;
    FUN_00656d60("getTextureFeed",1,1);
  }
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

