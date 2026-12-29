
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089a2d0(void)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = _DAT_00a51b10;
  do {
    cVar1 = *pcVar2;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  _DAT_00a6ebf0 = pcVar2 + (1 - (int)(_DAT_00a51b10 + 1));
  return;
}

