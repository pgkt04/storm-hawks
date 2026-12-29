
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00494290(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *unaff_FS_OFFSET;
  undefined4 ****ppppuStack_2c;
  int ***pppiStack_28;
  undefined4 uStack_24;
  int ***pppiStack_18;
  int **ppiStack_14;
  undefined1 *puStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083bc20;
  iStack_c = *unaff_FS_OFFSET;
  uStack_24 = _DAT_00a14188 ^ (int)register0x00000010 - 0x20U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  pppiStack_28 = (int ***)param_2;
  ppppuStack_2c = (undefined4 ****)0x4942bf;
  iVar1 = FUN_006dfe20();
  if (iVar1 != 2) {
    pppiStack_28 = (int ***)0x8ac8e0;
    ppppuStack_2c = (undefined4 ****)0x8ac8e0;
    uVar2 = FUN_00656d60("MatrixProviderPtr",2,2);
    *unaff_FS_OFFSET = iStack_c;
    return uVar2;
  }
  pppiStack_18 = (int ***)0x0;
  pppiStack_28 = (int ***)0x8a8744;
  ppppuStack_2c = &pppiStack_18;
  iStack_4 = 0;
  uVar2 = FUN_006dfe60(param_2,0);
  iVar1 = FUN_00664d70(uVar2);
  if (iVar1 != 0) {
    iStack_4 = 0xffffffff;
    if (pppiStack_18 != (int ***)0x0) {
      pppiStack_28 = pppiStack_18 + 1;
      *pppiStack_28 = (int **)((int)*pppiStack_28 + -1);
      if (*pppiStack_28 == (int **)0x0) {
        ppppuStack_2c = (undefined4 ****)0x494317;
        (*(code *)pppiStack_18[2][6])();
      }
    }
    *unaff_FS_OFFSET = iStack_c;
    return 0;
  }
  if (pppiStack_18 == (int ***)0x0) {
    pppiStack_28 = (int ***)&UNK_008abdd0;
    ppppuStack_2c = (undefined4 ****)0x8b1d54;
    FUN_006e15d0(PTR_DAT_00a16b7c);
  }
  else {
    ppiStack_14 = (undefined4 **)0x0;
    pppiStack_28 = (int ***)0x8abf54;
    ppppuStack_2c = (undefined4 ****)&ppiStack_14;
    iStack_4._0_1_ = 1;
    uVar2 = FUN_006dfe60(param_2,1);
    iVar1 = FUN_00664d70(uVar2);
    if (iVar1 == 0) {
      if (ppiStack_14 != (undefined4 **)0x0) {
        pppiStack_28 = (int ***)ppiStack_14;
        if (ppiStack_14 != (undefined4 **)0x0) {
          ppiStack_14[1] = (undefined4 *)((int)ppiStack_14[1] + 1);
        }
        puStack_10 = (undefined1 *)&ppppuStack_2c;
        ppppuStack_2c = (undefined4 ****)pppiStack_18;
        if (pppiStack_18 != (int ***)0x0) {
          pppiStack_18[1] = (int **)((int)pppiStack_18[1] + 1);
        }
        uVar2 = FUN_00494090();
        iStack_4 = (uint)iStack_4._1_3_ << 8;
        pppiStack_28 = (int ***)0x494411;
        FUN_0043b810();
        iStack_4 = 0xffffffff;
        pppiStack_28 = (int ***)0x494422;
        FUN_0043b810();
        *unaff_FS_OFFSET = iStack_c;
        return uVar2;
      }
      pppiStack_28 = (int ***)&UNK_008abdd0;
      ppppuStack_2c = (undefined4 ****)0x8abf38;
      FUN_006e15d0(PTR_DAT_00a16b7c);
    }
    iStack_4 = (uint)iStack_4._1_3_ << 8;
    pppiStack_28 = (int ***)0x4943ca;
    FUN_0043b810();
  }
  iStack_4 = 0xffffffff;
  pppiStack_28 = (int ***)0x49435d;
  FUN_0043b810();
  *unaff_FS_OFFSET = iStack_c;
  return 0;
}

