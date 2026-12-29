
int * FUN_0070c590(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int *piVar5;
  undefined1 *puVar6;
  
  iVar2 = FUN_006fd8b0(*(undefined4 *)(param_1 + 0xc),"__module__");
  piVar5 = *(int **)(param_1 + 0x10);
  if (piVar5 == (int *)0x0) {
LAB_0070c654:
    piVar5 = (int *)FUN_0070c4e0(param_1);
    return piVar5;
  }
  if (piVar5[1] != 0xa1b450) {
    iVar3 = FUN_006d5670(piVar5[1],0xa1b450);
    if (iVar3 == 0) goto LAB_0070c654;
  }
  if (iVar2 == 0) {
LAB_0070c64a:
    *piVar5 = *piVar5 + 1;
    return piVar5;
  }
  if (*(int *)(iVar2 + 4) != 0xa1b450) {
    iVar3 = FUN_006d5670(*(int *)(iVar2 + 4),0xa1b450);
    if (iVar3 == 0) goto LAB_0070c64a;
  }
  iVar3 = piVar5[2];
  iVar1 = *(int *)(iVar2 + 8);
  piVar4 = (int *)FUN_006ec9b0(0,iVar3 + 1 + iVar1);
  if (piVar4 != (int *)0x0) {
    memcpy(piVar4 + 5,iVar2 + 0x14,iVar1);
    puVar6 = (undefined1 *)((int)(piVar4 + 5) + iVar1);
    *puVar6 = 0x2e;
    memcpy(puVar6 + 1,piVar5 + 5,iVar3);
  }
  return piVar4;
}

