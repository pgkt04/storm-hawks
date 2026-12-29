
int * FUN_006fb300(int param_1)

{
  undefined *puVar1;
  code *pcVar2;
  int iVar3;
  int *piVar4;
  
  puVar1 = *(undefined **)(param_1 + 8);
  if (puVar1 == &DAT_00a163b8) {
    FUN_006e0f80(PTR_DAT_00a18724,"weakly-referenced object no longer exists");
    return (int *)0x0;
  }
  if (((*(byte *)(*(int *)(puVar1 + 4) + 0x54) & 0x80) == 0) ||
     (pcVar2 = *(code **)(*(int *)(puVar1 + 4) + 0x6c), pcVar2 == (code *)0x0)) {
    iVar3 = FUN_00704700(puVar1);
    if (iVar3 == 0) {
      FUN_006e15d0(PTR_DAT_00a16b7c,"\'%.200s\' object is not iterable",
                   *(undefined4 *)(*(int *)(puVar1 + 4) + 0xc));
      return (int *)0x0;
    }
    piVar4 = (int *)FUN_00725da0(puVar1);
    return piVar4;
  }
  piVar4 = (int *)(*pcVar2)(puVar1);
  if ((piVar4 != (int *)0x0) &&
     ((iVar3 = piVar4[1], (*(byte *)(iVar3 + 0x54) & 0x80) == 0 || (*(int *)(iVar3 + 0x70) == 0))))
  {
    FUN_006e15d0(PTR_DAT_00a16b7c,"iter() returned non-iterator of type \'%.100s\'",
                 *(undefined4 *)(iVar3 + 0xc));
    *piVar4 = *piVar4 + -1;
    if (*piVar4 == 0) {
      (**(code **)(piVar4[1] + 0x18))(piVar4);
    }
    piVar4 = (int *)0x0;
  }
  return piVar4;
}

