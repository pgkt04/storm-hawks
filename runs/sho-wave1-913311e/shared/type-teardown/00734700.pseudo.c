
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00734700(int param_1,undefined4 param_2,undefined4 param_3)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  float10 fVar6;
  float10 fVar7;
  int *piStack_28;
  int iStack_24;
  double dStack_20;
  double dStack_18;
  double dStack_10;
  
  bVar1 = false;
  iVar5 = 0;
  piStack_28 = (int *)&DAT_00a191d8;
  iStack_24 = 0;
  iVar2 = FUN_006e7b00(param_2,param_3,"|OO:complex",0xa2702c,&piStack_28,&iStack_24);
  if (iVar2 == 0) {
    return (int *)0x0;
  }
  iVar2 = piStack_28[1];
  if (((iVar2 == 0xa27190) && (iStack_24 == 0)) && (param_1 == 0xa27190)) {
    *piStack_28 = *piStack_28 + 1;
    return piStack_28;
  }
  if (((iVar2 == 0xa1b450) || (iVar2 = FUN_006d5670(iVar2,0xa1b450), iVar2 != 0)) ||
     ((piStack_28[1] == 0xa23b20 || (iVar2 = FUN_006d5670(piStack_28[1],0xa23b20), iVar2 != 0)))) {
    if (iStack_24 == 0) {
      piVar3 = (int *)FUN_00734250();
      return piVar3;
    }
    FUN_006e0f80(PTR_DAT_00a16b7c,"complex() can\'t take second arg if first is a string");
    return (int *)0x0;
  }
  if ((iStack_24 != 0) &&
     (((*(int *)(iStack_24 + 4) == 0xa1b450 ||
       (iVar2 = FUN_006d5670(*(undefined4 *)(iStack_24 + 4),0xa1b450), iVar2 != 0)) ||
      ((*(int *)(iStack_24 + 4) == 0xa23b20 ||
       (iVar2 = FUN_006d5670(*(undefined4 *)(iStack_24 + 4),0xa23b20), iVar2 != 0)))))) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"complex() second arg can\'t be a string");
    return (int *)0x0;
  }
  if ((_DAT_00a6dcd8 == 0) && (_DAT_00a6dcd8 = FUN_006f1a70(), _DAT_00a6dcd8 == 0)) {
    return (int *)0x0;
  }
  piVar3 = (int *)FUN_006de330(piStack_28,_DAT_00a6dcd8);
  if (piVar3 == (int *)0x0) {
    FUN_006e1160();
  }
  else {
    piVar4 = (int *)FUN_006dfd20();
    if (piVar4 == (int *)0x0) {
      return (int *)0x0;
    }
    piStack_28 = (int *)FUN_00707680();
    *piVar4 = *piVar4 + -1;
    if (*piVar4 == 0) {
      (**(code **)(piVar4[1] + 0x18))();
    }
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))();
    }
    if (piStack_28 == (int *)0x0) {
      return (int *)0x0;
    }
    bVar1 = true;
  }
  iVar2 = piStack_28[1];
  if (iStack_24 != 0) {
    iVar5 = *(int *)(*(int *)(iStack_24 + 4) + 0x30);
  }
  if (((*(int *)(iVar2 + 0x30) == 0) || (*(int *)(*(int *)(iVar2 + 0x30) + 0x50) == 0)) ||
     ((iStack_24 != 0 && ((iVar5 == 0 || (*(int *)(iVar5 + 0x50) == 0)))))) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"complex() argument must be a string or a number");
    if ((bVar1) && (*piStack_28 = *piStack_28 + -1, *piStack_28 == 0)) {
      (**(code **)(piStack_28[1] + 0x18))();
    }
    return (int *)0x0;
  }
  if ((iVar2 == 0xa27190) || (iVar2 = FUN_006d5670(iVar2,0xa27190), iVar2 != 0)) {
    dStack_20 = *(double *)(piStack_28 + 2);
    dStack_18 = *(double *)(piStack_28 + 4);
    if ((bVar1) && (*piStack_28 = *piStack_28 + -1, *piStack_28 == 0)) {
      (**(code **)(piStack_28[1] + 0x18))();
    }
  }
  else {
    piVar3 = (int *)FUN_00703050();
    if ((bVar1) && (*piStack_28 = *piStack_28 + -1, *piStack_28 == 0)) {
      (**(code **)(piStack_28[1] + 0x18))();
    }
    if (piVar3 == (int *)0x0) {
      return (int *)0x0;
    }
    if ((piVar3[1] != 0xa1e4b8) && (iVar2 = FUN_006d5670(piVar3[1],0xa1e4b8), iVar2 == 0)) {
      FUN_006e0f80(PTR_DAT_00a16b7c,"float(r) didn\'t return a float");
      *piVar3 = *piVar3 + -1;
      if (*piVar3 == 0) {
        (**(code **)(piVar3[1] + 0x18))();
        return (int *)0x0;
      }
      return (int *)0x0;
    }
    fVar6 = (float10)FUN_006ff3e0();
    dStack_20 = (double)fVar6;
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))();
    }
    dStack_18 = 0.0;
  }
  if (iStack_24 == 0) {
    fVar6 = (float10)0;
    fVar7 = fVar6;
  }
  else if ((*(int *)(iStack_24 + 4) == 0xa27190) ||
          (iVar2 = FUN_006d5670(*(undefined4 *)(iStack_24 + 4),0xa27190), iVar2 != 0)) {
    fVar6 = (float10)*(double *)(iStack_24 + 8);
    fVar7 = (float10)*(double *)(iStack_24 + 0x10);
  }
  else {
    piVar3 = (int *)(**(code **)(iVar5 + 0x50))();
    if (piVar3 == (int *)0x0) {
      return (int *)0x0;
    }
    fVar6 = (float10)FUN_006ff3e0();
    dStack_10 = (double)fVar6;
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))();
      fVar6 = (float10)dStack_10;
    }
    fVar7 = (float10)0;
  }
  piVar3 = (int *)FUN_007331a0((double)((float10)dStack_20 - fVar7),
                               (double)(fVar6 + (float10)dStack_18));
  return piVar3;
}

