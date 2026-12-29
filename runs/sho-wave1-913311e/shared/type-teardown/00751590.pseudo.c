
uint FUN_00751590(byte *param_1,int param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  code *pcVar8;
  byte *pbStack_4;
  
  iVar7 = (int)param_1;
  if (*(int *)((int)param_1 + 8) == 0) {
    pbStack_4 = *(byte **)((int)param_1 + 0xc);
    uVar2 = *(uint *)((int)param_1 + 0x10);
  }
  else {
    puVar1 = *(undefined4 **)(*(int *)(*(int *)((int)param_1 + 8) + 4) + 0x50);
    iVar5 = (*(code *)puVar1[2])(*(int *)((int)param_1 + 8),0);
    if (iVar5 != 1) goto LAB_007515de;
    if (*(int *)(iVar7 + 0x18) == 0) {
      pcVar8 = (code *)puVar1[1];
    }
    else {
      pcVar8 = (code *)*puVar1;
    }
    if (pcVar8 == (code *)0x0) goto LAB_0075160a;
    uVar4 = (*pcVar8)(*(undefined4 *)(iVar7 + 8),0,&pbStack_4);
    if ((int)uVar4 < 0) {
      return 0xffffffff;
    }
    uVar6 = *(uint *)(iVar7 + 0x14);
    if ((int)uVar4 < (int)*(uint *)(iVar7 + 0x14)) {
      uVar6 = uVar4;
    }
    pbStack_4 = pbStack_4 + uVar6;
    uVar2 = uVar4;
    if (*(uint *)(iVar7 + 0x10) != 0xffffffff) {
      uVar2 = *(uint *)(iVar7 + 0x10);
    }
    if ((int)uVar4 < (int)(uVar6 + uVar2)) {
      uVar2 = uVar4 - uVar6;
    }
  }
  iVar7 = param_2;
  if (*(int *)(param_2 + 8) == 0) {
    param_1 = *(byte **)(param_2 + 0xc);
    uVar3 = *(uint *)(param_2 + 0x10);
  }
  else {
    puVar1 = *(undefined4 **)(*(int *)(*(int *)(param_2 + 8) + 4) + 0x50);
    iVar5 = (*(code *)puVar1[2])(*(int *)(param_2 + 8),0);
    if (iVar5 != 1) {
LAB_007515de:
      FUN_006e0f80(PTR_DAT_00a16b7c,"single-segment buffer object expected");
      return 0xffffffff;
    }
    if (*(int *)(iVar7 + 0x18) == 0) {
      pcVar8 = (code *)puVar1[1];
    }
    else {
      pcVar8 = (code *)*puVar1;
    }
    if (pcVar8 == (code *)0x0) {
LAB_0075160a:
      FUN_006e15d0(PTR_DAT_00a16b7c,"%s buffer type not available",&UNK_008df610);
      return 0xffffffff;
    }
    uVar4 = (*pcVar8)(*(undefined4 *)(iVar7 + 8),0,&param_1);
    if ((int)uVar4 < 0) {
      return 0xffffffff;
    }
    uVar6 = *(uint *)(iVar7 + 0x14);
    if ((int)uVar4 < (int)*(uint *)(iVar7 + 0x14)) {
      uVar6 = uVar4;
    }
    param_1 = (byte *)((int)param_1 + uVar6);
    uVar3 = uVar4;
    if (*(uint *)(iVar7 + 0x10) != 0xffffffff) {
      uVar3 = *(uint *)(iVar7 + 0x10);
    }
    if ((int)uVar4 < (int)(uVar6 + uVar3)) {
      uVar3 = uVar4 - uVar6;
    }
  }
  uVar4 = uVar2;
  if ((int)uVar3 <= (int)uVar2) {
    uVar4 = uVar3;
  }
  if ((int)uVar4 < 1) goto LAB_00751786;
  for (; 3 < uVar4; uVar4 = uVar4 - 4) {
    if (*(int *)pbStack_4 != *(int *)param_1) goto LAB_00751710;
    param_1 = param_1 + 4;
    pbStack_4 = pbStack_4 + 4;
  }
  if (uVar4 == 0) {
LAB_0075176d:
    iVar5 = 0;
  }
  else {
LAB_00751710:
    iVar7 = (uint)*pbStack_4 - (uint)*param_1;
    if (iVar7 == 0) {
      if (uVar4 == 1) goto LAB_0075176d;
      iVar7 = (uint)pbStack_4[1] - (uint)param_1[1];
      if (iVar7 == 0) {
        if (uVar4 == 2) goto LAB_0075176d;
        iVar7 = (uint)pbStack_4[2] - (uint)param_1[2];
        if (iVar7 == 0) {
          if ((uVar4 == 3) || (iVar7 = (uint)pbStack_4[3] - (uint)param_1[3], iVar7 == 0))
          goto LAB_0075176d;
        }
      }
    }
    iVar5 = 1;
    if (iVar7 < 1) {
      iVar5 = -1;
    }
  }
  if (iVar5 != 0) {
    return (uint)(-1 < iVar5) * 2 - 1;
  }
LAB_00751786:
  if ((int)uVar2 < (int)uVar3) {
    return 0xffffffff;
  }
  return (uint)((int)uVar3 < (int)uVar2);
}

