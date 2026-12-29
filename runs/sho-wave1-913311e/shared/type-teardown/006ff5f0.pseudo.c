
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006ff5f0(undefined4 param_1,undefined4 param_2,uint param_3)

{
  undefined1 auStack_68 [100];
  uint uStack_4;
  
  uStack_4 = _DAT_00a14188 ^ (uint)auStack_68;
  FUN_006ff4a0(100,(-(uint)((param_3 & 1) != 0) & 0xfffffffb) + 0x11);
  fputs(auStack_68,param_2);
  FUN_00694b8e();
  return;
}

