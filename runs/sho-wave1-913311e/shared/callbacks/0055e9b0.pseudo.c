
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0055e9b0(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStack_2c [2];
  undefined1 auStack_2a [26];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00852c09;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)auStack_2c;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_2c + -4);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006dfe20(param_2,uVar1);
  if (iVar2 == 1) {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    uStack_4 = 0;
    uVar3 = FUN_006dfe60(param_2,0,auStack_2c,"() argument 1");
    iVar2 = FUN_006583e0(uVar3);
    if (iVar2 == 0) {
      uVar3 = FUN_0055e750(auStack_2c);
      thunk_FUN_007050a0(uVar3);
      puStack_8 = (undefined1 *)0xffffffff;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    }
    else {
      uStack_4 = 0xffffffff;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    }
  }
  else {
    FUN_00656d60("decalTextureIndex",1,1,"std::string");
  }
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

