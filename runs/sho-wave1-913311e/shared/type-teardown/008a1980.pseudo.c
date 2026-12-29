
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a1980(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_008709eb;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  uStack_4 = 0;
  if (piRam00a696dc != (int *)0x0) {
    (**(code **)(*piRam00a696dc + 0x20))(piRam00a696dc,uVar1);
    (**(code **)(*piRam00a696dc + 8))(piRam00a696dc);
    piRam00a696dc = (int *)0x0;
  }
  if (piRam00a696e0 != (int *)0x0) {
    (**(code **)(*piRam00a696e0 + 0x20))(piRam00a696e0);
    (**(code **)(*piRam00a696e0 + 8))(piRam00a696e0);
    piRam00a696e0 = (int *)0x0;
  }
  if (piRam00a696d8 != (int *)0x0) {
    (**(code **)(*piRam00a696d8 + 8))(piRam00a696d8);
    piRam00a696d8 = (int *)0x0;
  }
  if (_DAT_00a69704 != 0) {
    __3_YAXPAX_Z(_DAT_00a69704);
  }
  _DAT_00a69704 = 0;
  uRam00a69708 = 0;
  uRam00a6970c = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

