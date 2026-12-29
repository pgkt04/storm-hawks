
undefined4 FUN_007065d0(int param_1,undefined4 param_2,undefined4 param_3)

{
  char *pcVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  int *piVar7;
  int iStack_8;
  int iStack_4;
  
  iStack_8 = 0;
  iStack_4 = -0x38d;
  if (param_1 != 0xa1e7e8) {
    uVar3 = FUN_00706760(param_1,param_2,param_3);
    return uVar3;
  }
  iVar4 = FUN_006e7b00(param_2,param_3,&UNK_008d76b8,0xa1e578,&iStack_8,&iStack_4);
  if (iVar4 != 0) {
    if (iStack_8 == 0) {
      uVar3 = FUN_007050a0(0);
      return uVar3;
    }
    if (iStack_4 == -0x38d) {
      uVar3 = FUN_00702cd0(iStack_8);
      return uVar3;
    }
    if ((*(int *)(iStack_8 + 4) == 0xa1b450) ||
       (iVar4 = FUN_006d5670(*(undefined4 *)(iStack_8 + 4),0xa1b450), iVar4 != 0)) {
      pcVar1 = (char *)(iStack_8 + 0x14);
      iVar4 = iStack_8 + 0x15;
      pcVar5 = pcVar1;
      do {
        cVar2 = *pcVar5;
        pcVar5 = pcVar5 + 1;
      } while (cVar2 != '\0');
      iVar6 = FUN_006ecc00(iStack_8);
      if ((int)pcVar5 - iVar4 == iVar6) {
        uVar3 = FUN_00705490(pcVar1,0,iStack_4);
        return uVar3;
      }
      piVar7 = (int *)FUN_006dddb0(iStack_8);
      if (piVar7 != (int *)0x0) {
        FUN_006e15d0(PTR_DAT_00a17e2c,"invalid literal for int() with base %d: %s",iStack_4,
                     piVar7 + 5);
        *piVar7 = *piVar7 + -1;
        if (*piVar7 == 0) {
          (**(code **)(piVar7[1] + 0x18))(piVar7);
        }
      }
      return 0;
    }
    if ((*(int *)(iStack_8 + 4) == 0xa23b20) ||
       (iVar4 = FUN_006d5670(*(undefined4 *)(iStack_8 + 4),0xa23b20), iVar4 != 0)) {
      uVar3 = FUN_00705660(*(undefined4 *)(iStack_8 + 0xc),*(undefined4 *)(iStack_8 + 8),iStack_4);
      return uVar3;
    }
    FUN_006e0f80(PTR_DAT_00a16b7c,"int() can\'t convert non-string with explicit base");
  }
  return 0;
}

