
int FUN_006fd170(int *param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  
  piVar3 = param_2;
  iVar2 = (int)param_1;
  if (*(int *)((int)param_1 + 0xc) < param_2[3]) {
    return -1;
  }
  if (param_2[3] < *(int *)((int)param_1 + 0xc)) {
    return 1;
  }
  piVar4 = (int *)0x0;
  param_1 = (int *)0x0;
  piVar1 = (int *)FUN_006fcfc0(iVar2,param_2,&param_2);
  if (piVar1 == (int *)0x0) {
    iVar2 = FUN_006e0fc0();
    iVar2 = -(uint)(iVar2 != 0);
    goto LAB_006fd235;
  }
  piVar3 = (int *)FUN_006fcfc0(piVar3,iVar2,&param_1);
  piVar4 = param_1;
  if (piVar3 == (int *)0x0) {
    iVar2 = FUN_006e0fc0();
    if (iVar2 == 0) goto LAB_006fd1e5;
    iVar2 = -1;
  }
  else {
LAB_006fd1e5:
    iVar2 = 0;
    if (piVar3 != (int *)0x0) {
      iVar2 = FUN_006df3d0(piVar1,piVar3);
      if (iVar2 != 0) goto LAB_006fd20f;
    }
    if (piVar4 != (int *)0x0) {
      iVar2 = FUN_006df3d0(param_2,piVar4);
    }
  }
LAB_006fd20f:
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  if ((piVar3 != (int *)0x0) && (*piVar3 = *piVar3 + -1, *piVar3 == 0)) {
    (**(code **)(piVar3[1] + 0x18))(piVar3);
  }
LAB_006fd235:
  if ((param_2 != (int *)0x0) && (*param_2 = *param_2 + -1, *param_2 == 0)) {
    (**(code **)(param_2[1] + 0x18))(param_2);
  }
  if ((piVar4 != (int *)0x0) && (*piVar4 = *piVar4 + -1, *piVar4 == 0)) {
    (**(code **)(piVar4[1] + 0x18))(piVar4);
  }
  return iVar2;
}

