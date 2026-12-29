
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00660da0(int param_1)

{
  char *pcVar1;
  char *pcVar2;
  int *piVar3;
  int iVar4;
  undefined1 auStack_f8 [28];
  float fStack_dc;
  undefined1 auStack_d8 [11];
  char cStack_cd;
  char acStack_cc [136];
  uint uStack_44;
  
  if (param_1 == 0) {
    piVar3 = (int *)0x0;
  }
  else {
    piVar3 = (int *)(param_1 + -4);
  }
  uStack_44 = _DAT_00a14188 ^ (uint)auStack_f8;
  (**(code **)(*piVar3 + 4))(auStack_d8);
  acStack_cc[0] = '(';
  acStack_cc[1] = '\0';
  iVar4 = 0;
  do {
    if (0 < iVar4) {
      pcVar2 = &cStack_cd;
      do {
        pcVar1 = pcVar2;
        pcVar2 = pcVar1 + 1;
      } while (pcVar1[1] != '\0');
      pcVar2[0] = ',';
      pcVar2[1] = ' ';
      pcVar1[3] = '\0';
    }
    pcVar2 = &cStack_cd;
    do {
      pcVar2 = pcVar2 + 1;
    } while (*pcVar2 != '\0');
    sprintf(pcVar2,&UNK_008a83a8,(double)*(float *)(auStack_f8 + iVar4 * 4 + 0x1c));
    iVar4 = iVar4 + 1;
  } while (iVar4 < 4);
  pcVar2 = &cStack_cd;
  do {
    pcVar1 = pcVar2 + 1;
    pcVar2 = pcVar2 + 1;
  } while (*pcVar1 != '\0');
  pcVar2[0] = ')';
  pcVar2[1] = '\0';
  FUN_006ecac0();
  FUN_00694b8e();
  return;
}

