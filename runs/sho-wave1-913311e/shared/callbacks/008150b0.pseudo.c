
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_008150b0(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined *puVar4;
  int *unaff_FS_OFFSET;
  undefined4 uStack_2c;
  int aiStack_28 [5];
  int iStack_14;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0088c5f9;
  iStack_c = *unaff_FS_OFFSET;
  uVar2 = _DAT_00a14188 ^ (uint)(aiStack_28 + -2);
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar3 = FUN_006e7c80(param_2,&UNK_008b22ac,&uStack_2c,uVar2);
  if (iVar3 == 0) {
    *unaff_FS_OFFSET = iStack_c;
    return (undefined *)0x0;
  }
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z(uStack_2c);
  puStack_8 = (undefined1 *)0x0;
  FUN_008113a0(&uStack_2c);
  cVar1 = FUN_00813940();
  iStack_c = -1;
  __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  if (cVar1 == '\0') {
    FUN_006e15d0(PTR_DAT_00a175e0,"setDefaultProject( \'%s\' ) failed, see debug output for details"
                 ,uVar2);
    puVar4 = (undefined *)FUN_00811750();
    *unaff_FS_OFFSET = iStack_14;
    return puVar4;
  }
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  *unaff_FS_OFFSET = iStack_14;
  return &DAT_00a163b8;
}

