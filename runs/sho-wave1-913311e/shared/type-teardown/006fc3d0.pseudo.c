
undefined4 FUN_006fc3d0(int param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int *piStack_14;
  int iStack_10;
  int *piStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uVar6 = 0;
  iVar2 = FUN_006ded20(param_1);
  if (iVar2 != 0) {
    if (iVar2 < 1) {
      return 0;
    }
    uVar6 = FUN_006ecac0(&UNK_008d6340);
    return uVar6;
  }
  if (*(int *)(param_1 + 0xc) == 0) {
    uVar6 = FUN_006ecac0(&UNK_008d6348);
    FUN_006dedc0(param_1);
    return uVar6;
  }
  piVar3 = (int *)FUN_006f2650(0);
  if (piVar3 != (int *)0x0) {
    piVar4 = (int *)FUN_006ecac0(&UNK_008bae70);
    if (piVar4 != (int *)0x0) {
      uStack_4 = 0;
      iVar2 = FUN_006fc050(param_1,&uStack_4,&uStack_8,&piStack_c);
      piVar1 = piStack_c;
      while (iVar2 != 0) {
        *piVar1 = *piVar1 + 1;
        piStack_c = piVar1;
        piStack_14 = (int *)FUN_006dddb0(uStack_8);
        FUN_006ec440(&piStack_14,piVar4);
        uVar5 = FUN_006dddb0(piVar1);
        FUN_006ec4c0(&piStack_14,uVar5);
        *piVar1 = *piVar1 + -1;
        if (*piVar1 == 0) {
          (**(code **)(piVar1[1] + 0x18))(piVar1);
        }
        if (piStack_14 == (int *)0x0) goto LAB_006fc5e9;
        iVar2 = FUN_006f2a10(piVar3,piStack_14);
        *piStack_14 = *piStack_14 + -1;
        if (*piStack_14 == 0) {
          (**(code **)(piStack_14[1] + 0x18))(piStack_14);
        }
        if (iVar2 < 0) goto LAB_006fc5e9;
        iVar2 = FUN_006fc050(param_1,&uStack_4,&uStack_8,&piStack_c);
        piVar1 = piStack_c;
      }
      piStack_14 = (int *)FUN_006ecac0(&UNK_008d633c);
      if (piStack_14 != (int *)0x0) {
        iStack_10 = *(int *)piVar3[3];
        FUN_006ec4c0(&piStack_14,iStack_10);
        *(int **)piVar3[3] = piStack_14;
        if ((piStack_14 != (int *)0x0) &&
           (piStack_14 = (int *)FUN_006ecac0(&UNK_008d6338), piStack_14 != (int *)0x0)) {
          iStack_10 = *(int *)(piVar3[3] + -4 + piVar3[2] * 4);
          FUN_006ec4c0(&iStack_10,piStack_14);
          *(int *)(piVar3[3] + -4 + piVar3[2] * 4) = iStack_10;
          if ((iStack_10 != 0) &&
             (piStack_14 = (int *)FUN_006ecac0(&DAT_008aa2d0), piStack_14 != (int *)0x0)) {
            uVar6 = thunk_FUN_006ee2c0(piStack_14,piVar3);
            *piStack_14 = *piStack_14 + -1;
            if (*piStack_14 == 0) {
              (**(code **)(piStack_14[1] + 0x18))(piStack_14);
            }
          }
        }
      }
    }
LAB_006fc5e9:
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
    if ((piVar4 != (int *)0x0) && (*piVar4 = *piVar4 + -1, *piVar4 == 0)) {
      (**(code **)(piVar4[1] + 0x18))(piVar4);
    }
  }
  FUN_006dedc0(param_1);
  return uVar6;
}

