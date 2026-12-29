
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00738790(int param_1,code *param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  iVar2 = 0;
  do {
    iVar3 = *(int *)(param_1 + 0x10);
    if (iVar2 <= iVar3) {
      piVar4 = (int *)(*(int *)(param_1 + 0x14) + 4 + iVar2 * 8);
      do {
        if ((*piVar4 != 0) && (*piVar4 != _DAT_00a6df20)) break;
        iVar2 = iVar2 + 1;
        piVar4 = piVar4 + 2;
      } while (iVar2 <= iVar3);
    }
    iVar1 = iVar2 + 1;
    if (iVar3 < iVar2) {
      return 0;
    }
    iVar3 = *(int *)(*(int *)(param_1 + 0x14) + 4 + iVar2 * 8);
    iVar2 = iVar1;
    if (iVar3 != 0) {
      iVar3 = (*param_2)(iVar3,param_3);
      if (iVar3 != 0) {
        return iVar3;
      }
    }
  } while( true );
}

