
undefined4 FUN_006d9c90(int param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  char *pcVar7;
  bool bVar8;
  char *pcStack_4;
  
  piVar1 = (int *)func_0x006d9bd0(param_1,0);
  if (piVar1 == (int *)0x0) {
    FUN_006e1160();
  }
  else {
    iVar5 = piVar1[1];
    if ((iVar5 != 0xa1b450) && (iVar2 = FUN_006d5670(iVar5,0xa1b450), iVar2 == 0)) {
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(iVar5 + 0x18))(piVar1);
      }
      piVar1 = (int *)0x0;
    }
  }
  piVar3 = (int *)func_0x006d9a30(param_1,0);
  if (piVar3 == (int *)0x0) {
    return 0;
  }
  pcStack_4 = "class";
  if ((*(uint *)(param_1 + 0x54) & 0x200) == 0) {
    pcStack_4 = "type";
  }
  if (piVar1 != (int *)0x0) {
    iVar5 = 0xc;
    bVar8 = true;
    piVar6 = piVar1 + 5;
    pcVar7 = "__builtin__";
    do {
      if (iVar5 == 0) break;
      iVar5 = iVar5 + -1;
      bVar8 = (char)*piVar6 == *pcVar7;
      piVar6 = (int *)((int)piVar6 + 1);
      pcVar7 = pcVar7 + 1;
    } while (bVar8);
    if (!bVar8) {
      uVar4 = FUN_006f2070("<%s \'%s.%s\'>",pcStack_4,piVar1 + 5,piVar3 + 5);
      goto LAB_006d9d5a;
    }
  }
  uVar4 = FUN_006f2070("<%s \'%s\'>",pcStack_4,*(undefined4 *)(param_1 + 0xc));
LAB_006d9d5a:
  if ((piVar1 != (int *)0x0) && (*piVar1 = *piVar1 + -1, *piVar1 == 0)) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  *piVar3 = *piVar3 + -1;
  if (*piVar3 == 0) {
    (**(code **)(piVar3[1] + 0x18))(piVar3);
  }
  return uVar4;
}

