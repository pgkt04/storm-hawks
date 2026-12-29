
int FUN_006f9850(int param_1,int param_2)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  bool bVar4;
  
  if (*(uint *)(param_1 + 0xc) != *(uint *)(param_2 + 0xc)) {
    return (-(uint)(*(uint *)(param_1 + 0xc) < *(uint *)(param_2 + 0xc)) & 0xfffffffe) + 1;
  }
  if ((*(undefined4 **)(param_1 + 8))[1] == (*(undefined4 **)(param_2 + 8))[1]) {
    return 0;
  }
  pbVar3 = (byte *)**(undefined4 **)(param_2 + 8);
  pbVar2 = (byte *)**(undefined4 **)(param_1 + 8);
  while( true ) {
    bVar1 = *pbVar2;
    bVar4 = bVar1 < *pbVar3;
    if (bVar1 != *pbVar3) break;
    if (bVar1 == 0) {
      return 1;
    }
    bVar1 = pbVar2[1];
    bVar4 = bVar1 < pbVar3[1];
    if (bVar1 != pbVar3[1]) break;
    pbVar2 = pbVar2 + 2;
    pbVar3 = pbVar3 + 2;
    if (bVar1 == 0) {
      return 1;
    }
  }
  return (uint)(-1 < (int)((1 - (uint)bVar4) - (uint)(bVar4 != 0))) * 2 + -1;
}

