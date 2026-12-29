
undefined4 FUN_00738230(undefined4 *param_1)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined4 *puVar7;
  int *piVar8;
  bool bVar9;
  undefined4 auStack_40 [16];
  
  iVar3 = (int)param_1;
  iVar6 = *(int *)((int)param_1 + 8);
  puVar5 = *(undefined4 **)((int)param_1 + 0x14);
  puVar1 = (undefined4 *)((int)param_1 + 0x1c);
  bVar9 = puVar5 != puVar1;
  if (bVar9) {
    memset(puVar1,0,0x40);
    *(undefined4 *)((int)param_1 + 8) = 0;
    *(undefined4 *)((int)param_1 + 0xc) = 0;
    param_1 = puVar5;
  }
  else {
    if (iVar6 < 1) goto LAB_007382ea;
    puVar7 = auStack_40;
    for (iVar4 = 0x10; iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar7 = *puVar5;
      puVar5 = puVar5 + 1;
      puVar7 = puVar7 + 1;
    }
    memset(puVar1,0,0x40);
    *(undefined4 *)((int)param_1 + 8) = 0;
    *(undefined4 *)((int)param_1 + 0xc) = 0;
    param_1 = auStack_40;
  }
  *(undefined4 *)(iVar3 + 0x5c) = 0xffffffff;
  *(undefined4 *)(iVar3 + 0x10) = 7;
  *(undefined4 **)(iVar3 + 0x14) = puVar1;
  puVar5 = param_1;
  if (0 < iVar6) {
    piVar8 = param_1 + 1;
    do {
      piVar2 = (int *)*piVar8;
      if (piVar2 != (int *)0x0) {
        *piVar2 = *piVar2 + -1;
        piVar2 = (int *)*piVar8;
        iVar6 = iVar6 + -1;
        if (*piVar2 == 0) {
          (**(code **)(piVar2[1] + 0x18))(piVar2);
        }
      }
      piVar8 = piVar8 + 2;
    } while (0 < iVar6);
  }
LAB_007382ea:
  if (bVar9) {
    free(puVar5);
  }
  return 0;
}

