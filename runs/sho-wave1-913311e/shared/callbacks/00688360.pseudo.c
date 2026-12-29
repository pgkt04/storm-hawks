
undefined4 FUN_00688360(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  int iStack_30;
  undefined4 *puStack_2c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  char *pcStack_c;
  int iStack_8;
  int *piStack_4;
  
  piStack_4 = (int *)param_2;
  iStack_8 = 0x68836a;
  iVar5 = FUN_006dfe20();
  if (iVar5 != 0) {
    piStack_4 = (int *)0x0;
    iStack_8 = 0;
    pcStack_c = "graphicsSettings";
    uStack_10 = 0x688384;
    uVar3 = FUN_00656d60();
    return uVar3;
  }
  puStack_2c = (undefined4 *)0x6881ec;
  iVar5 = FUN_005d93f0();
  if (*(int *)(iVar5 + 4) == 0) {
    puStack_2c = (undefined4 *)0x0;
  }
  else {
    puStack_2c = (undefined4 *)(*(int *)(iVar5 + 8) - *(int *)(iVar5 + 4) >> 2);
  }
  iStack_30 = 0x68820b;
  iStack_8 = iVar5;
  uStack_10 = FUN_006f2650();
  piStack_4 = *(int **)(iVar5 + 8);
  piVar6 = *(int **)(iVar5 + 4);
  if (piVar6 != piStack_4) {
    do {
      puStack_2c = (undefined4 *)0x68822b;
      iVar2 = FUN_005d93e0();
      if (*(int *)(iVar2 + 4) == 0) {
        puStack_2c = (undefined4 *)0x0;
      }
      else {
        puStack_2c = (undefined4 *)(*(int *)(iVar2 + 8) - *(int *)(iVar2 + 4) >> 5);
      }
      iStack_30 = 0x688246;
      uStack_14 = FUN_006f2650();
      iVar7 = *(int *)(iVar2 + 4);
      pcStack_c = *(char **)(iVar2 + 8);
      if ((char *)iVar7 != pcStack_c) {
        do {
          puStack_2c = (undefined4 *)0x2;
          iStack_30 = 0x688267;
          uVar3 = FUN_006dfd20();
          iStack_30 = iVar7;
          uVar4 = FUN_00656cf0();
          FUN_006dfec0(uVar3,0,uVar4);
          uVar4 = FUN_00656bd0(*(undefined1 *)(iVar7 + 0x1c));
          FUN_006dfec0(uVar3,1,uVar4);
          FUN_006f2810(uStack_14,iVar7 - *(int *)(iVar2 + 4) >> 5,uVar3);
          iVar7 = iVar7 + 0x20;
        } while ((char *)iVar7 != pcStack_c);
        iVar5 = iStack_8;
      }
      puStack_2c = (undefined4 *)0x3;
      iStack_30 = 0x6882b8;
      uVar3 = FUN_006dfd20();
      puStack_2c = (undefined4 *)0x6882c4;
      puStack_2c = (undefined4 *)FUN_005c9680();
      iStack_30 = 0x6882ca;
      iStack_30 = FUN_00656cf0();
      FUN_006dfec0(uVar3,0);
      iStack_30 = *piVar6;
      puStack_2c = &uStack_18;
      pcStack_c = (char *)&iStack_30;
      uStack_18 = 0;
      if (iStack_30 != 0) {
        *(int *)(iStack_30 + 4) = *(int *)(iStack_30 + 4) + 1;
      }
      cVar1 = FUN_005d97e0();
      if (cVar1 == '\0') {
        puStack_2c = (undefined4 *)0x688309;
        uStack_18 = FUN_004dc150();
      }
      puStack_2c = (undefined4 *)uStack_18;
      iStack_30 = 0x688317;
      iStack_30 = thunk_FUN_007050a0();
      FUN_006dfec0(uVar3,1);
      FUN_006dfec0(uVar3,2,uStack_14);
      FUN_006f2810(uStack_10,(int)piVar6 - *(int *)(iVar5 + 4) >> 2,uVar3);
      piVar6 = piVar6 + 1;
    } while (piVar6 != piStack_4);
  }
  return uStack_10;
}

