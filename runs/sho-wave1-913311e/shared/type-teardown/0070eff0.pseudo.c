
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0070eff0(int *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 *puVar3;
  int *piVar4;
  int *piVar5;
  int *piVar6;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  piVar4 = param_1;
  piVar2 = param_1 + -4;
  param_1[-2] = -2;
  *(int *)param_1[-3] = param_1[-4];
  *(int *)(*piVar2 + 4) = param_1[-3];
  *piVar2 = 0;
  if (param_1[4] != 0) {
    FUN_006fb590(param_1);
  }
  *piVar4 = 1;
  FUN_006e1130(&uStack_4,&uStack_8,&param_1);
  if ((((_DAT_00a6d3e4 != 0) || (_DAT_00a6d3e4 = FUN_006f1a70("__del__"), _DAT_00a6d3e4 != 0)) ||
      (FUN_006e1780(piVar4), _DAT_00a6d3e4 != 0)) &&
     (piVar5 = (int *)FUN_0070c960(), piVar5 != (int *)0x0)) {
    piVar6 = (int *)FUN_00707680(piVar5,0,0);
    if (piVar6 == (int *)0x0) {
      FUN_006e1780(piVar5);
    }
    else {
      *piVar6 = *piVar6 + -1;
      if (*piVar6 == 0) {
        (**(code **)(piVar6[1] + 0x18))(piVar6);
      }
    }
    *piVar5 = *piVar5 + -1;
    if (*piVar5 == 0) {
      (**(code **)(piVar5[1] + 0x18))(piVar5);
    }
  }
  FUN_006e0e00(uStack_4,uStack_8,param_1);
  *piVar4 = *piVar4 + -1;
  if (*piVar4 != 0) {
    *piVar4 = *piVar4;
    if (piVar4[-2] != -2) {
      FUN_006e86f0("GC object already tracked");
    }
    piVar4[-2] = -3;
    *piVar2 = (int)PTR_LOOP_00a1d558;
    puVar3 = *(undefined4 **)(PTR_LOOP_00a1d558 + 4);
    piVar4[-3] = (int)puVar3;
    *puVar3 = piVar2;
    *(int **)(PTR_LOOP_00a1d558 + 4) = piVar2;
    return;
  }
  iVar1 = piVar4[4];
  while (iVar1 != 0) {
    FUN_006f9c70(piVar4[4]);
    iVar1 = piVar4[4];
  }
  *(int *)piVar4[2] = *(int *)piVar4[2] + -1;
  piVar2 = (int *)piVar4[2];
  if (*piVar2 == 0) {
    (**(code **)(piVar2[1] + 0x18))(piVar2);
  }
  piVar2 = (int *)piVar4[3];
  if (piVar2 != (int *)0x0) {
    *piVar2 = *piVar2 + -1;
    piVar2 = (int *)piVar4[3];
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
  }
  FUN_006fefd0(piVar4);
  return;
}

