
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a2c50(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  
  iVar2 = _DAT_00a6ebe0;
  _DAT_00a6f7bc = &UNK_009893f4;
  if (_DAT_00a6ebe0 != 0) {
    puVar4 = *(undefined4 **)(_DAT_00a6ebe0 + 4);
    puVar1 = *(undefined4 **)(_DAT_00a6ebe0 + 8);
    if (puVar4 != puVar1) {
      do {
        if ((undefined *)*puVar4 == &DAT_00a6f7bc) break;
        puVar4 = puVar4 + 1;
      } while (puVar4 != puVar1);
      if (puVar4 != puVar1) {
        iVar3 = *(int *)(_DAT_00a6ebe0 + 8) - (int)(puVar4 + 1) >> 2;
        if (0 < iVar3) {
          iVar3 = iVar3 * 4;
          memmove_s(puVar4,iVar3,puVar4 + 1,iVar3);
        }
        *(int *)(iVar2 + 8) = *(int *)(iVar2 + 8) + -4;
      }
    }
    iVar3 = _DAT_00a6ebe0;
    iVar2 = *(int *)(_DAT_00a6ebe0 + 4);
    if ((iVar2 == 0) || (*(int *)(_DAT_00a6ebe0 + 8) - iVar2 >> 2 == 0)) {
      if (iVar2 != 0) {
        __3_YAXPAX_Z(iVar2);
      }
      *(undefined4 *)(iVar3 + 4) = 0;
      *(undefined4 *)(iVar3 + 8) = 0;
      *(undefined4 *)(iVar3 + 0xc) = 0;
      __3_YAXPAX_Z(iVar3);
      _DAT_00a6ebe0 = 0;
    }
  }
  return;
}

