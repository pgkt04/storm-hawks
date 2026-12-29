
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00491a50(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *unaff_FS_OFFSET;
  char *pcStack_34;
  int **ppiStack_30;
  int *piStack_2c;
  undefined4 uStack_28;
  char *pcStack_1c;
  int *piStack_18;
  int *piStack_14;
  undefined1 *puStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083b4d0;
  iStack_c = *unaff_FS_OFFSET;
  uStack_28 = _DAT_00a14188 ^ (int)register0x00000010 - 0x24U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  piStack_2c = (int *)param_2;
  ppiStack_30 = (int **)0x491a7f;
  iVar1 = FUN_006dfe20();
  if (iVar1 != 3) {
    piStack_2c = (int *)0x8abf10;
    ppiStack_30 = (int **)0x8abab8;
    pcStack_34 = "MatrixProviderPtr";
    uVar2 = FUN_00656d60(&UNK_008b1d30,3,3);
    *unaff_FS_OFFSET = iStack_c;
    return uVar2;
  }
  pcStack_1c = (char *)0x0;
  piStack_2c = (int *)0x8a8744;
  ppiStack_30 = (int **)&pcStack_1c;
  pcStack_34 = (char *)0x0;
  iStack_4 = 0;
  pcStack_34 = (char *)FUN_006dfe60(param_2);
  iVar1 = FUN_00664d70();
  if (iVar1 != 0) {
    iStack_4 = 0xffffffff;
    if (pcStack_1c != (char *)0x0) {
      piStack_2c = (int *)(pcStack_1c + 4);
      *piStack_2c = *piStack_2c + -1;
      if (*piStack_2c == 0) {
        ppiStack_30 = (int **)0x491ad7;
        (**(code **)(*(int *)(pcStack_1c + 8) + 0x18))();
      }
    }
    *unaff_FS_OFFSET = iStack_c;
    return 0;
  }
  if (pcStack_1c == (char *)0x0) {
    piStack_2c = (int *)&UNK_008abdd0;
    ppiStack_30 = (int **)0x8b1d54;
    pcStack_34 = PTR_DAT_00a16b7c;
    FUN_006e15d0();
  }
  else {
    piStack_2c = (int *)0x8abf54;
    ppiStack_30 = &piStack_14;
    piStack_14 = (int *)0x0;
    pcStack_34 = (char *)0x1;
    pcStack_34 = (char *)FUN_006dfe60(param_2);
    iVar1 = FUN_006577d0();
    if (iVar1 == 0) {
      piStack_18 = (int *)0x0;
      piStack_2c = (int *)0x8abf28;
      ppiStack_30 = &piStack_18;
      pcStack_34 = (char *)0x2;
      iStack_4._0_1_ = 1;
      pcStack_34 = (char *)FUN_006dfe60(param_2);
      iVar1 = FUN_00658330();
      if (iVar1 == 0) {
        if (piStack_18 != (int *)0x0) {
          piStack_2c = piStack_18;
          if (piStack_18 != (int *)0x0) {
            *piStack_18 = *piStack_18 + 1;
          }
          ppiStack_30 = (int **)piStack_14;
          pcStack_34 = pcStack_1c;
          if (pcStack_1c != (char *)0x0) {
            *(int *)(pcStack_1c + 4) = *(int *)(pcStack_1c + 4) + 1;
          }
          puStack_10 = (undefined1 *)&pcStack_34;
          uVar2 = FUN_00491800();
          uVar2 = FUN_00711280(uVar2);
          iStack_4 = (uint)iStack_4._1_3_ << 8;
          piStack_2c = (int *)0x491c0a;
          FUN_00531c80();
          iStack_4 = 0xffffffff;
          piStack_2c = (int *)0x491c1b;
          FUN_0043b810();
          *unaff_FS_OFFSET = iStack_c;
          return uVar2;
        }
        piStack_2c = (int *)&UNK_008abdd0;
        ppiStack_30 = (int **)0x8b1d38;
        pcStack_34 = PTR_DAT_00a16b7c;
        FUN_006e15d0();
      }
      iStack_4 = (uint)iStack_4._1_3_ << 8;
      piStack_2c = (int *)0x491bb1;
      FUN_00531c80();
    }
  }
  iStack_4 = 0xffffffff;
  piStack_2c = (int *)0x491b1d;
  FUN_0043b810();
  *unaff_FS_OFFSET = iStack_c;
  return 0;
}

