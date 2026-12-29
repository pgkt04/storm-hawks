
int FUN_006fc270(int param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iStack_c;
  int iStack_8;
  int iStack_4;
  
  iVar2 = FUN_006ded20(param_1);
  if (iVar2 == 0) {
    fprintf(param_2,&UNK_008d633c);
    iStack_8 = 0;
    iStack_4 = 0;
    if (-1 < *(int *)(param_1 + 0x10)) {
      iStack_c = 0;
      do {
        iVar2 = *(int *)(param_1 + 0x14) + iStack_c;
        piVar1 = *(int **)(iVar2 + 8);
        if (piVar1 != (int *)0x0) {
          *piVar1 = *piVar1 + 1;
          iVar3 = iStack_8 + 1;
          if (0 < iStack_8) {
            fprintf(param_2,&DAT_008aa2d0);
          }
          iVar2 = FUN_006defc0(*(undefined4 *)(iVar2 + 4),param_2,0);
          if (iVar2 != 0) {
            *piVar1 = *piVar1 + -1;
            if (*piVar1 == 0) {
              (**(code **)(piVar1[1] + 0x18))(piVar1);
            }
            FUN_006dedc0(param_1);
            return -1;
          }
          fprintf(param_2,&UNK_008bae70);
          iVar2 = FUN_006defc0(piVar1,param_2,0);
          if (iVar2 != 0) {
            *piVar1 = *piVar1 + -1;
            if (*piVar1 == 0) {
              (**(code **)(piVar1[1] + 0x18))(piVar1);
            }
            FUN_006dedc0(param_1);
            return -1;
          }
          *piVar1 = *piVar1 + -1;
          iStack_8 = iVar3;
          if (*piVar1 == 0) {
            (**(code **)(piVar1[1] + 0x18))(piVar1);
          }
        }
        iStack_c = iStack_c + 0xc;
        iStack_4 = iStack_4 + 1;
      } while (iStack_4 <= *(int *)(param_1 + 0x10));
    }
    fprintf(param_2,&UNK_008d6338);
    FUN_006dedc0(param_1);
    iVar2 = 0;
  }
  else if (-1 < iVar2) {
    fprintf(param_2,&UNK_008d6340);
    return 0;
  }
  return iVar2;
}

