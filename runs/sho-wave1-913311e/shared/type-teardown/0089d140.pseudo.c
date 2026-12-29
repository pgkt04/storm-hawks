
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089d140(void)

{
  int *piVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  int *unaff_FS_OFFSET;
  undefined1 auStackY_a4 [128];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0083029b;
  iStack_c = *unaff_FS_OFFSET;
  uVar3 = _DAT_00a14188 ^ (uint)(auStackY_a4 + 0x88);
  *unaff_FS_OFFSET = (int)&iStack_c;
  puVar2 = puRam00a54688;
  puRam00a54678 = &UNK_008a8cd8;
  uStack_4 = 0;
  if (puRam00a54688 != (undefined4 *)0x0) {
    piVar1 = puRam00a54688 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puVar2)(1,uVar3);
    }
  }
  puVar2 = puRam00a54684;
  puRam00a54688 = (undefined4 *)0x0;
  uStack_4 = 0xffffffff;
  if (puRam00a54684 != (undefined4 *)0x0) {
    iVar4 = FUN_00401ae0();
    if ((iVar4 == 1) && (puVar2 != (undefined4 *)0x0)) {
      (**(code **)*puVar2)(1);
    }
  }
  puRam00a54684 = (undefined4 *)0x0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

