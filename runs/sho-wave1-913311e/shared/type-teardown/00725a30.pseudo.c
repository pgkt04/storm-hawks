
undefined4 FUN_00725a30(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uStack_8;
  int iStack_4;
  
  iVar1 = *(int *)(param_1 + 0x10);
  if (iVar1 == 0) {
LAB_00725a76:
    iStack_4 = 0;
    uStack_8 = 0;
  }
  else {
    if (*(int *)(iVar1 + 4) != 0xa16588) {
      iVar2 = FUN_006d5670(*(int *)(iVar1 + 4),0xa16588);
      if (iVar2 == 0) goto LAB_00725a76;
    }
    iStack_4 = iVar1 + 0xc;
    uStack_8 = FUN_006dfe20(iVar1);
  }
  iVar1 = param_3;
  if (param_3 == 0) {
LAB_00725b2a:
    iVar2 = 0;
    iVar6 = 0;
  }
  else {
    if (*(int *)(param_3 + 4) != 0xa1d1b8) {
      iVar2 = FUN_006d5670(*(int *)(param_3 + 4),0xa1d1b8);
      if (iVar2 == 0) goto LAB_00725b2a;
    }
    iVar2 = FUN_006fcf20(iVar1);
    iVar2 = iVar2 * 8;
    if (iVar2 == 0) {
      iVar2 = 1;
    }
    iVar2 = malloc(iVar2);
    if (iVar2 == 0) {
      FUN_006e1210();
      return 0;
    }
    iVar6 = 0;
    param_3 = 0;
    iVar3 = FUN_006fc050(iVar1,&param_3,iVar2,iVar2 + 4);
    if (iVar3 != 0) {
      iVar3 = iVar2;
      do {
        iVar6 = iVar6 + 2;
        iVar4 = FUN_006fc050(iVar1,&param_3,iVar3 + 8,iVar3 + 0xc);
        iVar3 = iVar3 + 8;
      } while (iVar4 != 0);
    }
    iVar6 = iVar6 / 2;
  }
  uVar5 = FUN_006dfe20(param_2,iVar2,iVar6,iStack_4,uStack_8,*(undefined4 *)(param_1 + 0x14));
  uVar5 = FUN_0070b600(*(undefined4 *)(param_1 + 8),*(undefined4 *)(param_1 + 0xc),0,param_2 + 0xc,
                       uVar5);
  if (iVar2 != 0) {
    free(iVar2);
  }
  return uVar5;
}

