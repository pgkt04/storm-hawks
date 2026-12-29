
undefined4 FUN_006da4b0(int param_1)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  int iVar6;
  int *piVar7;
  char *pcVar8;
  bool bVar9;
  
  iVar1 = *(int *)(param_1 + 4);
  piVar2 = (int *)func_0x006d9bd0(iVar1,0);
  if (piVar2 == (int *)0x0) {
    FUN_006e1160();
  }
  else {
    iVar6 = piVar2[1];
    if ((iVar6 != 0xa1b450) && (iVar3 = FUN_006d5670(iVar6,0xa1b450), iVar3 == 0)) {
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        (**(code **)(iVar6 + 0x18))(piVar2);
      }
      piVar2 = (int *)0x0;
    }
  }
  piVar4 = (int *)func_0x006d9a30(iVar1,0);
  if (piVar4 == (int *)0x0) {
    return 0;
  }
  if (piVar2 != (int *)0x0) {
    iVar6 = 0xc;
    bVar9 = true;
    piVar7 = piVar2 + 5;
    pcVar8 = "__builtin__";
    do {
      if (iVar6 == 0) break;
      iVar6 = iVar6 + -1;
      bVar9 = (char)*piVar7 == *pcVar8;
      piVar7 = (int *)((int)piVar7 + 1);
      pcVar8 = pcVar8 + 1;
    } while (bVar9);
    if (!bVar9) {
      uVar5 = FUN_006f2070("<%s.%s object at %p>",piVar2 + 5,piVar4 + 5,param_1);
      goto LAB_006da568;
    }
  }
  uVar5 = FUN_006f2070("<%s object at %p>",*(undefined4 *)(iVar1 + 0xc),param_1);
LAB_006da568:
  if ((piVar2 != (int *)0x0) && (*piVar2 = *piVar2 + -1, *piVar2 == 0)) {
    (**(code **)(piVar2[1] + 0x18))(piVar2);
  }
  *piVar4 = *piVar4 + -1;
  if (*piVar4 == 0) {
    (**(code **)(piVar4[1] + 0x18))(piVar4);
  }
  return uVar5;
}

