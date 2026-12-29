
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * FUN_0043b5e0(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083252b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -6);
  *unaff_FS_OFFSET = (int)&iStack_c;
  puVar2 = (undefined4 *)__2_YAPAXI_Z(0xc,uVar1);
  puVar3 = (undefined4 *)0x0;
  uStack_4 = 0;
  if (puVar2 != (undefined4 *)0x0) {
    FUN_0065ae20(0xa0d3b8);
    *puVar2 = &UNK_008abbc0;
    puVar3 = puVar2 + 1;
  }
  *unaff_FS_OFFSET = iStack_c;
  return puVar3;
}

