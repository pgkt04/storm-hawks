
void FUN_0089f610(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = uRam00a5ae40;
  while (uRam00a5ae40 = uVar3, iRam00a5ae48 != 0) {
    if (iRam00a5ae48 != 0) {
      uVar2 = iRam00a5ae48 + -1 + iRam00a5ae44;
      if (uVar3 <= uVar2) {
        uVar2 = uVar2 - uVar3;
      }
      iVar1 = *(int *)(iRam00a5ae3c + uVar2 * 4);
      if (*(int *)(iVar1 + 8) != 0) {
        __3_YAXPAX_Z(*(int *)(iVar1 + 8));
      }
      *(undefined4 *)(iVar1 + 8) = 0;
      *(undefined4 *)(iVar1 + 0xc) = 0;
      *(undefined4 *)(iVar1 + 0x10) = 0;
      iRam00a5ae48 = iRam00a5ae48 + -1;
      uVar3 = uRam00a5ae40;
      if (iRam00a5ae48 == 0) {
        iRam00a5ae44 = 0;
      }
    }
  }
  iRam00a5ae48 = 0;
  if (uVar3 != 0) {
    do {
      uVar3 = uVar3 - 1;
      if (*(int *)(iRam00a5ae3c + uVar3 * 4) != 0) {
        __3_YAXPAX_Z(*(undefined4 *)(iRam00a5ae3c + uVar3 * 4));
      }
    } while (uVar3 != 0);
  }
  if (iRam00a5ae3c != 0) {
    __3_YAXPAX_Z(iRam00a5ae3c);
  }
  iRam00a5ae3c = 0;
  uRam00a5ae40 = 0;
  return;
}

