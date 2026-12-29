
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_007352b0(int param_1)

{
  int iVar1;
  undefined *puVar2;
  int iVar3;
  undefined *puVar4;
  undefined1 auStack_1f8 [500];
  uint uStack_4;
  
  uStack_4 = _DAT_00a14188 ^ (uint)auStack_1f8;
  iVar3 = -1;
  if (*(int *)(param_1 + 0x38) != 0) {
    iVar3 = *(int *)(param_1 + 0x38);
  }
  puVar2 = &UNK_008c9bec;
  puVar4 = &UNK_008c9bec;
  if (*(int *)(param_1 + 0x30) != 0) {
    iVar1 = *(int *)(*(int *)(param_1 + 0x30) + 4);
    if (iVar1 != 0xa1b450) {
      iVar1 = FUN_006d5670(iVar1,0xa1b450);
      if (iVar1 == 0) goto LAB_0073530a;
    }
    puVar2 = (undefined *)(*(int *)(param_1 + 0x30) + 0x14);
  }
LAB_0073530a:
  if (*(int *)(param_1 + 0x34) != 0) {
    iVar1 = *(int *)(*(int *)(param_1 + 0x34) + 4);
    if (iVar1 != 0xa1b450) {
      iVar1 = FUN_006d5670(iVar1,0xa1b450);
      if (iVar1 == 0) goto LAB_00735333;
    }
    puVar4 = (undefined *)(*(int *)(param_1 + 0x34) + 0x14);
  }
LAB_00735333:
  FUN_00724fe0(auStack_1f8,500,"<code object %.100s at %p, file \"%.300s\", line %d>",puVar4,param_1
               ,puVar2,iVar3);
  FUN_006ecac0(auStack_1f8);
  FUN_00694b8e();
  return;
}

