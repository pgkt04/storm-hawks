
undefined4 FUN_00724c70(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  char *pcVar2;
  int *piVar3;
  
  if (param_3 == 0) {
    iVar1 = *(int *)(param_1 + 0x10);
  }
  else {
    iVar1 = *(int *)(param_1 + 0xc);
  }
  if (iVar1 == 0) {
    pcVar2 = "can\'t delete attribute";
    if (param_3 != 0) {
      pcVar2 = "can\'t set attribute";
    }
    FUN_006e0f80(PTR_DAT_00a178f0,pcVar2);
  }
  else {
    if (param_3 == 0) {
      piVar3 = (int *)FUN_00703800(iVar1,&UNK_008abe4c,param_2);
    }
    else {
      piVar3 = (int *)FUN_00703800(iVar1,&UNK_008d1614,param_2,param_3);
    }
    if (piVar3 != (int *)0x0) {
      *piVar3 = *piVar3 + -1;
      if (*piVar3 == 0) {
        (**(code **)(piVar3[1] + 0x18))(piVar3);
      }
      return 0;
    }
  }
  return 0xffffffff;
}

