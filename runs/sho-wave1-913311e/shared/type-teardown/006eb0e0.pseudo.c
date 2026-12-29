
void FUN_006eb0e0(int param_1)

{
  uint uVar1;
  uint uVar2;
  byte *pbVar3;
  
  if (*(int *)(param_1 + 0xc) == -1) {
    pbVar3 = (byte *)(param_1 + 0x14);
    uVar2 = (uint)*(byte *)(param_1 + 0x14) << 7;
    uVar1 = *(uint *)(param_1 + 8);
    while (uVar1 = uVar1 - 1, -1 < (int)uVar1) {
      uVar2 = uVar2 * 0xf4243 ^ (uint)*pbVar3;
      pbVar3 = pbVar3 + 1;
    }
    uVar2 = uVar2 ^ *(uint *)(param_1 + 8);
    if (uVar2 == 0xffffffff) {
      uVar2 = 0xfffffffe;
    }
    *(uint *)(param_1 + 0xc) = uVar2;
  }
  return;
}

