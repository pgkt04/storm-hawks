
int FUN_0068da70(int param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 uStack_4;
  
  uStack_4 = param_1;
  iVar1 = FUN_006ded20(param_1);
  if (iVar1 != 0) {
    if (iVar1 < 1) {
      return 0;
    }
    iVar1 = FUN_006ecac0(&UNK_008ccd30);
    return iVar1;
  }
  uStack_4 = FUN_006ecac0(&UNK_008c7fc0);
  piVar2 = (int *)FUN_006ecac0(&DAT_008aa2d0);
  iVar5 = 0;
  iVar1 = (**(code **)(**(int **)(param_1 + 8) + 4))();
  if (0 < iVar1) {
    do {
      if (uStack_4 == 0) break;
      if (0 < iVar5) {
        FUN_006ec440(&uStack_4,piVar2);
      }
      piVar3 = (int *)(**(code **)(**(int **)(param_1 + 8) + 8))(iVar5);
      uVar4 = FUN_006dddb0(piVar3);
      FUN_006ec4c0((int)register0x00000010 + -8,uVar4);
      *piVar3 = *piVar3 + -1;
      if (*piVar3 == 0) {
        (**(code **)(piVar3[1] + 0x18))(piVar3);
      }
      iVar5 = iVar5 + 1;
      iVar1 = (**(code **)(**(int **)(param_1 + 8) + 4))();
    } while (iVar5 < iVar1);
  }
  if ((piVar2 != (int *)0x0) && (*piVar2 = *piVar2 + -1, *piVar2 == 0)) {
    (**(code **)(piVar2[1] + 0x18))(piVar2);
  }
  uVar4 = FUN_006ecac0(&UNK_008aa2c8);
  FUN_006ec4c0(&uStack_4,uVar4);
  FUN_006dedc0(param_1);
  return uStack_4;
}

