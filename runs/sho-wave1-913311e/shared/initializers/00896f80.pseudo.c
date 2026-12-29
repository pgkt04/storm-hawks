
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00896f80(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int unaff_ESI;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0086442b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = __2_YAPAXI_Z(0x18,uVar1);
  uStack_4 = 0;
  if (iVar2 == 0) {
    _DAT_00a66970 = 0;
    *unaff_FS_OFFSET = iStack_c;
    return;
  }
  iVar3 = FUN_00811b80();
  *(int *)(iVar2 + 4) = iVar3;
  *(undefined1 *)(iVar3 + 0x2d) = 1;
  *(int *)(*(int *)(iVar2 + 4) + 4) = *(int *)(iVar2 + 4);
  *(undefined4 *)*(undefined4 *)(iVar2 + 4) = *(undefined4 *)(iVar2 + 4);
  *(int *)(*(int *)(iVar2 + 4) + 8) = *(int *)(iVar2 + 4);
  *(undefined4 *)(iVar2 + 8) = 0;
  uVar4 = CreateMutexA(0,0,0);
  *(undefined4 *)(iVar2 + 0xc) = uVar4;
  *(undefined1 *)(iVar2 + 0x10) = 0;
  *(undefined1 *)(iVar2 + 0x14) = 0;
  _DAT_00a66970 = iVar2;
  *unaff_FS_OFFSET = unaff_ESI;
  return;
}

