
int * FUN_006dd740(int param_1,int param_2)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  code *pcVar5;
  
  uVar1 = *(undefined4 *)(param_1 + 4);
  if (*(int *)(param_1 + 0x84) == 0) {
    iVar2 = FUN_006da5c0(param_1);
    if (iVar2 < 0) {
      return (int *)0x0;
    }
  }
  pcVar5 = (code *)0x0;
  piVar3 = (int *)FUN_006d6060(uVar1,param_2);
  if (piVar3 != (int *)0x0) {
    pcVar5 = *(code **)(piVar3[1] + 0x88);
    if ((pcVar5 != (code *)0x0) && (*(int *)(piVar3[1] + 0x8c) != 0)) {
      piVar3 = (int *)(*pcVar5)(piVar3,param_1,uVar1);
      return piVar3;
    }
    *piVar3 = *piVar3 + 1;
  }
  piVar4 = (int *)FUN_006d6060(param_1,param_2);
  if (piVar4 != (int *)0x0) {
    pcVar5 = *(code **)(piVar4[1] + 0x88);
    if ((piVar3 != (int *)0x0) && (*piVar3 = *piVar3 + -1, *piVar3 == 0)) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
    if (pcVar5 == (code *)0x0) {
      *piVar4 = *piVar4 + 1;
      return piVar4;
    }
    piVar3 = (int *)(*pcVar5)(piVar4,0,param_1);
    return piVar3;
  }
  if (pcVar5 != (code *)0x0) {
    piVar4 = (int *)(*pcVar5)(piVar3,param_1,uVar1);
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
    return piVar4;
  }
  if (piVar3 == (int *)0x0) {
    FUN_006e15d0(PTR_DAT_00a178f0,"type object \'%.50s\' has no attribute \'%.400s\'",
                 *(undefined4 *)(param_1 + 0xc),param_2 + 0x14);
    return (int *)0x0;
  }
  return piVar3;
}

