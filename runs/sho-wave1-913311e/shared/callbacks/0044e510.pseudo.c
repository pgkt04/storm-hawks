
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0044e510(undefined4 param_1,undefined4 ****param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *unaff_FS_OFFSET;
  undefined4 ****ppppuStack_4c;
  undefined4 ****ppppuStack_48;
  undefined4 **ppuStack_44;
  undefined4 ****ppppuStack_38;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined4 ***apppuStack_2c [7];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  puStack_8 = &LAB_00834411;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&ppppuStack_38;
  ppuStack_44 = (undefined4 **)(_DAT_00a14188 ^ (uint)(apppuStack_2c + -5));
  *unaff_FS_OFFSET = (int)&iStack_c;
  ppppuStack_48 = param_2;
  ppppuStack_4c = (undefined4 ****)0x44e54a;
  iVar1 = FUN_006dfe20();
  if (iVar1 == 3) {
    ppppuStack_48 = (undefined4 ****)0x0;
    ppppuStack_4c = param_2;
    uVar2 = FUN_006dfe60();
    iVar1 = FUN_00657610(uVar2,&uStack_34,"() argument 1");
    if (iVar1 == 0) {
      ppppuStack_38 = (undefined4 ****)0x0;
      ppppuStack_48 = (undefined4 ****)0x8abf54;
      ppppuStack_4c = &ppppuStack_38;
      iStack_4 = 0;
      uVar2 = FUN_006dfe60(param_2,1);
      iVar1 = FUN_00664d70(uVar2);
      if (iVar1 == 0) {
        ppppuStack_48 = (undefined4 ****)0x44e5aa;
        __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        ppppuStack_48 = (undefined4 ****)0x8abf28;
        ppppuStack_4c = apppuStack_2c;
        iStack_4._0_1_ = 1;
        uVar2 = FUN_006dfe60(param_2,2);
        iVar1 = FUN_006583e0(uVar2);
        ppppuStack_48 = apppuStack_2c;
        if (iVar1 == 0) {
          puStack_30 = (undefined1 *)&ppppuStack_4c;
          ppppuStack_4c = ppppuStack_38;
          if (ppppuStack_38 != (undefined4 ****)0x0) {
            ppppuStack_38[1] = (undefined4 ***)((int)ppppuStack_38[1] + 1);
          }
          FUN_0044e2b0(uStack_34);
          iStack_4 = (uint)iStack_4._1_3_ << 8;
          ppppuStack_48 = (undefined4 ****)0x44e62b;
          __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
          iStack_4 = 0xffffffff;
          ppppuStack_48 = (undefined4 ****)0x44e63c;
          FUN_0043b810();
          goto LAB_0044e660;
        }
        iStack_4 = (uint)iStack_4._1_3_ << 8;
        ppppuStack_48 = (undefined4 ****)0x44e5df;
        __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      }
      iStack_4 = 0xffffffff;
      ppppuStack_48 = (undefined4 ****)0x44e5f0;
      FUN_0043b810();
    }
  }
  else {
    ppppuStack_48 = (undefined4 ****)0x8a8e84;
    ppppuStack_4c = (undefined4 ****)0x8ac8e0;
    FUN_00656d60("addSpaceGeometryMapping",3,3,"SpaceID");
  }
LAB_0044e660:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

