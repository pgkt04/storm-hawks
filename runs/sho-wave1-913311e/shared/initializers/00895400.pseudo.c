
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00895400(void)

{
  uint uVar1;
  undefined4 *puVar2;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0085487b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -6);
  *unaff_FS_OFFSET = (int)&iStack_c;
  puVar2 = (undefined4 *)__2_YAPAXI_Z(8,uVar1);
  uStack_4 = 0;
  if (puVar2 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    FUN_004e67f0();
    *puVar2 = &UNK_008bd740;
  }
  _DAT_00a5bb3c = puVar2;
  if (puVar2 != (undefined4 *)0x0) {
    puVar2[1] = puVar2[1] + 1;
  }
  FUN_00694c8c(&UNK_0089fac0);
  *unaff_FS_OFFSET = iStack_c;
  return;
}

