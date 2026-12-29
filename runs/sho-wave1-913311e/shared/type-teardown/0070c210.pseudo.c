
int * FUN_0070c210(int param_1,undefined4 param_2)

{
  code *pcVar1;
  char *pcVar2;
  int *piVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  bool bVar7;
  undefined4 uStack_4;
  
  pcVar2 = (char *)FUN_006ecc50(param_2);
  if ((*pcVar2 == '_') && (pcVar2[1] == '_')) {
    iVar4 = 9;
    bVar7 = true;
    pcVar5 = pcVar2;
    pcVar6 = "__dict__";
    do {
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      bVar7 = *pcVar5 == *pcVar6;
      pcVar5 = pcVar5 + 1;
      pcVar6 = pcVar6 + 1;
    } while (bVar7);
    if (bVar7) {
      iVar4 = FUN_007075d0();
      if (iVar4 == 0) {
        **(int **)(param_1 + 0xc) = **(int **)(param_1 + 0xc) + 1;
        return *(int **)(param_1 + 0xc);
      }
      FUN_006e0f80(PTR_DAT_00a175e0,"class.__dict__ not accessible in restricted mode");
      return (int *)0x0;
    }
    iVar4 = 10;
    bVar7 = true;
    pcVar5 = pcVar2;
    pcVar6 = "__bases__";
    do {
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      bVar7 = *pcVar5 == *pcVar6;
      pcVar5 = pcVar5 + 1;
      pcVar6 = pcVar6 + 1;
    } while (bVar7);
    if (bVar7) {
      **(int **)(param_1 + 8) = **(int **)(param_1 + 8) + 1;
      return *(int **)(param_1 + 8);
    }
    iVar4 = 9;
    bVar7 = true;
    pcVar5 = pcVar2;
    pcVar6 = "__name__";
    do {
      if (iVar4 == 0) break;
      iVar4 = iVar4 + -1;
      bVar7 = *pcVar5 == *pcVar6;
      pcVar5 = pcVar5 + 1;
      pcVar6 = pcVar6 + 1;
    } while (bVar7);
    if (bVar7) {
      piVar3 = *(int **)(param_1 + 0x10);
      if (piVar3 == (int *)0x0) {
        piVar3 = (int *)&DAT_00a163b8;
      }
      goto LAB_0070c2c8;
    }
  }
  piVar3 = (int *)FUN_0070c1a0(param_1,param_2,&uStack_4);
  if (piVar3 == (int *)0x0) {
    FUN_006e15d0(PTR_DAT_00a178f0,"class %.50s has no attribute \'%.400s\'",
                 *(int *)(param_1 + 0x10) + 0x14,pcVar2);
    return (int *)0x0;
  }
  if (((*(uint *)(piVar3[1] + 0x54) & 0x100) != 0) &&
     (pcVar1 = *(code **)(piVar3[1] + 0x88), pcVar1 != (code *)0x0)) {
    piVar3 = (int *)(*pcVar1)(piVar3,0,param_1);
    return piVar3;
  }
LAB_0070c2c8:
  *piVar3 = *piVar3 + 1;
  return piVar3;
}

