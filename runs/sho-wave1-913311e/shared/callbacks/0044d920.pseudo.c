
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * __thiscall FUN_0044d920(char *param_1,undefined4 param_2,char *param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined *puVar5;
  int unaff_EDI;
  int *unaff_FS_OFFSET;
  char *pcVar6;
  undefined1 auStack_12 [2];
  char *pcStack_10;
  char *pcStack_c;
  
  pcStack_c = param_3;
  pcStack_10 = (char *)0x44d92c;
  iVar2 = FUN_006dfe20();
  if (iVar2 != 1) {
    pcStack_c = "SpaceID";
    pcStack_10 = (char *)0x1;
    piVar4 = (int *)FUN_00656d60();
    return piVar4;
  }
  pcStack_c = (char *)0x0;
  pcStack_10 = param_3;
  uVar3 = FUN_006dfe60();
  iVar2 = FUN_00657610(uVar3);
  if (iVar2 != 0) {
    return (int *)0x0;
  }
  pcStack_c = (char *)*unaff_FS_OFFSET;
  puVar1 = (undefined4 *)(_DAT_00a14188 ^ (uint)(auStack_12 + -6));
  *unaff_FS_OFFSET = (int)&pcStack_c;
  pcStack_10 = param_1;
  FUN_00574e60(&pcStack_10,param_1,0);
  FUN_00574140();
  if (puVar1 == (undefined4 *)0x0) {
    pcVar6 = "BigWorld.weather(): No space ID %d";
    puVar5 = PTR_DAT_00a17e2c;
  }
  else {
    piVar4 = (int *)puVar1[0x21];
    if (piVar4 != (int *)0x0) {
      *piVar4 = *piVar4 + 1;
      pcStack_10 = (char *)0xffffffff;
      if (puVar1 != (undefined4 *)0x0) {
        iVar2 = FUN_00401ae0();
        if ((iVar2 == 1) && (puVar1 != (undefined4 *)0x0)) {
          (**(code **)*puVar1)(1);
        }
      }
      *unaff_FS_OFFSET = unaff_EDI;
      return piVar4;
    }
    pcVar6 = "BigWorld.weather(): No weather object in space ID %d";
    puVar5 = PTR_DAT_00a170d4;
  }
  FUN_006e15d0(puVar5,pcVar6,param_1);
  pcStack_10 = (char *)0xffffffff;
  if (puVar1 != (undefined4 *)0x0) {
    iVar2 = FUN_00401ae0();
    if ((iVar2 == 1) && (puVar1 != (undefined4 *)0x0)) {
      (**(code **)*puVar1)(1);
    }
  }
  *unaff_FS_OFFSET = unaff_EDI;
  return (int *)0x0;
}

