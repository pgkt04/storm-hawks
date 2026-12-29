
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * FUN_006d5160(int *param_1,int param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  uint uVar5;
  
  uVar5 = (param_2 + 1) * param_1[5] + 3 + param_1[4] & 0xfffffffc;
  if ((param_1[0x15] & 0x4000U) == 0) {
    puVar3 = (undefined4 *)FUN_00723860(uVar5);
  }
  else {
    puVar3 = (undefined4 *)FUN_006feeb0();
  }
  if (puVar3 == (undefined4 *)0x0) {
    iVar4 = FUN_006e0fd0(*(undefined4 *)(_DAT_00a6d67c + 0x28),PTR_DAT_00a188a8);
    if (iVar4 == 0) {
      if (_DAT_00a6c578 != 0) {
        FUN_006e0e90(PTR_DAT_00a188a8,_DAT_00a6c578);
        return (undefined4 *)0x0;
      }
      FUN_006e0f10(PTR_DAT_00a188a8);
    }
    return (undefined4 *)0x0;
  }
  memset(puVar3,0,uVar5);
  if ((param_1[0x15] & 0x200U) != 0) {
    *param_1 = *param_1 + 1;
  }
  iVar4 = param_1[5];
  puVar3[1] = param_1;
  *puVar3 = 1;
  if (iVar4 != 0) {
    puVar3[2] = param_2;
  }
  if ((param_1[0x15] & 0x4000U) != 0) {
    puVar1 = puVar3 + -4;
    if (puVar3[-2] != -2) {
      FUN_006e86f0("GC object already tracked");
    }
    puVar3[-2] = 0xfffffffd;
    *puVar1 = PTR_LOOP_00a1d558;
    puVar2 = *(undefined4 **)(PTR_LOOP_00a1d558 + 4);
    puVar3[-3] = puVar2;
    *puVar2 = puVar1;
    *(undefined4 **)(PTR_LOOP_00a1d558 + 4) = puVar1;
  }
  return puVar3;
}

