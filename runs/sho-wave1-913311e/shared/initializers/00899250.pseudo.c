
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00899250(void)

{
  uint uVar1;
  undefined4 *unaff_FS_OFFSET;
  undefined4 uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0087c0fa;
  uStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_c;
  *unaff_FS_OFFSET = &uStack_c;
  FUN_006abbf0(uVar1);
  uStack_4 = 0;
  FUN_006b1fb0();
  FUN_00694c8c(&UNK_008a2350);
  *unaff_FS_OFFSET = uStack_c;
  return;
}

