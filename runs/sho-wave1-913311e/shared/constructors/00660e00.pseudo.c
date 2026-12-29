
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * FUN_00660e00(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  undefined4 *puVar2;
  int iVar3;
  int *piVar4;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0087260b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  puVar2 = (undefined4 *)__2_YAPAXI_Z(0x20,uVar1);
  uStack_4 = 0;
  if (puVar2 == (undefined4 *)0x0) {
    puVar2 = (undefined4 *)0x0;
  }
  else {
    FUN_0068a970(0xa13688,0);
    *(undefined1 *)(puVar2 + 3) = 0;
    *puVar2 = &UNK_008caa48;
    puVar2[4] = _DAT_00a53fd8;
    puVar2[5] = _DAT_00a53fdc;
    puVar2[6] = _DAT_00a53fe0;
    puVar2[7] = _DAT_00a53fe4;
  }
  uStack_4 = 0xffffffff;
  iVar3 = FUN_006dfe20(param_2);
  if (0 < iVar3) {
    piVar4 = (int *)FUN_0065db50(param_2);
    if (piVar4 == (int *)0x0) goto LAB_00660ecd;
    *piVar4 = *piVar4 + -1;
    if (*piVar4 == 0) {
      (**(code **)(piVar4[1] + 0x18))(piVar4);
    }
  }
  if (puVar2 != (undefined4 *)0x0) {
    *unaff_FS_OFFSET = iStack_c;
    return puVar2 + 1;
  }
LAB_00660ecd:
  *unaff_FS_OFFSET = iStack_c;
  return (undefined4 *)0x0;
}

