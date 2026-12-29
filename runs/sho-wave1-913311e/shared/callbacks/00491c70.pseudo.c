
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00491c70(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *unaff_FS_OFFSET;
  char *pcStack_38;
  int **ppiStack_34;
  int *piStack_30;
  undefined4 uStack_2c;
  char *pcStack_1c;
  int *piStack_18;
  int *piStack_14;
  undefined1 *puStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083b508;
  iStack_c = *unaff_FS_OFFSET;
  uStack_2c = _DAT_00a14188 ^ (int)register0x00000010 - 0x28U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  piStack_30 = (int *)param_2;
  ppiStack_34 = (int **)0x491ca0;
  iVar1 = FUN_006dfe20();
  if (1 < iVar1 - 2U) {
    piStack_30 = (int *)0x8ac8e0;
    ppiStack_34 = (int **)0x8abf10;
    pcStack_38 = "MatrixProviderPtr";
    uVar3 = FUN_00656d60("addMat",2,3);
    *unaff_FS_OFFSET = iStack_c;
    return uVar3;
  }
  pcStack_1c = (char *)0x0;
  piStack_30 = (int *)0x8a8744;
  ppiStack_34 = (int **)&pcStack_1c;
  pcStack_38 = (char *)0x0;
  iStack_4 = 0;
  pcStack_38 = (char *)FUN_006dfe60(param_2);
  iVar2 = FUN_00664d70();
  if (iVar2 != 0) {
    iStack_4 = 0xffffffff;
    if (pcStack_1c != (char *)0x0) {
      piStack_30 = (int *)(pcStack_1c + 4);
      *piStack_30 = *piStack_30 + -1;
      if (*piStack_30 == 0) {
        ppiStack_34 = (int **)0x491cfd;
        (**(code **)(*(int *)(pcStack_1c + 8) + 0x18))();
      }
    }
    *unaff_FS_OFFSET = iStack_c;
    return 0;
  }
  piStack_18 = (int *)0x0;
  piStack_30 = (int *)0x8abf54;
  ppiStack_34 = &piStack_18;
  pcStack_38 = (char *)0x1;
  iStack_4._0_1_ = 1;
  pcStack_38 = (char *)FUN_006dfe60(param_2);
  iVar2 = FUN_00658330();
  if (iVar2 != 0) {
LAB_00491d7e:
    iStack_4 = (uint)iStack_4._1_3_ << 8;
    piStack_30 = (int *)0x491d8b;
    FUN_00531c80();
    iStack_4 = 0xffffffff;
    piStack_30 = (int *)0x491d9c;
    FUN_0043b810();
    *unaff_FS_OFFSET = iStack_c;
    return 0;
  }
  piStack_14 = (int *)0x0;
  iStack_4._0_1_ = 2;
  if (2 < iVar1) {
    piStack_30 = (int *)0x8b1664;
    ppiStack_34 = &piStack_14;
    pcStack_38 = (char *)0x2;
    pcStack_38 = (char *)FUN_006dfe60(param_2);
    iVar1 = FUN_00664d70();
    if (iVar1 != 0) {
      iStack_4._0_1_ = 1;
      piStack_30 = (int *)0x491d7e;
      FUN_0043b810();
      goto LAB_00491d7e;
    }
  }
  piStack_30 = piStack_14;
  if (piStack_14 != (int *)0x0) {
    piStack_14[1] = piStack_14[1] + 1;
  }
  ppiStack_34 = (int **)piStack_18;
  if (piStack_18 != (int *)0x0) {
    *piStack_18 = *piStack_18 + 1;
  }
  puStack_10 = (undefined1 *)&pcStack_38;
  pcStack_38 = pcStack_1c;
  if (pcStack_1c != (char *)0x0) {
    *(int *)(pcStack_1c + 4) = *(int *)(pcStack_1c + 4) + 1;
  }
  uVar3 = FUN_00491910();
  uVar3 = FUN_00711280(uVar3);
  iStack_4._0_1_ = 1;
  piStack_30 = (int *)0x491e19;
  FUN_0043b810();
  iStack_4 = (uint)iStack_4._1_3_ << 8;
  piStack_30 = (int *)0x491e26;
  FUN_00531c80();
  iStack_4 = 0xffffffff;
  piStack_30 = (int *)0x491e37;
  FUN_0043b810();
  *unaff_FS_OFFSET = iStack_c;
  return uVar3;
}

