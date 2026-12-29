
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0048af10(void)

{
  uint uVar1;
  int iVar2;
  int unaff_ESI;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083a55b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -6);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = __2_YAPAXI_Z(0xc,uVar1);
  uStack_4 = 0;
  if (iVar2 == 0) {
    *unaff_FS_OFFSET = iStack_c;
    return 0;
  }
  FUN_0068a970(0xa0e000,0);
  *(undefined1 *)(iVar2 + 8) = 1;
  *(undefined1 *)(iVar2 + 9) = 0;
  *unaff_FS_OFFSET = unaff_ESI;
  return iVar2;
}

