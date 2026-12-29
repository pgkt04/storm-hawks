
uint FUN_00735460(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  uVar1 = FUN_006de2e0(*(undefined4 *)(param_1 + 0x34));
  if (uVar1 != 0xffffffff) {
    uVar2 = FUN_006de2e0(*(undefined4 *)(param_1 + 0x18));
    if (uVar2 != 0xffffffff) {
      uVar3 = FUN_006de2e0(*(undefined4 *)(param_1 + 0x1c));
      if (uVar3 != 0xffffffff) {
        uVar4 = FUN_006de2e0(*(undefined4 *)(param_1 + 0x20));
        if (uVar4 == 0xffffffff) {
          return 0xffffffff;
        }
        uVar5 = FUN_006de2e0(*(undefined4 *)(param_1 + 0x24));
        if (uVar5 == 0xffffffff) {
          return 0xffffffff;
        }
        uVar6 = FUN_006de2e0(*(undefined4 *)(param_1 + 0x28));
        if (uVar6 != 0xffffffff) {
          uVar7 = FUN_006de2e0(*(undefined4 *)(param_1 + 0x2c));
          if (uVar7 != 0xffffffff) {
            uVar1 = *(uint *)(param_1 + 0x14) ^ *(uint *)(param_1 + 0xc) ^ *(uint *)(param_1 + 8) ^
                    uVar7 ^ uVar6 ^ uVar5 ^ uVar4 ^ uVar3 ^ uVar2 ^ uVar1;
            if (uVar1 == 0xffffffff) {
              uVar1 = 0xfffffffe;
            }
            return uVar1;
          }
        }
        return 0xffffffff;
      }
    }
  }
  return 0xffffffff;
}

