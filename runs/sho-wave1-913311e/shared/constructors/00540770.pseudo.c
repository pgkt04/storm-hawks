
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00540770(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  int *unaff_FS_OFFSET;
  int iStack_10;
  char *pcStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = param_2;
  puStack_8 = (undefined1 *)0x54077a;
  iVar2 = FUN_006dfe20();
  if (iVar2 != 0) {
    uStack_4 = 0;
    puStack_8 = (undefined1 *)0x0;
    pcStack_c = "PyMorphControl";
    iStack_10 = 0x540794;
    iVar2 = FUN_00656d60();
    return iVar2;
  }
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0084f41b;
  pcStack_c = (char *)*unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)&iStack_10;
  *unaff_FS_OFFSET = (int)&pcStack_c;
  iStack_10 = __2_YAPAXI_Z(0x4c,uVar1);
  uStack_4 = 0;
  if (iStack_10 != 0) {
    iVar2 = FUN_00540000(0xa0ff18);
    if (iVar2 != 0) {
      *unaff_FS_OFFSET = (int)pcStack_c;
      return iVar2 + 4;
    }
  }
  *unaff_FS_OFFSET = (int)pcStack_c;
  return 0;
}

