
uint FUN_007517f0(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  byte *pbVar6;
  uint uVar7;
  code *pcVar8;
  
  iVar2 = param_1;
  uVar3 = *(uint *)(param_1 + 0x1c);
  if (uVar3 == 0xffffffff) {
    if (*(int *)(param_1 + 0x18) == 0) {
      FUN_006e0f80(PTR_DAT_00a16b7c,"writable buffers are not hashable");
      return 0xffffffff;
    }
    iVar4 = *(int *)(param_1 + 8);
    if (iVar4 == 0) {
      pbVar6 = *(byte **)(param_1 + 0xc);
      uVar5 = *(uint *)(param_1 + 0x10);
    }
    else {
      puVar1 = *(undefined4 **)(*(int *)(iVar4 + 4) + 0x50);
      iVar4 = (*(code *)puVar1[2])(iVar4,0);
      if (iVar4 != 1) {
        FUN_006e0f80(PTR_DAT_00a16b7c,"single-segment buffer object expected");
        return 0xffffffff;
      }
      if (*(int *)(iVar2 + 0x18) == 0) {
        pcVar8 = (code *)puVar1[1];
      }
      else {
        pcVar8 = (code *)*puVar1;
      }
      if (pcVar8 == (code *)0x0) {
        FUN_006e15d0(PTR_DAT_00a16b7c,"%s buffer type not available",&UNK_008df610);
        return 0xffffffff;
      }
      uVar3 = (*pcVar8)(*(undefined4 *)(iVar2 + 8),0,&param_1);
      if ((int)uVar3 < 0) {
        return 0xffffffff;
      }
      uVar7 = *(uint *)(iVar2 + 0x14);
      if ((int)uVar3 < (int)*(uint *)(iVar2 + 0x14)) {
        uVar7 = uVar3;
      }
      pbVar6 = (byte *)(param_1 + uVar7);
      uVar5 = *(uint *)(iVar2 + 0x10);
      if (*(uint *)(iVar2 + 0x10) == 0xffffffff) {
        uVar5 = uVar3;
      }
      if ((int)uVar3 < (int)(uVar7 + uVar5)) {
        uVar5 = uVar3 - uVar7;
      }
    }
    uVar3 = (uint)*pbVar6 << 7;
    uVar7 = uVar5;
    while (uVar7 = uVar7 - 1, -1 < (int)uVar7) {
      uVar3 = uVar3 * 0xf4243 ^ (uint)*pbVar6;
      pbVar6 = pbVar6 + 1;
    }
    uVar3 = uVar3 ^ uVar5;
    if (uVar3 == 0xffffffff) {
      uVar3 = 0xfffffffe;
    }
    *(uint *)(iVar2 + 0x1c) = uVar3;
  }
  return uVar3;
}

