
int FUN_007126d0(int param_1)

{
  int iVar1;
  int iVar2;
  ushort *puVar3;
  int iVar4;
  
  iVar2 = *(int *)(param_1 + 8);
  iVar1 = 0;
  iVar4 = 1;
  if (iVar2 < 0) {
    iVar4 = -1;
    iVar2 = -iVar2;
  }
  iVar2 = iVar2 + -1;
  if (-1 < iVar2) {
    puVar3 = (ushort *)(param_1 + 0xc + iVar2 * 2);
    do {
      iVar2 = iVar2 + -1;
      iVar1 = (uint)*puVar3 + (iVar1 >> 0x11 & 0x7fffU | iVar1 << 0xf);
      puVar3 = puVar3 + -1;
    } while (-1 < iVar2);
  }
  iVar1 = iVar1 * iVar4;
  if (iVar1 == -1) {
    iVar1 = -2;
  }
  return iVar1;
}

