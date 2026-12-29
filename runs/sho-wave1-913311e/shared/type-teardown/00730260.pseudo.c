
undefined4 FUN_00730260(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  undefined *puVar4;
  char *pcVar5;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0xc) + 4);
  if (iVar1 != 0xa23b20) {
    iVar1 = FUN_006d5670(iVar1,0xa23b20);
    if (iVar1 == 0) {
      pcVar5 = "closed";
      if (*(int *)(param_1 + 8) != 0) {
        pcVar5 = "open";
      }
      uVar2 = FUN_006ecc50(*(undefined4 *)(param_1 + 0x10),param_1);
      uVar2 = FUN_006ecc50(*(undefined4 *)(param_1 + 0xc),uVar2);
      uVar2 = FUN_006f2070("<%s file \'%s\', mode \'%s\' at %p>",pcVar5,uVar2);
      return uVar2;
    }
  }
  piVar3 = (int *)func_0x00719830(*(undefined4 *)(param_1 + 0xc));
  if (piVar3 == (int *)0x0) {
    puVar4 = &UNK_008d0e38;
  }
  else {
    puVar4 = (undefined *)FUN_006ecc50(piVar3);
  }
  pcVar5 = "closed";
  if (*(int *)(param_1 + 8) != 0) {
    pcVar5 = "open";
  }
  uVar2 = FUN_006ecc50(*(undefined4 *)(param_1 + 0x10),param_1);
  uVar2 = FUN_006f2070("<%s file u\'%s\', mode \'%s\' at %p>",pcVar5,puVar4,uVar2);
  if ((piVar3 != (int *)0x0) && (*piVar3 = *piVar3 + -1, *piVar3 == 0)) {
    (**(code **)(piVar3[1] + 0x18))(piVar3);
  }
  return uVar2;
}

