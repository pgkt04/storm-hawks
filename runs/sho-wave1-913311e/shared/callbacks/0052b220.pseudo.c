
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0052b220(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  undefined *puVar6;
  int *unaff_FS_OFFSET;
  undefined4 uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0084ca38;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (int)register0x00000010 - 0x14U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  iVar2 = FUN_006dfe20(param_2,uVar1);
  if (iVar2 != 1) {
    puVar6 = (undefined *)FUN_00656d60(&UNK_008baaa8,1,1,"SmartPointer<PyModel>");
    *unaff_FS_OFFSET = iStack_c;
    return puVar6;
  }
  uStack_10 = 0;
  uStack_4 = 0;
  uVar3 = FUN_006dfe60(param_2,0,&uStack_10,"() argument 1");
  iVar4 = FUN_0052a250(uVar3);
  iVar2 = uStack_10;
  if (iVar4 != 0) {
    uStack_4 = 0xffffffff;
    if (uStack_10 != 0) {
      piVar5 = (int *)(uStack_10 + 4);
      *piVar5 = *piVar5 + -1;
      if (*piVar5 == 0) {
        (**(code **)(*(int *)(uStack_10 + 8) + 0x18))(piVar5);
      }
    }
    *unaff_FS_OFFSET = iStack_c;
    return (undefined *)0x0;
  }
  if (uStack_10 != 0) {
    *(int *)(uStack_10 + 4) = *(int *)(uStack_10 + 4) + 1;
    piVar5 = (int *)(uStack_10 + 4);
    *piVar5 = *piVar5 + -1;
    if (*piVar5 == 0) {
      (**(code **)(*(int *)(uStack_10 + 8) + 0x18))(uStack_10 + 4);
    }
  }
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  uStack_4 = 0xffffffff;
  if (iVar2 != 0) {
    piVar5 = (int *)(iVar2 + 4);
    *piVar5 = *piVar5 + -1;
    if (*piVar5 == 0) {
      (**(code **)(*(int *)(iVar2 + 8) + 0x18))(iVar2 + 4);
    }
  }
  *unaff_FS_OFFSET = iStack_c;
  return &DAT_00a163b8;
}

