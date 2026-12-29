
uint FUN_00712640(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  iVar1 = *(int *)(param_1 + 8);
  iVar3 = *(int *)(param_2 + 8);
  if (iVar1 == iVar3) {
    iVar3 = iVar1;
    if (iVar1 < 0) {
      iVar3 = -iVar1;
    }
    psVar4 = (short *)(param_2 + 0xc + iVar3 * 2);
    do {
      iVar3 = iVar3 + -1;
      psVar4 = psVar4 + -1;
      if (iVar3 < 0) goto LAB_0071266e;
    } while (*(short *)((param_1 - param_2) + (int)psVar4) == *psVar4);
    iVar3 = (uint)*(ushort *)(param_1 + 0xc + iVar3 * 2) -
            (uint)*(ushort *)(param_2 + 0xc + iVar3 * 2);
    if (iVar1 < 0) {
      iVar3 = -iVar3;
    }
  }
  else {
    iVar2 = iVar1;
    if (iVar1 < 0) {
      iVar2 = -iVar1;
    }
    if (iVar2 == 0) {
      iVar2 = iVar3;
      if (iVar3 < 0) {
        iVar2 = -iVar3;
      }
      if (iVar2 == 0) {
LAB_0071266e:
        iVar3 = 0;
        goto LAB_00712670;
      }
    }
    iVar3 = iVar1 - iVar3;
  }
  if (iVar3 < 0) {
    return 0xffffffff;
  }
LAB_00712670:
  return (uint)(0 < iVar3);
}

