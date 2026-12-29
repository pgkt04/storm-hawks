
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089d150(void)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStackY_a4 [128];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0083083b;
  iStack_c = *unaff_FS_OFFSET;
  uVar2 = _DAT_00a14188 ^ (uint)(auStackY_a4 + 0x88);
  *unaff_FS_OFFSET = (int)&iStack_c;
  puVar1 = puRam00a546a8;
  puRam00a5468c = &UNK_008a9370;
  uStack_4 = 0;
  if (puRam00a546a8 != (undefined4 *)0x0) {
    iVar3 = FUN_00401ae0(uVar2);
    if ((iVar3 == 1) && (puVar1 != (undefined4 *)0x0)) {
      (**(code **)*puVar1)(1);
    }
  }
  puRam00a546a8 = (undefined4 *)0x0;
  if (iRam00a5469c != 0) {
    __3_YAXPAX_Z(iRam00a5469c);
  }
  iRam00a5469c = 0;
  uRam00a546a0 = 0;
  uRam00a546a4 = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

