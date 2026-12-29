
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0042bd40(undefined4 param_1,int *param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  int *unaff_FS_OFFSET;
  int *piStack_20;
  undefined4 uStack_1c;
  int *piStack_14;
  undefined1 *puStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_008311a8;
  iStack_c = *unaff_FS_OFFSET;
  uStack_1c = _DAT_00a14188 ^ (int)register0x00000010 - 0x18U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  piStack_20 = param_2;
  iVar1 = FUN_006dfe20();
  if (iVar1 != 1) {
    piStack_20 = (int *)0x8aa62c;
    puVar3 = (undefined *)FUN_00656d60("removeFlashBangAnimation",1,1);
    *unaff_FS_OFFSET = iStack_c;
    return puVar3;
  }
  piStack_14 = (int *)0x0;
  piStack_20 = (int *)0x8a8744;
  uStack_4 = 0;
  uVar2 = FUN_006dfe60(param_2,0,&piStack_14);
  iVar1 = FUN_00665260(uVar2);
  if (iVar1 != 0) {
    uStack_4 = 0xffffffff;
    if (piStack_14 != (int *)0x0) {
      piStack_20 = piStack_14 + 1;
      *piStack_20 = *piStack_20 + -1;
      if (*piStack_20 == 0) {
        (**(code **)(piStack_14[2] + 0x18))();
      }
    }
    *unaff_FS_OFFSET = iStack_c;
    return (undefined *)0x0;
  }
  puStack_10 = (undefined1 *)&piStack_20;
  piStack_20 = piStack_14;
  if (piStack_14 != (int *)0x0) {
    piStack_14[1] = piStack_14[1] + 1;
  }
  FUN_0042bca0();
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  uStack_4 = 0xffffffff;
  if (piStack_14 != (int *)0x0) {
    piStack_20 = piStack_14 + 1;
    *piStack_20 = *piStack_20 + -1;
    if (*piStack_20 == 0) {
      (**(code **)(piStack_14[2] + 0x18))();
    }
  }
  *unaff_FS_OFFSET = iStack_c;
  return &DAT_00a163b8;
}

