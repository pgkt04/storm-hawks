
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00485a10(undefined4 param_1,undefined4 param_2)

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
  puStack_8 = &LAB_00839ae9;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&uStack_30;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_2c + -0xc);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006dfe20(param_2,uVar1);
  if (1 < iVar2 - 1U) {
    FUN_00656d60("chunkTransform",1,2,"std::string","SpaceID");
    goto LAB_00485b2c;
  }
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  uStack_4 = 0;
  uVar3 = FUN_006dfe60(param_2,0,auStack_2c,"() argument 1");
  iVar4 = FUN_006583e0(uVar3);
  if (iVar4 == 0) {
    uVar3 = 0;
    if (1 < iVar2) {
      uVar3 = FUN_006dfe60(param_2,1);
      iVar2 = FUN_00657610(uVar3,&uStack_30,"() argument 2 optionally");
      uVar3 = uStack_30;
      if (iVar2 != 0) goto LAB_00485a8f;
    }
    iVar2 = FUN_00485510(auStack_2c,uVar3,"BigWorld.chunkTransform()");
    if (iVar2 != 0) {
      FUN_00657b60(iVar2 + 0x30);
    }
    uStack_4 = 0xffffffff;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
LAB_00485a8f:
    uStack_4 = 0xffffffff;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
LAB_00485b2c:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

