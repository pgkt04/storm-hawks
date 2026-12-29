
/* WARNING: Removing unreachable block (ram,0x0063709f) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a18e0(void)

{
  int *piVar1;
  uint uVar2;
  int *unaff_FS_OFFSET;
  undefined1 auStack_12 [6];
  int iStack_c;
  undefined1 *puStack_8;
  uint uStack_4;
  
  puStack_8 = &LAB_0086bebf;
  iStack_c = *unaff_FS_OFFSET;
  uVar2 = _DAT_00a14188 ^ (uint)(auStack_12 + -6);
  *unaff_FS_OFFSET = (int)&iStack_c;
  piVar1 = piRam00a69454;
  uStack_4 = 1;
  if ((piRam00a69454 != (int *)0x0) && (*piRam00a69454 = *piRam00a69454 + -1, *piVar1 == 0)) {
    (**(code **)(piVar1[1] + 0x18))(piVar1,uVar2);
  }
  piRam00a69454 = (int *)0x0;
  uStack_4 = uStack_4 & 0xffffff00;
  FUN_00656560();
  uStack_4 = 0xffffffff;
  FUN_00657370();
  *unaff_FS_OFFSET = iStack_c;
  return;
}

