
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __fastcall FUN_00496f90(int param_1)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083c13b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -6);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_0044a970(uVar1);
  if (*(int *)(iVar2 + 4) != 0) {
    iVar2 = FUN_0044a970(uVar1);
    if (*(int *)(*(int *)(iVar2 + 4) + 0xcc) != *(int *)(param_1 + 8)) {
      FUN_006e0f80(PTR_DAT_00a16b7c,"Entity.base is only available on the connected entity");
      *unaff_FS_OFFSET = iStack_c;
      return 0;
    }
  }
  if (*(int *)(param_1 + 0x38) == 0) {
    iVar2 = __2_YAPAXI_Z(0x14);
    uStack_4 = 0;
    if (iVar2 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = FUN_004a9a70(param_1,**(int **)(param_1 + 0x30) + 0xa8,1,0xa0f070);
    }
    uStack_4 = 0xffffffff;
    *(undefined4 *)(param_1 + 0x38) = uVar3;
  }
  uVar3 = FUN_00656c70(*(undefined4 *)(param_1 + 0x38));
  *unaff_FS_OFFSET = iStack_c;
  return uVar3;
}

