
undefined4 FUN_00738560(int param_1)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  iVar1 = FUN_006ded20(param_1);
  if (iVar1 == 0) {
    piVar2 = (int *)FUN_007035c0(param_1);
    if (piVar2 != (int *)0x0) {
      piVar3 = (int *)FUN_006dddb0(piVar2);
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        (**(code **)(piVar2[1] + 0x18))(piVar2);
      }
      if (piVar3 != (int *)0x0) {
        uVar4 = FUN_006f2070(&UNK_008dc518,*(undefined4 *)(*(int *)(param_1 + 4) + 0xc),piVar3 + 5);
        *piVar3 = *piVar3 + -1;
        if (*piVar3 == 0) {
          (**(code **)(piVar3[1] + 0x18))(piVar3);
        }
      }
    }
    FUN_006dedc0(param_1);
    return uVar4;
  }
  if (iVar1 < 0) {
    return 0;
  }
  uVar4 = FUN_006f2070(&UNK_008dc510,*(undefined4 *)(*(int *)(param_1 + 4) + 0xc));
  return uVar4;
}

