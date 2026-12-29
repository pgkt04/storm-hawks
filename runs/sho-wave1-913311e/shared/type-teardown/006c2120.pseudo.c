
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006c2120(int param_1)

{
  undefined1 auStack_204 [512];
  uint uStack_4;
  
  if (param_1 == 0) {
    param_1 = 0x10;
  }
  uStack_4 = _DAT_00a14188 ^ (uint)auStack_204;
  sprintf(auStack_204,"%s at 0x%08X",*(undefined4 *)(*(int *)(param_1 + 4) + 0xc),param_1);
  FUN_006ecac0(auStack_204);
  FUN_00694b8e();
  return;
}

