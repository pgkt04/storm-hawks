
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_00892140(undefined4 param_1)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  int iVar2;
  undefined4 uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0083f5ea;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&uStack_10;
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = 0xa0f1b8;
  uStack_4 = 0;
  uStack_10 = param_1;
  FUN_004c9940(0,0xa0f19c,0xa0f1b8,param_1,uVar1);
  FUN_00694c8c(&UNK_0089e570);
  *unaff_FS_OFFSET = iVar2;
  return;
}

