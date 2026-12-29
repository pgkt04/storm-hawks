
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a26d0(void)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStackY_a4 [128];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0087cf58;
  iStack_c = *unaff_FS_OFFSET;
  uVar2 = _DAT_00a14188 ^ (uint)(auStackY_a4 + 0x88);
  *unaff_FS_OFFSET = (int)&iStack_c;
  puVar1 = puRam00a1471c;
  uStack_4 = 0;
  if (puRam00a1471c != (undefined4 *)0x0) {
    iVar3 = FUN_00401ae0(uVar2);
    if ((iVar3 == 1) && (puVar1 != (undefined4 *)0x0)) {
      (**(code **)*puVar1)(1);
    }
  }
  puRam00a1471c = (undefined4 *)0x0;
  PTR_PTR_00a14714 = &UNK_008a6d78;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

