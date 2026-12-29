
void FUN_0074fdd0(int *param_1)

{
  int *piVar1;
  int *piVar2;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  piVar1 = param_1;
  if ((param_1[2] != 0) && (*(int *)(param_1[2] + 0x24) != 0)) {
    *param_1 = 1;
    FUN_006e1130(&uStack_4,&uStack_8,&param_1);
    piVar2 = (int *)FUN_0074fd40(piVar1,0);
    if (piVar2 == (int *)0x0) {
      FUN_006e1780(piVar1);
    }
    else {
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        (**(code **)(piVar2[1] + 0x18))(piVar2);
      }
    }
    FUN_006e0e00(uStack_4,uStack_8,param_1);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 != 0) {
      *piVar1 = *piVar1;
    }
  }
  return;
}

