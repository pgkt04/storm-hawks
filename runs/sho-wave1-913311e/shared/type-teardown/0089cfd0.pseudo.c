
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089cfd0(void)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStackY_a4 [128];
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  puStack_8 = &LAB_0085bbf0;
  iStack_c = *unaff_FS_OFFSET;
  uVar2 = _DAT_00a14188 ^ (uint)(auStackY_a4 + 0x88);
  *unaff_FS_OFFSET = (int)&iStack_c;
  puVar1 = puRam00a5483c;
  iStack_4 = 3;
  if (puRam00a5483c != (undefined4 *)0x0) {
    iVar3 = FUN_00401ae0(uVar2);
    if ((iVar3 == 1) && (puVar1 != (undefined4 *)0x0)) {
      (**(code **)*puVar1)(1);
    }
  }
  puVar1 = puRam00a54838;
  puRam00a5483c = (undefined4 *)0x0;
  iStack_4._0_1_ = 2;
  if (puRam00a54838 != (undefined4 *)0x0) {
    iVar3 = FUN_00401ae0(uVar2);
    if ((iVar3 == 1) && (puVar1 != (undefined4 *)0x0)) {
      (**(code **)*puVar1)(1);
    }
  }
  puVar1 = puRam00a54834;
  puRam00a54838 = (undefined4 *)0x0;
  iStack_4._0_1_ = 1;
  if (puRam00a54834 != (undefined4 *)0x0) {
    iVar3 = FUN_00401ae0(uVar2);
    if ((iVar3 == 1) && (puVar1 != (undefined4 *)0x0)) {
      (**(code **)*puVar1)(1);
    }
  }
  puRam00a54834 = (undefined4 *)0x0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  FUN_005aebe0();
  iStack_4 = 0xffffffff;
  __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  *unaff_FS_OFFSET = iStack_c;
  return;
}

