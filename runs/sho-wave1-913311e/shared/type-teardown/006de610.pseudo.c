
int * FUN_006de610(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined4 uVar5;
  int *piVar6;
  code *pcVar7;
  int *piVar8;
  int iVar9;
  int *piStack_8;
  
  iVar1 = *(int *)(param_1 + 4);
  piVar8 = (int *)0x0;
  piStack_8 = (int *)0x0;
  if ((param_2[1] == 0xa1b450) || (iVar4 = FUN_006d5670(param_2[1],0xa1b450), iVar4 != 0)) {
    *param_2 = *param_2 + 1;
  }
  else {
    if ((param_2[1] != 0xa23b20) && (iVar4 = FUN_006d5670(param_2[1],0xa23b20), iVar4 == 0)) {
      FUN_006e15d0(PTR_DAT_00a16b7c,"attribute name must be string, not \'%.200s\'",
                   *(undefined4 *)(param_2[1] + 0xc));
      return (int *)0x0;
    }
    param_2 = (int *)FUN_0071fb20(param_2,0,0);
    if (param_2 == (int *)0x0) {
      return (int *)0x0;
    }
  }
  if ((*(int *)(iVar1 + 0x84) != 0) || (iVar4 = FUN_006da5c0(iVar1), piVar6 = piStack_8, -1 < iVar4)
     ) {
    iVar4 = *(int *)(*(int *)(iVar1 + 0xac) + 8);
    iVar9 = 0;
    if (0 < iVar4) {
      piVar6 = (int *)(*(int *)(iVar1 + 0xac) + 0xc);
      do {
        iVar2 = *piVar6;
        if (*(int *)(iVar2 + 4) == 0xa1e968) {
          uVar5 = *(undefined4 *)(iVar2 + 0xc);
        }
        else {
          uVar5 = *(undefined4 *)(iVar2 + 0x84);
        }
        piVar8 = (int *)FUN_006fbcc0(uVar5,param_2);
        if (piVar8 != (int *)0x0) {
          *piVar8 = *piVar8 + 1;
          break;
        }
        iVar9 = iVar9 + 1;
        piVar6 = piVar6 + 1;
      } while (iVar9 < iVar4);
    }
    pcVar7 = (code *)0x0;
    if ((((piVar8 == (int *)0x0) || (iVar4 = piVar8[1], (*(uint *)(iVar4 + 0x54) & 0x100) == 0)) ||
        (pcVar7 = *(code **)(iVar4 + 0x88), pcVar7 == (code *)0x0)) || (*(int *)(iVar4 + 0x8c) == 0)
       ) {
      iVar4 = *(int *)(iVar1 + 0x90);
      if (iVar4 != 0) {
        if (iVar4 < 0) {
          iVar9 = *(int *)(param_1 + 8);
          if (iVar9 < 0) {
            iVar9 = -iVar9;
          }
          iVar4 = iVar4 + (*(int *)(iVar1 + 0x14) * iVar9 + 3 + *(int *)(iVar1 + 0x10) & 0xfffffffcU
                          );
        }
        piVar3 = *(int **)(iVar4 + param_1);
        if (piVar3 != (int *)0x0) {
          *piVar3 = *piVar3 + 1;
          piStack_8 = (int *)FUN_006fbcc0(piVar3,param_2);
          if (piStack_8 != (int *)0x0) {
            *piStack_8 = *piStack_8 + 1;
            if ((piVar8 != (int *)0x0) && (*piVar8 = *piVar8 + -1, *piVar8 == 0)) {
              (**(code **)(piVar8[1] + 0x18))(piVar8);
            }
            *piVar3 = *piVar3 + -1;
            piVar6 = piStack_8;
            if (*piVar3 == 0) {
              (**(code **)(piVar3[1] + 0x18))(piVar3);
            }
            goto LAB_006de84f;
          }
          *piVar3 = *piVar3 + -1;
          if (*piVar3 == 0) {
            (**(code **)(piVar3[1] + 0x18))(piVar3);
          }
        }
      }
      if (pcVar7 == (code *)0x0) {
        piVar6 = piVar8;
        if (piVar8 == (int *)0x0) {
          FUN_006e15d0(PTR_DAT_00a178f0,"\'%.50s\' object has no attribute \'%.400s\'",
                       *(undefined4 *)(iVar1 + 0xc),param_2 + 5);
          piVar6 = piStack_8;
        }
      }
      else {
        piVar6 = (int *)(*pcVar7)(piVar8,param_1,*(undefined4 *)(param_1 + 4));
        *piVar8 = *piVar8 + -1;
        if (*piVar8 == 0) {
          (**(code **)(piVar8[1] + 0x18))(piVar8);
        }
      }
    }
    else {
      piVar6 = (int *)(*pcVar7)(piVar8,param_1,*(undefined4 *)(param_1 + 4));
      *piVar8 = *piVar8 + -1;
      if (*piVar8 == 0) {
        (**(code **)(piVar8[1] + 0x18))(piVar8);
      }
    }
  }
LAB_006de84f:
  piStack_8 = piVar6;
  *param_2 = *param_2 + -1;
  if (*param_2 == 0) {
    (**(code **)(param_2[1] + 0x18))(param_2);
  }
  return piStack_8;
}

