
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_007d80b0(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int *unaff_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 auStack_2c [28];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00884499;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&uStack_30;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_2c + -8);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006dfe20(param_2,uVar1);
  if (iVar2 == 2) {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    uStack_4 = 0;
    uVar3 = FUN_006dfe60(param_2,0,auStack_2c,"() argument 1");
    iVar2 = FUN_006583e0(uVar3);
    if (iVar2 == 0) {
      uStack_30 = 0;
      uVar3 = FUN_006dfe60(param_2,1,&uStack_30,"() argument 2");
      iVar2 = FUN_00657b10(uVar3);
      if (iVar2 == 0) {
        FUN_007d7f60(auStack_2c,uStack_30);
        uStack_4 = 0xffffffff;
        __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        goto LAB_007d81ae;
      }
    }
    uStack_4 = 0xffffffff;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
    FUN_00656d60("createBG",2,2,"std::string","PyObject*");
  }
LAB_007d81ae:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

