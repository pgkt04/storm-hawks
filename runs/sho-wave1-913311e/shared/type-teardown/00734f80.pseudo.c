
undefined4 FUN_00734f80(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int *piVar5;
  int iStack_3c;
  int iStack_38;
  int iStack_34;
  int iStack_30;
  undefined4 uStack_2c;
  undefined1 auStack_28 [4];
  undefined1 auStack_24 [4];
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  piVar4 = (int *)0x0;
  uStack_2c = 0;
  iStack_3c = 0;
  iStack_38 = 0;
  piVar5 = (int *)0x0;
  iVar1 = FUN_006e7c80(param_2,"iiiiSO!O!O!SSiS|O!O!:code",&iStack_30,&iStack_34,&uStack_4,&uStack_8
                       ,&uStack_c,0xa16588,&uStack_10,0xa16588,auStack_28,0xa16588,auStack_24,
                       &uStack_14,&uStack_18,&uStack_1c,&uStack_20,0xa16588,&iStack_3c,0xa16588,
                       &iStack_38);
  if (iVar1 == 0) {
    return 0;
  }
  if (iStack_30 < 0) {
    FUN_006e0f80(PTR_DAT_00a17e2c,"code: argcount must not be negative");
    return uStack_2c;
  }
  if (iStack_34 < 0) {
    FUN_006e0f80(PTR_DAT_00a17e2c,"code: nlocals must not be negative");
    return uStack_2c;
  }
  piVar2 = (int *)FUN_00734ea0();
  if (piVar2 != (int *)0x0) {
    piVar3 = (int *)FUN_00734ea0();
    if (piVar3 != (int *)0x0) {
      if (iStack_3c == 0) {
        piVar4 = (int *)FUN_006dfd20(0);
      }
      else {
        piVar4 = (int *)FUN_00734ea0();
      }
      if (piVar4 != (int *)0x0) {
        if (iStack_38 == 0) {
          piVar5 = (int *)FUN_006dfd20(0);
        }
        else {
          piVar5 = (int *)FUN_00734ea0();
        }
        if (piVar5 != (int *)0x0) {
          uStack_2c = FUN_00734bb0(iStack_30,iStack_34,uStack_4,uStack_8,uStack_c,uStack_10,piVar2,
                                   piVar3,piVar4,piVar5,uStack_14,uStack_18,uStack_1c,uStack_20);
        }
      }
    }
    *piVar2 = *piVar2 + -1;
    if (*piVar2 == 0) {
      (**(code **)(piVar2[1] + 0x18))(piVar2);
    }
    if ((piVar3 != (int *)0x0) && (*piVar3 = *piVar3 + -1, *piVar3 == 0)) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
    if ((piVar4 != (int *)0x0) && (*piVar4 = *piVar4 + -1, *piVar4 == 0)) {
      (**(code **)(piVar4[1] + 0x18))(piVar4);
    }
    if ((piVar5 != (int *)0x0) && (*piVar5 = *piVar5 + -1, *piVar5 == 0)) {
      (**(code **)(piVar5[1] + 0x18))(piVar5);
    }
  }
  return uStack_2c;
}

