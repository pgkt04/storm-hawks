
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089df20(void)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_00836d6b;
  iStack_c = *unaff_FS_OFFSET;
  uVar2 = _DAT_00a14188 ^ (uint)(auStack_e + -10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  uStack_4 = 0;
  if (iRam00a56838 != 0) {
    __3_YAXPAX_Z(iRam00a56838,uVar2);
  }
  piVar3 = piRam00a5682c;
  iRam00a56838 = 0;
  uRam00a5683c = 0;
  uRam00a56840 = 0;
  if (piRam00a5682c != (int *)0x0) {
    *piRam00a5682c = *piRam00a5682c + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
  }
  iVar1 = iRam00a567fc;
  piRam00a5682c = (int *)0x0;
  uStack_4 = 0xffffffff;
  if (iRam00a567fc != 0) {
    piVar3 = (int *)(iRam00a567fc + 4);
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(*(int *)(iVar1 + 8) + 0x18))(piVar3);
    }
  }
  iRam00a567fc = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

