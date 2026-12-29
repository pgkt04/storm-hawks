
uint FUN_00724960(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = FUN_006de2d0(*(undefined4 *)(param_1 + 8));
  if (uVar1 != 0xffffffff) {
    uVar2 = FUN_006de2e0(*(undefined4 *)(param_1 + 0xc));
    if (uVar2 != 0xffffffff) {
      uVar1 = uVar1 ^ uVar2;
      if (uVar1 == 0xffffffff) {
        uVar1 = 0xfffffffe;
      }
      return uVar1;
    }
  }
  return 0xffffffff;
}

