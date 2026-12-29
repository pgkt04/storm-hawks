
int * FUN_006d96a0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  undefined4 uVar7;
  int iVar8;
  char *pcVar9;
  char *pcVar10;
  int iVar11;
  bool bVar12;
  int *piStack_8;
  
  iVar1 = *(int *)(param_1 + 0x10);
  if (iVar1 != 0) {
    if (((*(int *)(param_2 + 4) == 0xa1b450) ||
        (iVar3 = FUN_006d5670(*(int *)(param_2 + 4),0xa1b450), iVar3 != 0)) &&
       (*(int *)(param_2 + 8) == 9)) {
      iVar3 = 10;
      bVar12 = true;
      pcVar9 = (char *)(param_2 + 0x14);
      pcVar10 = "__class__";
      do {
        if (iVar3 == 0) break;
        iVar3 = iVar3 + -1;
        bVar12 = *pcVar9 == *pcVar10;
        pcVar9 = pcVar9 + 1;
        pcVar10 = pcVar10 + 1;
      } while (bVar12);
      if (bVar12) goto LAB_006d979a;
    }
    iVar3 = *(int *)(iVar1 + 0xac);
    if (iVar3 == 0) {
      iVar8 = 0;
    }
    else {
      iVar8 = *(int *)(iVar3 + 8);
    }
    iVar11 = 0;
    if (0 < iVar8) {
      piVar5 = (int *)(iVar3 + 0xc);
      do {
        if (*(int *)(param_1 + 8) == *piVar5) break;
        iVar11 = iVar11 + 1;
        piVar5 = piVar5 + 1;
      } while (iVar11 < iVar8);
    }
    iVar11 = iVar11 + 1;
    if (iVar11 < iVar8) {
      piStack_8 = (int *)(iVar3 + 0xc + iVar11 * 4);
      do {
        iVar3 = *piStack_8;
        iVar2 = *(int *)(iVar3 + 4);
        if ((iVar2 == 0xa15380) || (iVar4 = FUN_006d5670(iVar2,0xa15380), iVar4 != 0)) {
          uVar7 = *(undefined4 *)(iVar3 + 0x84);
LAB_006d9776:
          piVar5 = (int *)FUN_006fbcc0(uVar7,param_2);
          if (piVar5 != (int *)0x0) {
            *piVar5 = *piVar5 + 1;
            piVar6 = piVar5;
            if (*(code **)(piVar5[1] + 0x88) != (code *)0x0) {
              piVar6 = (int *)(**(code **)(piVar5[1] + 0x88))
                                        (piVar5,-(uint)(*(uint *)(param_1 + 0xc) !=
                                                       *(uint *)(param_1 + 0x10)) &
                                                *(uint *)(param_1 + 0xc),iVar1);
              *piVar5 = *piVar5 + -1;
              if (*piVar5 == 0) {
                (**(code **)(piVar5[1] + 0x18))(piVar5);
              }
            }
            return piVar6;
          }
        }
        else if (iVar2 == 0xa1e968) {
          uVar7 = *(undefined4 *)(iVar3 + 0xc);
          goto LAB_006d9776;
        }
        piStack_8 = piStack_8 + 1;
        iVar11 = iVar11 + 1;
      } while (iVar11 < iVar8);
    }
  }
LAB_006d979a:
  piVar5 = (int *)FUN_006de610(param_1,param_2);
  return piVar5;
}

