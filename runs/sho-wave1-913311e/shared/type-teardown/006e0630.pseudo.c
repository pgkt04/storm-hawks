
int FUN_006e0630(int param_1,code *param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar2 = *(int *)(param_1 + 8) + -1;
  if (-1 < iVar2) {
    piVar3 = (int *)(param_1 + 0xc + iVar2 * 4);
    do {
      if ((*piVar3 != 0) && (iVar1 = (*param_2)(*piVar3,param_3), iVar1 != 0)) {
        return iVar1;
      }
      iVar2 = iVar2 + -1;
      piVar3 = piVar3 + -1;
    } while (-1 < iVar2);
  }
  return 0;
}

