
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_007103c0(undefined4 param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  if (((_DAT_00a6d3f8 == 0) && (_DAT_00a6d3f8 = FUN_006f1a70("__iter__"), _DAT_00a6d3f8 == 0)) ||
     ((_DAT_00a6d3a0 == 0 && (_DAT_00a6d3a0 = FUN_006f1a70("__getitem__"), _DAT_00a6d3a0 == 0)))) {
    return (int *)0x0;
  }
  piVar1 = (int *)FUN_0070f250(param_1,_DAT_00a6d3f8);
  if (piVar1 != (int *)0x0) {
    piVar2 = (int *)FUN_00707680(piVar1,0,0);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    if ((piVar2 != (int *)0x0) &&
       ((iVar3 = piVar2[1], (*(byte *)(iVar3 + 0x54) & 0x80) == 0 || (*(int *)(iVar3 + 0x70) == 0)))
       ) {
      FUN_006e15d0(PTR_DAT_00a16b7c,"__iter__ returned non-iterator of type \'%.100s\'",
                   *(undefined4 *)(iVar3 + 0xc));
      *piVar2 = *piVar2 + -1;
      if (*piVar2 == 0) {
        (**(code **)(piVar2[1] + 0x18))(piVar2);
      }
      piVar2 = (int *)0x0;
    }
    return piVar2;
  }
  iVar3 = FUN_006e1110(PTR_DAT_00a178f0);
  if (iVar3 != 0) {
    FUN_006e1160();
    piVar1 = (int *)FUN_0070f250(param_1,_DAT_00a6d3a0);
    if (piVar1 != (int *)0x0) {
      *piVar1 = *piVar1 + -1;
      if (*piVar1 == 0) {
        (**(code **)(piVar1[1] + 0x18))(piVar1);
      }
      piVar1 = (int *)FUN_00725da0(param_1);
      return piVar1;
    }
    FUN_006e0f80(PTR_DAT_00a16b7c,"iteration over non-sequence");
  }
  return (int *)0x0;
}

