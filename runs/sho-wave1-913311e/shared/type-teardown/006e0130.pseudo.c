
undefined4 FUN_006e0130(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined *puVar4;
  int iVar5;
  int *piVar6;
  int *piStack_c;
  int iStack_8;
  undefined4 uStack_4;
  
  iVar1 = *(int *)(param_1 + 8);
  iVar5 = 0;
  uStack_4 = 0;
  if (iVar1 == 0) {
    uVar2 = FUN_006ecac0(&UNK_008ce83c);
    return uVar2;
  }
  piVar3 = (int *)FUN_006dfd20(iVar1);
  if (piVar3 == (int *)0x0) {
    return 0;
  }
  if (0 < iVar1) {
    piVar6 = piVar3 + 3;
    do {
      piStack_c = (int *)FUN_006dddb0(*(undefined4 *)((param_1 - (int)piVar3) + (int)piVar6));
      if (piStack_c == (int *)0x0) goto LAB_006e0272;
      *piVar6 = (int)piStack_c;
      iVar5 = iVar5 + 1;
      piVar6 = piVar6 + 1;
    } while (iVar5 < iVar1);
  }
  piStack_c = (int *)FUN_006ecac0(&UNK_008d1ef4);
  if (piStack_c != (int *)0x0) {
    iStack_8 = piVar3[3];
    FUN_006ec4c0(&piStack_c,iStack_8);
    piVar3[3] = (int)piStack_c;
    if (piStack_c != (int *)0x0) {
      puVar4 = &UNK_008d1ef8;
      if (iVar1 != 1) {
        puVar4 = &DAT_008b3b14;
      }
      piStack_c = (int *)FUN_006ecac0(puVar4);
      if (piStack_c != (int *)0x0) {
        iStack_8 = piVar3[iVar1 + 2];
        FUN_006ec4c0(&iStack_8,piStack_c);
        piVar3[iVar1 + 2] = iStack_8;
        if ((iStack_8 != 0) &&
           (piStack_c = (int *)FUN_006ecac0(&DAT_008aa2d0), piStack_c != (int *)0x0)) {
          uStack_4 = thunk_FUN_006ee2c0(piStack_c,piVar3);
          *piStack_c = *piStack_c + -1;
          if (*piStack_c == 0) {
            (**(code **)(piStack_c[1] + 0x18))(piStack_c);
          }
        }
      }
    }
  }
LAB_006e0272:
  *piVar3 = *piVar3 + -1;
  if (*piVar3 == 0) {
    (**(code **)(piVar3[1] + 0x18))(piVar3);
  }
  return uStack_4;
}

