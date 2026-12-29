
int * FUN_007247f0(int param_1)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  
  piVar1 = (int *)FUN_006ddeb0(*(undefined4 *)(param_1 + 8));
  if (piVar1 == (int *)0x0) {
    return (int *)0x0;
  }
  if ((piVar1[1] != 0xa23b20) && (iVar2 = FUN_006d5670(piVar1[1],0xa23b20), iVar2 == 0)) {
    return piVar1;
  }
  piVar3 = (int *)FUN_0071fb20(piVar1,0,0);
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  if (piVar3 == (int *)0x0) {
    return (int *)0x0;
  }
  return piVar3;
}

