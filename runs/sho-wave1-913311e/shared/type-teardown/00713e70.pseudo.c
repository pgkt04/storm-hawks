
undefined4 FUN_00713e70(int param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  int *piVar6;
  int iStack_8;
  int iStack_4;
  
  iStack_8 = 0;
  iStack_4 = -0x38d;
  if (param_1 != 0xa1f400) {
    uVar2 = FUN_00714000(param_1,param_2,param_3);
    return uVar2;
  }
  iVar3 = FUN_006e7b00(param_2,param_3,&UNK_008d8978,0xa1f1e0,&iStack_8,&iStack_4);
  if (iVar3 != 0) {
    if (iStack_8 == 0) {
      uVar2 = FUN_00710690(0);
      return uVar2;
    }
    if (iStack_4 == -0x38d) {
      uVar2 = FUN_00702ec0(iStack_8);
      return uVar2;
    }
    if ((*(int *)(iStack_8 + 4) != 0xa1b450) &&
       (iVar3 = FUN_006d5670(*(undefined4 *)(iStack_8 + 4),0xa1b450), iVar3 == 0)) {
      if ((*(int *)(iStack_8 + 4) == 0xa23b20) ||
         (iVar3 = FUN_006d5670(*(undefined4 *)(iStack_8 + 4),0xa23b20), iVar3 != 0)) {
        uVar2 = FUN_00712590(*(undefined4 *)(iStack_8 + 0xc),*(undefined4 *)(iStack_8 + 8),iStack_4)
        ;
        return uVar2;
      }
      FUN_006e0f80(PTR_DAT_00a16b7c,"long() can\'t convert non-string with explicit base");
      return 0;
    }
    pcVar4 = (char *)(iStack_8 + 0x14);
    iVar3 = iStack_8 + 0x15;
    do {
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar1 != '\0');
    iVar5 = FUN_006ecc00(iStack_8);
    if ((int)pcVar4 - iVar3 == iVar5) {
      uVar2 = FUN_007120f0(iStack_8 + 0x14,0,iStack_4);
      return uVar2;
    }
    piVar6 = (int *)FUN_006dddb0(iStack_8);
    if (piVar6 != (int *)0x0) {
      FUN_006e15d0(PTR_DAT_00a17e2c,"invalid literal for long() with base %d: %s",iStack_4,
                   piVar6 + 5);
      *piVar6 = *piVar6 + -1;
      if (*piVar6 == 0) {
        (**(code **)(piVar6[1] + 0x18))(piVar6);
      }
    }
  }
  return 0;
}

