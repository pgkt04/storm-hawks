
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_006f2be0(int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  int iVar6;
  int *piStack_c;
  int iStack_8;
  undefined4 uStack_4;
  
  iVar6 = 0;
  uStack_4 = 0;
  iVar3 = FUN_006ded20(param_1);
  if (iVar3 != 0) {
    if (iVar3 < 1) {
      return 0;
    }
    uVar4 = FUN_006ecac0(&UNK_008ccd30);
    return uVar4;
  }
  if (*(int *)(param_1 + 8) == 0) {
    uStack_4 = FUN_006ecac0(&UNK_008c7fc4);
    FUN_006dedc0(param_1);
    return uStack_4;
  }
  if (_DAT_00a6cb80 == 0) {
    piVar5 = (int *)FUN_006fef30(0xa1baf0);
    if (piVar5 == (int *)0x0) goto LAB_006f2df2;
  }
  else {
    piVar5 = *(int **)(_DAT_00a6cb80 * 4 + 0xa6ca3c);
    _DAT_00a6cb80 = _DAT_00a6cb80 + -1;
    *piVar5 = 1;
  }
  piVar1 = piVar5 + -4;
  piVar5[3] = 0;
  piVar5[2] = 0;
  piVar5[4] = 0;
  if (piVar5[-2] != -2) {
    FUN_006e86f0("GC object already tracked");
  }
  piVar5[-2] = -3;
  *piVar1 = (int)PTR_LOOP_00a1d558;
  puVar2 = *(undefined4 **)(PTR_LOOP_00a1d558 + 4);
  piVar5[-3] = (int)puVar2;
  *puVar2 = piVar1;
  *(int **)(PTR_LOOP_00a1d558 + 4) = piVar1;
  if (0 < *(int *)(param_1 + 8)) {
    do {
      piStack_c = (int *)FUN_006dddb0(*(undefined4 *)(*(int *)(param_1 + 0xc) + iVar6 * 4));
      if (piStack_c == (int *)0x0) goto LAB_006f2de0;
      iVar3 = FUN_006f2a10(piVar5,piStack_c);
      *piStack_c = *piStack_c + -1;
      if (*piStack_c == 0) {
        (**(code **)(piStack_c[1] + 0x18))(piStack_c);
      }
      if (iVar3 < 0) goto LAB_006f2de0;
      iVar6 = iVar6 + 1;
    } while (iVar6 < *(int *)(param_1 + 8));
  }
  piStack_c = (int *)FUN_006ecac0(&UNK_008c7fc0);
  if (piStack_c != (int *)0x0) {
    iStack_8 = *(int *)piVar5[3];
    FUN_006ec4c0(&piStack_c,iStack_8);
    *(int **)piVar5[3] = piStack_c;
    if (piStack_c != (int *)0x0) {
      piStack_c = (int *)FUN_006ecac0(&UNK_008aa2c8);
      if (piStack_c != (int *)0x0) {
        iStack_8 = *(int *)(piVar5[3] + -4 + piVar5[2] * 4);
        FUN_006ec4c0(&iStack_8,piStack_c);
        *(int *)(piVar5[3] + -4 + piVar5[2] * 4) = iStack_8;
        if (iStack_8 != 0) {
          piStack_c = (int *)FUN_006ecac0(&DAT_008aa2d0);
          if (piStack_c != (int *)0x0) {
            uStack_4 = thunk_FUN_006ee2c0(piStack_c,piVar5);
            *piStack_c = *piStack_c + -1;
            if (*piStack_c == 0) {
              (**(code **)(piStack_c[1] + 0x18))(piStack_c);
            }
          }
        }
      }
    }
  }
LAB_006f2de0:
  *piVar5 = *piVar5 + -1;
  if (*piVar5 == 0) {
    (**(code **)(piVar5[1] + 0x18))(piVar5);
  }
LAB_006f2df2:
  FUN_006dedc0(param_1);
  return uStack_4;
}

