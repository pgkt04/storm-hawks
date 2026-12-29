
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a30c0(void)

{
  int *piVar1;
  undefined4 *puVar2;
  uint uVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStackY_a4 [128];
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  puStack_8 = &LAB_00861fce;
  iStack_c = *unaff_FS_OFFSET;
  uVar3 = _DAT_00a14188 ^ (uint)(auStackY_a4 + 0x88);
  *unaff_FS_OFFSET = (int)&iStack_c;
  puVar2 = puRam00a701ac;
  iStack_4 = 2;
  if (puRam00a701ac != (undefined4 *)0x0) {
    piVar1 = puRam00a701ac + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puVar2)(1,uVar3);
    }
  }
  puVar2 = puRam00a701a8;
  puRam00a701ac = (undefined4 *)0x0;
  iStack_4._0_1_ = 1;
  if (puRam00a701a8 != (undefined4 *)0x0) {
    piVar1 = puRam00a701a8 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puVar2)(1);
    }
  }
  puVar2 = puRam00a701a4;
  puRam00a701a8 = (undefined4 *)0x0;
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  if (puRam00a701a4 != (undefined4 *)0x0) {
    piVar1 = puRam00a701a4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puVar2)(1);
    }
  }
  puVar2 = puRam00a701a0;
  puRam00a701a4 = (undefined4 *)0x0;
  iStack_4 = 0xffffffff;
  if (puRam00a701a0 != (undefined4 *)0x0) {
    piVar1 = puRam00a701a0 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puVar2)(1);
    }
  }
  puRam00a701a0 = (undefined4 *)0x0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

