
undefined4 FUN_0070e370(int *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int *piVar7;
  int *piVar8;
  undefined4 uStack_8;
  
  iVar6 = *(int *)((int)param_1 + 0xc);
  iVar4 = *(int *)((int)param_1 + 0x10);
  puVar1 = (undefined4 *)((int)param_1 + 8);
  piVar7 = (int *)0x0;
  piVar8 = (int *)&UNK_008d0e38;
  uStack_8 = 0;
  param_1 = (int *)&UNK_008d0e38;
  piVar2 = (int *)FUN_006df760(*puVar1,"__name__");
  if (piVar2 == (int *)0x0) {
    iVar3 = FUN_006e1110(PTR_DAT_00a178f0);
    if (iVar3 == 0) {
      return 0;
    }
    FUN_006e1160();
  }
  else if ((piVar2[1] == 0xa1b450) || (iVar3 = FUN_006d5670(piVar2[1],0xa1b450), iVar3 != 0)) {
    param_1 = piVar2 + 5;
  }
  else {
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
    piVar2 = (int *)0x0;
  }
  if (iVar4 != 0) {
    piVar7 = (int *)FUN_006df760(iVar4,"__name__");
    if (piVar7 == (int *)0x0) {
      iVar4 = FUN_006e1110(PTR_DAT_00a178f0);
      if (iVar4 == 0) {
        return 0;
      }
      FUN_006e1160();
    }
    else if ((piVar7[1] == 0xa1b450) || (iVar4 = FUN_006d5670(piVar7[1],0xa1b450), iVar4 != 0)) {
      piVar8 = piVar7 + 5;
    }
    else {
      *piVar7 = *piVar7 + -1;
      if (*piVar7 == 0) {
        (**(code **)(piVar7[1] + 0x18))(piVar7);
      }
      piVar7 = (int *)0x0;
    }
  }
  if (iVar6 == 0) {
    uStack_8 = FUN_006f2070("<unbound method %s.%s>",piVar8,param_1);
  }
  else {
    piVar5 = (int *)FUN_006dddb0(iVar6);
    if (piVar5 != (int *)0x0) {
      if ((piVar5[1] == 0xa1b450) || (iVar6 = FUN_006d5670(piVar5[1],0xa1b450), iVar6 != 0)) {
        uStack_8 = FUN_006f2070("<bound method %s.%s of %s>",piVar8,param_1,piVar5 + 5);
        *piVar5 = *piVar5 + -1;
        if (*piVar5 == 0) {
          (**(code **)(piVar5[1] + 0x18))(piVar5);
        }
      }
      else {
        *piVar5 = *piVar5 + -1;
        if (*piVar5 == 0) {
          (**(code **)(piVar5[1] + 0x18))(piVar5);
        }
      }
    }
  }
  if ((piVar2 != (int *)0x0) && (*piVar2 = *piVar2 + -1, *piVar2 == 0)) {
    (**(code **)(piVar2[1] + 0x18))(piVar2);
  }
  if ((piVar7 != (int *)0x0) && (*piVar7 = *piVar7 + -1, *piVar7 == 0)) {
    (**(code **)(piVar7[1] + 0x18))(piVar7);
  }
  return uStack_8;
}

