
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089f350(void)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  uint uStack_4;
  
  puStack_8 = &LAB_0084ac83;
  iStack_c = *unaff_FS_OFFSET;
  uVar2 = _DAT_00a14188 ^ (uint)(auStack_e + -0xe);
  *unaff_FS_OFFSET = (int)&iStack_c;
  uStack_4 = 1;
  FUN_0051b140(uVar2);
  puVar1 = puRam00a5a920;
  uStack_4 = uStack_4 & 0xffffff00;
  if (puRam00a5a920 != (undefined4 *)0x0) {
    iVar3 = FUN_00401ae0();
    if ((iVar3 == 1) && (puVar1 != (undefined4 *)0x0)) {
      (**(code **)*puVar1)(1);
    }
  }
  puRam00a5a920 = (undefined4 *)0x0;
  uStack_4 = 0xffffffff;
  if (iRam00a5a90c != 0) {
    FUN_0051b290(iRam00a5a90c,uRam00a5a910);
    __3_YAXPAX_Z(iRam00a5a90c);
  }
  iRam00a5a90c = 0;
  uRam00a5a910 = 0;
  uRam00a5a914 = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

