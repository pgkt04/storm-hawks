
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00891cf0(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083d01b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -6);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = __2_YAPAXI_Z(0xc,uVar1);
  uStack_4 = 0;
  if (iVar2 == 0) {
    iVar2 = 0;
  }
  else {
    iVar3 = FUN_00811a90();
    *(int *)(iVar2 + 4) = iVar3;
    *(undefined1 *)(iVar3 + 0x31) = 1;
    *(int *)(*(int *)(iVar2 + 4) + 4) = *(int *)(iVar2 + 4);
    *(undefined4 *)*(undefined4 *)(iVar2 + 4) = *(undefined4 *)(iVar2 + 4);
    *(int *)(*(int *)(iVar2 + 4) + 8) = *(int *)(iVar2 + 4);
    *(undefined4 *)(iVar2 + 8) = 0;
  }
  _DAT_00a5718c = iVar2;
  FUN_00694c8c(&UNK_0089e3b0);
  *unaff_FS_OFFSET = iStack_c;
  return;
}

