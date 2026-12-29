
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_006debe0(void)

{
  int iVar1;
  char *pcVar2;
  int *piVar3;
  int *piVar4;
  char *pcVar5;
  char *pcStack00000004;
  int *piStack_4;
  
  pcStack00000004 = "NotImplemented";
  pcVar2 = "NotImplemented";
  do {
    pcVar5 = pcVar2;
    pcVar2 = pcVar5 + 1;
  } while (*pcVar5 != '\0');
  pcVar2 = pcVar5 + -0x8d1cb8;
  if ((char *)0x7fffffff < pcVar2) {
    FUN_006e0f80(PTR_DAT_00a18598,"string is too long for a Python string");
    return (int *)0x0;
  }
  if (pcVar2 == (char *)0x0) {
    piVar3 = _DAT_00a6c63c;
    if (_DAT_00a6c63c != (int *)0x0) {
      *_DAT_00a6c63c = *_DAT_00a6c63c + 1;
      return piVar3;
    }
  }
  else if ((pcVar2 == (char *)0x1) && (piVar3 = piRam00a6c778, piRam00a6c778 != (int *)0x0)) {
    *piRam00a6c778 = *piRam00a6c778 + 1;
    return piVar3;
  }
  piVar3 = (int *)FUN_00723860(pcVar5 + -0x8d1ca0);
  if (piVar3 == (int *)0x0) {
    piStack_4 = (int *)PTR_DAT_00a188a8;
    iVar1 = FUN_006e0fd0(*(undefined4 *)(_DAT_00a6d67c + 0x28));
    if (iVar1 == 0) {
      if (_DAT_00a6c578 != (int *)0x0) {
        piStack_4 = _DAT_00a6c578;
        FUN_006e0e90(PTR_DAT_00a188a8);
        return (int *)0x0;
      }
      piStack_4 = (int *)PTR_DAT_00a188a8;
      FUN_006e0f10();
    }
    return (int *)0x0;
  }
  pcVar5 = pcVar5 + -0x8d1cb7;
  piVar3[2] = (int)pcVar2;
  piVar3[1] = 0xa1b450;
  *piVar3 = 1;
  piVar3[3] = -1;
  piVar3[4] = 0;
  piVar4 = piVar3 + 5;
  if (pcVar5 < (char *)0x10) {
    if (pcVar5 != (char *)0x0) {
      iVar1 = (int)"NotImplemented" - (int)piVar4;
      do {
        *(undefined1 *)piVar4 = *(undefined1 *)(iVar1 + (int)piVar4);
        piVar4 = (int *)((int)piVar4 + 1);
        pcVar5 = pcVar5 + -1;
      } while (pcVar5 != (char *)0x0);
    }
  }
  else {
    memcpy(piVar4,"NotImplemented",pcVar5);
  }
  piStack_4 = piVar3;
  if (pcVar2 == (char *)0x0) {
    FUN_006ec890(&piStack_4);
    *piStack_4 = *piStack_4 + 1;
    _DAT_00a6c63c = piStack_4;
    return piStack_4;
  }
  if (pcVar2 == (char *)0x1) {
    FUN_006ec890(&piStack_4);
    piRam00a6c778 = piStack_4;
    *piStack_4 = *piStack_4 + 1;
  }
  return piStack_4;
}

