
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0049a3d0(undefined4 param_1,undefined4 param_2)

{
  int ***pppiVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  undefined *puVar5;
  int *unaff_FS_OFFSET;
  uint ***pppuStack_2c;
  int ***pppiStack_28;
  undefined4 uStack_24;
  int ***pppiStack_18;
  int **ppiStack_14;
  undefined1 *puStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083c748;
  iStack_c = *unaff_FS_OFFSET;
  uStack_24 = _DAT_00a14188 ^ (int)register0x00000010 - 0x20U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  pppiStack_28 = (int ***)param_2;
  pppuStack_2c = (uint ***)0x49a3ff;
  iVar3 = FUN_006dfe20();
  if (iVar3 != 2) {
    pppiStack_28 = (int ***)&UNK_008ab758;
    pppuStack_2c = (uint ***)0x8af418;
    puVar5 = (undefined *)FUN_00656d60("controlEntity",2,2);
    *unaff_FS_OFFSET = iStack_c;
    return puVar5;
  }
  pppiStack_18 = (int ***)0x0;
  pppiStack_28 = (int ***)0x8a8744;
  pppuStack_2c = (uint ***)&pppiStack_18;
  uStack_4 = 0;
  uVar4 = FUN_006dfe60(param_2,0);
  iVar3 = FUN_00498d30(uVar4);
  pppiVar1 = pppiStack_18;
  if (iVar3 != 0) {
    uStack_4 = 0xffffffff;
    if ((pppiStack_18 != (int ***)0x0) &&
       (*pppiStack_18 = (int **)((int)*pppiStack_18 + -1), *pppiStack_18 == (int **)0x0)) {
      pppiStack_28 = pppiStack_18;
      pppuStack_2c = (uint ***)0x49a45b;
      (*(code *)pppiStack_18[1][6])();
    }
    *unaff_FS_OFFSET = iStack_c;
    return (undefined *)0x0;
  }
  if (pppiStack_18 == (int ***)0x0) {
    pppiStack_28 = (int ***)&UNK_008abdd0;
    pppuStack_2c = (uint ***)0x8b1d54;
    FUN_006e15d0(PTR_DAT_00a16b7c);
  }
  else {
    pppiStack_28 = (int ***)0x8abf54;
    pppuStack_2c = (uint ***)&ppiStack_14;
    ppiStack_14 = (int **)((uint)ppiStack_14 & 0xffffff00);
    uVar4 = FUN_006dfe60(param_2,1);
    iVar3 = FUN_00656570(uVar4);
    if (iVar3 == 0) {
      pppiStack_28 = (int ***)ppiStack_14;
      puStack_10 = (undefined1 *)&pppuStack_2c;
      pppuStack_2c = (uint ***)pppiVar1;
      *pppiVar1 = (int **)((int)*pppiVar1 + 1);
      cVar2 = FUN_0049a2d0();
      uStack_4 = 0xffffffff;
      if (cVar2 != '\0') {
        _DAT_00a163b8 = _DAT_00a163b8 + 1;
        pppiStack_28 = (int ***)0x49a513;
        FUN_00531c80();
        *unaff_FS_OFFSET = iStack_c;
        return &DAT_00a163b8;
      }
    }
  }
  uStack_4 = 0xffffffff;
  pppiStack_28 = (int ***)0x49a4a3;
  FUN_00531c80();
  *unaff_FS_OFFSET = iStack_c;
  return (undefined *)0x0;
}

