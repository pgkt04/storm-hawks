
uint FUN_006f98d0(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  if (*(int *)(param_1 + 0xc) == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = FUN_006de2e0(*(int *)(param_1 + 0xc));
    if (uVar2 == 0xffffffff) {
      return 0xffffffff;
    }
  }
  uVar1 = FUN_006de2d0(*(undefined4 *)(*(int *)(param_1 + 8) + 4));
  if (uVar1 == 0xffffffff) {
    return 0xffffffff;
  }
  uVar2 = uVar2 ^ uVar1;
  if (uVar2 == 0xffffffff) {
    uVar2 = 0xfffffffe;
  }
  return uVar2;
}

