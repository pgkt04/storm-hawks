
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_006520d0(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int *unaff_FS_OFFSET;
  undefined4 uStack_2c;
  int aiStack_28 [5];
  int iStack_14;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00870bc9;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(aiStack_28 + -2);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006e7c80(param_2,&UNK_008b22ac,&uStack_2c,uVar1);
  if (iVar2 == 0) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"py_stringToKey: Argument parsing error.");
    *unaff_FS_OFFSET = iStack_c;
    return 0;
  }
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z(uStack_2c);
  puStack_8 = (undefined1 *)0x0;
  uVar3 = FUN_00653160(&uStack_2c);
  uVar3 = FUN_007050a0(uVar3);
  iStack_c = -1;
  __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  *unaff_FS_OFFSET = iStack_14;
  return uVar3;
}

