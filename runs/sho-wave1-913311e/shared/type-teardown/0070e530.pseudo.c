
uint FUN_0070e530(int param_1)

{
  uint uVar1;
  uint uVar2;
  undefined *puVar3;
  
  puVar3 = *(undefined **)(param_1 + 0xc);
  if (puVar3 == (undefined *)0x0) {
    puVar3 = &DAT_00a163b8;
  }
  uVar1 = FUN_006de2e0(puVar3);
  if ((uVar1 == 0xffffffff) ||
     (uVar2 = FUN_006de2e0(*(undefined4 *)(param_1 + 8)), uVar2 == 0xffffffff)) {
    return 0xffffffff;
  }
  uVar1 = uVar1 ^ uVar2;
  if (uVar1 == 0xffffffff) {
    uVar1 = 0xfffffffe;
  }
  return uVar1;
}

