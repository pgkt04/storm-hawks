
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00720180(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int iStack_c;
  int iStack_8;
  int iStack_4;
  
  iStack_c = 0;
  iStack_8 = 0;
  iStack_4 = 0;
  if (param_1 != 0xa23b20) {
    piVar2 = (int *)FUN_00720300(param_1,param_2,param_3);
    return piVar2;
  }
  iVar3 = FUN_006e7b90(param_2,param_3,"|Oss:unicode",0xa23a20,&iStack_c,&iStack_8,&iStack_4);
  piVar2 = _DAT_00a6dbb0;
  if (iVar3 == 0) {
    return (int *)0x0;
  }
  if (iStack_c != 0) {
    if ((iStack_8 == 0) && (iStack_4 == 0)) {
      piVar2 = (int *)FUN_006defe0(iStack_c);
      return piVar2;
    }
    piVar2 = (int *)FUN_00720070(iStack_c,iStack_8,iStack_4);
    return piVar2;
  }
  piVar4 = _DAT_00a6dbb4;
  if (_DAT_00a6dbb4 != (int *)0x0) {
    *_DAT_00a6dbb4 = *_DAT_00a6dbb4 + 1;
    return piVar4;
  }
  if (_DAT_00a6dbb0 == (int *)0x0) {
    piVar2 = (int *)FUN_006ddd80(0xa23b20);
    if (piVar2 == (int *)0x0) {
      return (int *)0x0;
    }
    iVar3 = malloc(2);
    piVar2[3] = iVar3;
  }
  else {
    piVar4 = (int *)*_DAT_00a6dbb0;
    _DAT_00a6d7ac = _DAT_00a6d7ac + -1;
    if (_DAT_00a6dbb0[3] == 0) {
      _DAT_00a6dbb0 = piVar4;
      iVar3 = malloc(2);
      piVar2[3] = iVar3;
    }
    else {
      piVar1 = _DAT_00a6dbb0 + 2;
      _DAT_00a6dbb0 = piVar4;
      if ((*piVar1 < 0) && (iVar3 = FUN_00717680(), iVar3 < 0)) {
        free(piVar2[3]);
        FUN_007239c0(piVar2);
        return (int *)0x0;
      }
    }
    piVar2[1] = 0xa23b20;
    *piVar2 = 1;
  }
  if ((undefined2 *)piVar2[3] == (undefined2 *)0x0) {
    FUN_006e1210();
    FUN_007239c0(piVar2);
    return (int *)0x0;
  }
  *(undefined2 *)piVar2[3] = 0;
  *(undefined2 *)piVar2[3] = 0;
  piVar2[2] = 0;
  piVar2[5] = 0;
  piVar2[4] = -1;
  return piVar2;
}

