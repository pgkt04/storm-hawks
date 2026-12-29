
uint FUN_0065f920(int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  float unaff_ESI;
  float unaff_EDI;
  undefined4 uStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  
  if (param_1 == 0) {
    return 0;
  }
  if ((((*(undefined **)(param_1 + 4) == &DAT_00a13508) ||
       (iVar2 = FUN_006d5670(*(undefined **)(param_1 + 4),&DAT_00a13508), iVar2 != 0)) &&
      (param_2 != 0)) &&
     ((*(undefined **)(param_2 + 4) == &DAT_00a13508 ||
      (iVar2 = FUN_006d5670(*(undefined **)(param_2 + 4),&DAT_00a13508), iVar2 != 0)))) {
    (**(code **)(*(int *)(param_1 + -4) + 4))(&fStack_10);
    (**(code **)(*(int *)(param_2 + -4) + 4))((int)register0x00000010 + -0x24);
    if (fStack_18 < unaff_EDI) {
      return 0xffffffff;
    }
    if (unaff_EDI < fStack_18) {
      return 1;
    }
    if (fStack_14 < unaff_ESI) {
      return 0xffffffff;
    }
    if (fStack_18 <= unaff_EDI) {
      if (fStack_18 < unaff_EDI) {
        return 0;
      }
      if (fStack_14 <= unaff_ESI) {
        return 0;
      }
      return 1;
    }
    return 1;
  }
  if (((*(int *)(param_1 + 4) != 0xa135c8) &&
      (iVar2 = FUN_006d5670(*(int *)(param_1 + 4),0xa135c8), iVar2 == 0)) ||
     ((param_2 == 0 ||
      ((*(int *)(param_2 + 4) != 0xa135c8 &&
       (iVar2 = FUN_006d5670(*(int *)(param_2 + 4),0xa135c8), iVar2 == 0)))))) {
    if ((*(int *)(param_1 + 4) != 0xa13688) &&
       (iVar2 = FUN_006d5670(*(int *)(param_1 + 4),0xa13688), iVar2 == 0)) {
      return 0;
    }
    if (param_2 == 0) {
      return 0;
    }
    if ((*(int *)(param_2 + 4) != 0xa13688) &&
       (iVar2 = FUN_006d5670(*(int *)(param_2 + 4),0xa13688), iVar2 == 0)) {
      return 0;
    }
    (**(code **)(*(int *)(param_1 + -4) + 4))(&fStack_10);
    (**(code **)(*(int *)(param_2 + -4) + 4))((int)register0x00000010 + -0x24);
    if (fStack_18 < unaff_EDI) {
      return 0xffffffff;
    }
    if (fStack_18 <= unaff_EDI) {
      if (fStack_14 < unaff_ESI) {
        return 0xffffffff;
      }
      if (fStack_14 <= unaff_ESI) {
        if (fStack_10 < uStack_20) {
          return 0xffffffff;
        }
        if ((fStack_10 <= uStack_20) && (fStack_c < fStack_1c)) {
          return 0xffffffff;
        }
      }
    }
    cVar1 = FUN_00634c30((int)register0x00000010 + -0x28,&fStack_18);
    return (uint)(cVar1 != '\0');
  }
  (**(code **)(*(int *)(param_1 + -4) + 4))(&fStack_10);
  (**(code **)(*(int *)(param_2 + -4) + 4))((int)register0x00000010 + -0x24);
  if (fStack_18 < unaff_EDI) {
    return 0xffffffff;
  }
  if (unaff_EDI < fStack_18) {
    return 1;
  }
  if (fStack_14 < unaff_ESI) {
    return 0xffffffff;
  }
  if ((fStack_14 <= unaff_ESI) && (fStack_10 < uStack_20)) {
    return 0xffffffff;
  }
  if (unaff_EDI < fStack_18) {
    return 1;
  }
  if (unaff_EDI <= fStack_18) {
    if (unaff_ESI < fStack_14) {
      return 1;
    }
    if ((unaff_ESI <= fStack_14) && (uStack_20 < fStack_10)) {
      return 1;
    }
  }
  return 0;
}

