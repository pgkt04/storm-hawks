
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004245d0(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  uint *unaff_FS_OFFSET;
  undefined1 auStack_2c [2];
  undefined1 auStack_2a [26];
  uint uStack_10;
  uint uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00830519;
  uStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)auStack_2c;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_2c + -8);
  *unaff_FS_OFFSET = (uint)&uStack_c;
  uVar1 = FUN_006dfe20(param_2,uVar1);
  if (uVar1 < 2) {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z(&DAT_008a698f);
    puStack_8 = (undefined1 *)0x0;
    if (0 < (int)uVar1) {
      uVar2 = FUN_006dfe60(param_2,0,auStack_2c + -4,"() argument 1 optionally");
      iVar3 = FUN_006583e0(uVar2);
      if (iVar3 != 0) {
        puStack_8 = (undefined1 *)0xffffffff;
        __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        goto LAB_004246a9;
      }
    }
    uVar2 = FUN_004244a0(auStack_2c + -4);
    FUN_00656cf0(uVar2);
    puStack_8 = (undefined1 *)0xffffffff;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
    FUN_00656d60("timeOfDay",0,1,"std::string");
  }
LAB_004246a9:
  *unaff_FS_OFFSET = uStack_10;
  FUN_00694b8e();
  return;
}

