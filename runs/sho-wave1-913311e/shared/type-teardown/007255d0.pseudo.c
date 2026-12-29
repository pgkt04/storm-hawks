
int FUN_007255d0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  int *piStack_14;
  int *piStack_10;
  int *piStack_c;
  int iStack_8;
  undefined4 uStack_4;
  
  piStack_10 = (int *)&DAT_00a163b8;
  piStack_c = (int *)&DAT_00a163b8;
  piStack_14 = (int *)&DAT_00a163b8;
  iVar1 = FUN_006e7b00(param_2,param_3,"O!O!|OOO:function",0xa249a0,0xa27458,&iStack_8,0xa1d1b8,
                       &uStack_4,&piStack_10,&piStack_c,&piStack_14);
  if (iVar1 == 0) {
    return 0;
  }
  if (((piStack_10 != (int *)&DAT_00a163b8) && (piStack_10[1] != 0xa1b450)) &&
     (iVar1 = FUN_006d5670(piStack_10[1],0xa1b450), iVar1 == 0)) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"arg 3 (name) must be None or string");
    return 0;
  }
  if (((piStack_c != (int *)&DAT_00a163b8) && (piStack_c[1] != 0xa16588)) &&
     (iVar1 = FUN_006d5670(piStack_c[1],0xa16588), iVar1 == 0)) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"arg 4 (defaults) must be None or tuple");
    return 0;
  }
  iVar1 = *(int *)(*(int *)(iStack_8 + 0x28) + 8);
  if ((piStack_14[1] == 0xa16588) || (iVar2 = FUN_006d5670(piStack_14[1],0xa16588), iVar2 != 0)) {
    if (piStack_14 == (int *)&DAT_00a163b8) {
LAB_00725728:
      iVar2 = 0;
    }
    else {
      iVar2 = piStack_14[2];
    }
    if (iVar1 != iVar2) {
      iVar1 = FUN_006e15d0(PTR_DAT_00a17e2c,"%s requires closure of length %zd, not %zd",
                           *(int *)(iStack_8 + 0x34) + 0x14,iVar1,iVar2);
      return iVar1;
    }
    if ((iVar2 != 0) && (iVar1 = 0, 0 < iVar2)) {
      piVar3 = piStack_14 + 3;
      do {
        if (*(int *)(*piVar3 + 4) != 0xa2f030) {
          iVar1 = FUN_006e15d0(PTR_DAT_00a16b7c,"arg 5 (closure) expected cell, found %s",
                               *(undefined4 *)(*(int *)(*piVar3 + 4) + 0xc));
          return iVar1;
        }
        iVar1 = iVar1 + 1;
        piVar3 = piVar3 + 1;
      } while (iVar1 < iVar2);
    }
    iVar1 = FUN_00725010(iStack_8,uStack_4);
    if (iVar1 != 0) {
      if (piStack_10 != (int *)&DAT_00a163b8) {
        *piStack_10 = *piStack_10 + 1;
        **(int **)(iVar1 + 0x1c) = **(int **)(iVar1 + 0x1c) + -1;
        piVar3 = *(int **)(iVar1 + 0x1c);
        if (*piVar3 == 0) {
          (**(code **)(piVar3[1] + 0x18))(piVar3);
        }
        *(int **)(iVar1 + 0x1c) = piStack_10;
      }
      if (piStack_c != (int *)&DAT_00a163b8) {
        *piStack_c = *piStack_c + 1;
        *(int **)(iVar1 + 0x10) = piStack_c;
      }
      if (piStack_14 != (int *)&DAT_00a163b8) {
        *piStack_14 = *piStack_14 + 1;
        *(int **)(iVar1 + 0x14) = piStack_14;
      }
      return iVar1;
    }
  }
  else {
    if (iVar1 == 0) {
      if (piStack_14 == (int *)&DAT_00a163b8) goto LAB_00725728;
    }
    else if (piStack_14 == (int *)&DAT_00a163b8) {
      FUN_006e0f80(PTR_DAT_00a16b7c,"arg 5 (closure) must be tuple");
      return 0;
    }
    FUN_006e0f80(PTR_DAT_00a16b7c,"arg 5 (closure) must be None or tuple");
  }
  return 0;
}

