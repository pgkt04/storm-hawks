
undefined4 FUN_00724d00(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  int *piStack_c;
  int *piStack_8;
  int *piStack_4;
  
  piStack_c = (int *)0x0;
  piStack_8 = (int *)0x0;
  piStack_4 = (int *)0x0;
  piStack_10 = (int *)0x0;
  iVar1 = FUN_006e7b00(param_2,param_3,"|OOOO:property",0xa244ac,&piStack_c,&piStack_8,&piStack_4,
                       &piStack_10);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  if (piStack_c == (int *)&DAT_00a163b8) {
    piStack_c = (int *)0x0;
  }
  if (piStack_8 == (int *)&DAT_00a163b8) {
    piStack_8 = (int *)0x0;
  }
  if (piStack_4 == (int *)&DAT_00a163b8) {
    piStack_4 = (int *)0x0;
  }
  if (piStack_c != (int *)0x0) {
    *piStack_c = *piStack_c + 1;
  }
  if (piStack_8 != (int *)0x0) {
    *piStack_8 = *piStack_8 + 1;
  }
  if (piStack_4 != (int *)0x0) {
    *piStack_4 = *piStack_4 + 1;
  }
  piVar2 = piStack_10;
  if ((((piStack_10 == (int *)0x0) || (*piStack_10 = *piStack_10 + 1, piStack_10 == (int *)0x0)) ||
      (piStack_10 == (int *)&DAT_00a163b8)) && (piStack_c != (int *)0x0)) {
    piVar2 = (int *)FUN_006df760(piStack_c,"__doc__");
    if (piVar2 == (int *)0x0) {
      FUN_006e1160();
      piVar2 = piStack_10;
    }
    else if ((piStack_10 != (int *)0x0) && (*piStack_10 = *piStack_10 + -1, *piStack_10 == 0)) {
      (**(code **)(piStack_10[1] + 0x18))(piStack_10);
    }
  }
  *(int **)(param_1 + 8) = piStack_c;
  *(int **)(param_1 + 0xc) = piStack_8;
  *(int **)(param_1 + 0x10) = piStack_4;
  *(int **)(param_1 + 0x14) = piVar2;
  return 0;
}

