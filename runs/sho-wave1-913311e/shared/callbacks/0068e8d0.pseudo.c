
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0068e8d0(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  int *unaff_FS_OFFSET;
  undefined1 auStack_2c [2];
  undefined1 auStack_2a [26];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_008785d9;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)auStack_2c;
  uVar2 = _DAT_00a14188 ^ (uint)(auStack_2c + -4);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar3 = FUN_006dfe20(param_2,uVar2);
  if (iVar3 == 1) {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    uStack_4 = 0;
    uVar4 = FUN_006dfe60(param_2,0,auStack_2c,"() argument 1");
    iVar3 = FUN_006583e0(uVar4);
    if (iVar3 == 0) {
      cVar1 = FUN_0068e890();
      uStack_4 = 0xffffffff;
      if (cVar1 != '\0') {
        _DAT_00a163b8 = _DAT_00a163b8 + 1;
        __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        goto LAB_0068e99c;
      }
    }
    uStack_4 = 0xffffffff;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
    FUN_00656d60(&UNK_008bcc40,1,1,"std::string");
  }
LAB_0068e99c:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

