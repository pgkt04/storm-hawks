
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_00476550(int param_1,char param_2)

{
  int iVar1;
  char cVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *unaff_FS_OFFSET;
  undefined1 auStack_42 [50];
  int iStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00837f92;
  iStack_c = *unaff_FS_OFFSET;
  uVar3 = _DAT_00a14188 ^ (uint)(auStack_42 + -0xe);
  *unaff_FS_OFFSET = (int)&iStack_c;
  FUN_0043efb0(uVar3);
  FUN_0043e990();
  cVar2 = FUN_004715f0();
  if ((cVar2 == '\0') && (param_2 == '\0')) {
    iVar1 = *(int *)(param_1 + 0x18);
    uVar4 = __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    uStack_4 = 0;
    uVar5 = __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    uStack_4 = CONCAT31(uStack_4._1_3_,1);
    FUN_00475cc0(iVar1 + 1,uVar5,uVar4);
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    iStack_10 = -1;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  FUN_004203f0(1);
  *unaff_FS_OFFSET = iStack_10;
  return;
}

