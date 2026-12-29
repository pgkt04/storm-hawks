
undefined4 FUN_00724350(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 uVar2;
  
  piVar1 = (int *)FUN_006f94a0(*(undefined4 *)(param_1 + 0x10),*(undefined4 *)(param_1 + 8),0);
  if (piVar1 == (int *)0x0) {
    return 0;
  }
  uVar2 = FUN_00707680(piVar1,param_2,param_3);
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  return uVar2;
}

