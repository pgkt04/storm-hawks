
void FUN_0071e790(int param_1)

{
  uint uVar1;
  uint uVar2;
  ushort *puVar3;
  
  if (*(int *)(param_1 + 0x10) == -1) {
    puVar3 = *(ushort **)(param_1 + 0xc);
    uVar2 = (uint)*puVar3 << 7;
    uVar1 = *(uint *)(param_1 + 8);
    while (uVar1 = uVar1 - 1, -1 < (int)uVar1) {
      uVar2 = uVar2 * 0xf4243 ^ (uint)*puVar3;
      puVar3 = puVar3 + 1;
    }
    uVar2 = uVar2 ^ *(uint *)(param_1 + 8);
    if (uVar2 == 0xffffffff) {
      uVar2 = 0xfffffffe;
    }
    *(uint *)(param_1 + 0x10) = uVar2;
  }
  return;
}

