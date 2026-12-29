
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0044b640(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int *unaff_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 auStack_1c [4];
  undefined4 uStack_18;
  int iStack_14;
  undefined4 uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00833d88;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_1c + -8);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006e7c80(param_2,&UNK_008a87b0,&uStack_20,uVar1);
  if (iVar2 != 0) {
    if (0x40000000 < uStack_20) {
      piVar3 = (int *)FUN_0044a970();
      uStack_18 = 0;
      iStack_14 = 0;
      uStack_10 = 0;
      uStack_4 = 0;
      (**(code **)(*piVar3 + 0x10))(uStack_20,auStack_1c);
      if (uStack_20 != 0) {
        __3_YAXPAX_Z(uStack_20);
      }
      _DAT_00a163b8 = _DAT_00a163b8 + 1;
      *unaff_FS_OFFSET = iStack_14;
      return &DAT_00a163b8;
    }
    FUN_006e15d0(PTR_DAT_00a17e2c,"BigWorld.destroyEntity: id is not a client only entity id");
  }
  *unaff_FS_OFFSET = iStack_c;
  return (undefined *)0x0;
}

