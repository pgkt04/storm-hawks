
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006fa240(int param_1)

{
  undefined1 auStack_a4 [160];
  uint uStack_4;
  
  uStack_4 = _DAT_00a14188 ^ (uint)auStack_a4;
  FUN_00724fe0(auStack_a4,0xa0,"<weakproxy at %p to %.100s at %p>",param_1,
               *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + 4) + 0xc),*(int *)(param_1 + 8));
  FUN_006ecac0(auStack_a4);
  FUN_00694b8e();
  return;
}

