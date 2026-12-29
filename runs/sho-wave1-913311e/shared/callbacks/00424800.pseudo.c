
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00424800(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 unaff_ESI;
  int *unaff_FS_OFFSET;
  undefined1 auStack_30 [2];
  undefined1 auStack_2e [30];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00830599;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)auStack_30;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_30 + -8);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006dfe20(param_2,uVar1);
  if (iVar2 - 1U < 2) {
    uVar3 = FUN_006dfe60(param_2,0);
    iVar4 = FUN_00657610(uVar3,auStack_30,"() argument 1");
    if (iVar4 == 0) {
      __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z(&DAT_008a698f);
      puStack_8 = (undefined1 *)0x0;
      if (1 < iVar2) {
        uVar3 = FUN_006dfe60(param_2,1,auStack_30,"() argument 2 optionally");
        iVar2 = FUN_006583e0(uVar3);
        if (iVar2 != 0) {
          puStack_8 = (undefined1 *)0xffffffff;
          __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
          goto LAB_00424909;
        }
      }
      uVar3 = FUN_004246d0(unaff_ESI,auStack_30);
      FUN_00656cf0(uVar3);
      puStack_8 = (undefined1 *)0xffffffff;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    }
  }
  else {
    FUN_00656d60("spaceTimeOfDay",1,2,"SpaceID","std::string");
  }
LAB_00424909:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

