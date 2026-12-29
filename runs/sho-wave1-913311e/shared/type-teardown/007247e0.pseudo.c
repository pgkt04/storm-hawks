
int * FUN_007247e0(int param_1)

{
  code *pcVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  iVar2 = *(int *)(param_1 + 8);
  if (((*(byte *)(*(int *)(iVar2 + 4) + 0x54) & 0x80) == 0) ||
     (pcVar1 = *(code **)(*(int *)(iVar2 + 4) + 0x6c), pcVar1 == (code *)0x0)) {
    iVar3 = FUN_00704700(iVar2);
    if (iVar3 == 0) {
      FUN_006e15d0(PTR_DAT_00a16b7c,"\'%.200s\' object is not iterable",
                   *(undefined4 *)(*(int *)(iVar2 + 4) + 0xc));
      return (int *)0x0;
    }
    piVar4 = (int *)FUN_00725da0(iVar2);
    return piVar4;
  }
  piVar4 = (int *)(*pcVar1)(iVar2);
  if ((piVar4 != (int *)0x0) &&
     ((iVar2 = piVar4[1], (*(byte *)(iVar2 + 0x54) & 0x80) == 0 || (*(int *)(iVar2 + 0x70) == 0))))
  {
    FUN_006e15d0(PTR_DAT_00a16b7c,"iter() returned non-iterator of type \'%.100s\'",
                 *(undefined4 *)(iVar2 + 0xc));
    *piVar4 = *piVar4 + -1;
    if (*piVar4 == 0) {
      (**(code **)(piVar4[1] + 0x18))(piVar4);
    }
    piVar4 = (int *)0x0;
  }
  return piVar4;
}

