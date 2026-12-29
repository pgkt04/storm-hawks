
undefined4 FUN_00724200(int param_1,int param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  undefined4 uVar7;
  
  iVar2 = *(int *)(param_2 + 8);
  if (0 < iVar2) {
    iVar1 = *(int *)(param_2 + 0xc);
    iVar4 = func_0x00703ef0(iVar1,*(undefined4 *)(param_1 + 8));
    if (iVar4 != 0) {
      piVar5 = (int *)FUN_006f94a0(*(undefined4 *)(param_1 + 0x10),iVar1,0);
      if (piVar5 != (int *)0x0) {
        piVar6 = (int *)FUN_006e0410(param_2,1,iVar2);
        if (piVar6 != (int *)0x0) {
          uVar7 = FUN_00707680(piVar5,piVar6,param_3);
          *piVar6 = *piVar6 + -1;
          if (*piVar6 == 0) {
            (**(code **)(piVar6[1] + 0x18))(piVar6);
          }
          *piVar5 = *piVar5 + -1;
          if (*piVar5 == 0) {
            (**(code **)(piVar5[1] + 0x18))(piVar5);
          }
          return uVar7;
        }
        *piVar5 = *piVar5 + -1;
        if (*piVar5 == 0) {
          (**(code **)(piVar5[1] + 0x18))(piVar5);
        }
      }
      return 0;
    }
    if (*(int *)(param_1 + 0xc) == 0) {
LAB_007242a4:
      puVar3 = &UNK_008d0e38;
    }
    else {
      iVar2 = *(int *)(*(int *)(param_1 + 0xc) + 4);
      if (iVar2 != 0xa1b450) {
        iVar2 = FUN_006d5670(iVar2,0xa1b450);
        if (iVar2 == 0) goto LAB_007242a4;
      }
      puVar3 = (undefined *)(*(int *)(param_1 + 0xc) + 0x14);
    }
    FUN_006e15d0(PTR_DAT_00a16b7c,
                 "descriptor \'%.200s\' requires a \'%.100s\' object but received a \'%.100s\'",
                 puVar3,*(undefined4 *)(*(int *)(param_1 + 8) + 0xc),
                 *(undefined4 *)(*(int *)(iVar1 + 4) + 0xc));
    return 0;
  }
  if (*(int *)(param_1 + 0xc) == 0) {
LAB_0072423e:
    puVar3 = &UNK_008d0e38;
  }
  else {
    iVar2 = *(int *)(*(int *)(param_1 + 0xc) + 4);
    if (iVar2 != 0xa1b450) {
      iVar2 = FUN_006d5670(iVar2,0xa1b450);
      if (iVar2 == 0) goto LAB_0072423e;
    }
    puVar3 = (undefined *)(*(int *)(param_1 + 0xc) + 0x14);
  }
  FUN_006e15d0(PTR_DAT_00a16b7c,"descriptor \'%.300s\' of \'%.100s\' object needs an argument",
               puVar3,*(undefined4 *)(*(int *)(param_1 + 8) + 0xc));
  return 0;
}

