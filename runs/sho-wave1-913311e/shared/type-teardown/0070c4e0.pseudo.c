
void FUN_0070c4e0(int param_1)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined4 uVar4;
  
  iVar1 = FUN_006fd8b0(*(undefined4 *)(param_1 + 0xc),"__module__");
  if (*(int *)(param_1 + 0x10) == 0) {
LAB_0070c52d:
    puVar3 = &UNK_008d0e38;
  }
  else {
    iVar2 = *(int *)(*(int *)(param_1 + 0x10) + 4);
    if (iVar2 != 0xa1b450) {
      iVar2 = FUN_006d5670(iVar2,0xa1b450);
      if (iVar2 == 0) goto LAB_0070c52d;
    }
    puVar3 = (undefined *)FUN_006ecc50(*(undefined4 *)(param_1 + 0x10));
  }
  if (iVar1 == 0) {
LAB_0070c56f:
    FUN_006f2070("<class ?.%s at %p>",puVar3,param_1);
    return;
  }
  if (*(int *)(iVar1 + 4) != 0xa1b450) {
    iVar2 = FUN_006d5670(*(int *)(iVar1 + 4),0xa1b450);
    if (iVar2 == 0) goto LAB_0070c56f;
  }
  uVar4 = FUN_006ecc50(iVar1,puVar3,param_1);
  FUN_006f2070("<class %s.%s at %p>",uVar4);
  return;
}

