
void FUN_007387f0(uint *param_1)

{
  uint *puVar1;
  int iVar2;
  uint uVar3;
  
  puVar1 = param_1;
  if (param_1[0x17] == 0xffffffff) {
    uVar3 = (param_1[3] + 1) * 0x72e8ef4d;
    iVar2 = FUN_00738310(&param_1);
    while (iVar2 != 0) {
      uVar3 = uVar3 ^ (*param_1 << 0x10 ^ *param_1 ^ 0x55b4db3) * -0x26c0cb29;
      iVar2 = FUN_00738310(&param_1);
    }
    uVar3 = uVar3 * 0x10dcd + 0x3611c3e3;
    if (uVar3 == 0xffffffff) {
      uVar3 = 0x2338c7c1;
    }
    puVar1[0x17] = uVar3;
  }
  return;
}

