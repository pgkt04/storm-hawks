
int * FUN_00755c80(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  undefined4 uStack_4;
  
  uStack_4 = 0;
  iVar1 = FUN_006e7b00(param_2,param_3,"O:enumerate",0xa35468,&uStack_4);
  if (iVar1 == 0) {
    return (int *)0x0;
  }
  piVar2 = (int *)(**(code **)(param_1 + 0x98))(param_1,0);
  if (piVar2 != (int *)0x0) {
    piVar2[2] = 0;
    iVar1 = FUN_00704b00(uStack_4);
    piVar2[3] = iVar1;
    if (iVar1 == 0) {
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        (**(code **)(piVar2[1] + 0x18))(piVar2);
        return (int *)0x0;
      }
    }
    else {
      iVar1 = FUN_006dff80(2,&DAT_00a163b8,&DAT_00a163b8);
      piVar2[4] = iVar1;
      if (iVar1 != 0) {
        return piVar2;
      }
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        (**(code **)(piVar2[1] + 0x18))(piVar2);
      }
    }
  }
  return (int *)0x0;
}

