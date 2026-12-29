
uint FUN_0070d9a0(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  iVar1 = FUN_006deb20(&param_1,&param_2);
  if (iVar1 < 0) {
    return 0xfffffffe;
  }
  if (iVar1 == 0) {
    if (param_1[1] != 0xa1eb98) {
      if (param_2[1] != 0xa1eb98) {
        iVar1 = FUN_006df3d0(param_1,param_2);
        *param_1 = *param_1 + -1;
        if (*param_1 == 0) {
          (**(code **)(param_1[1] + 0x18))(param_1);
        }
        *param_2 = *param_2 + -1;
        if (*param_2 == 0) {
          (**(code **)(param_2[1] + 0x18))(param_2);
        }
        iVar2 = FUN_006e0fc0();
        if (iVar2 != 0) {
          return 0xfffffffe;
        }
        if (iVar1 < 0) {
          return 0xffffffff;
        }
        return (uint)(0 < iVar1);
      }
      goto LAB_0070da58;
    }
  }
  else {
    *param_1 = *param_1 + 1;
    *param_2 = *param_2 + 1;
LAB_0070da58:
    if (param_1[1] != 0xa1eb98) goto LAB_0070daaf;
  }
  uVar3 = func_0x0070d850(param_1,param_2);
  if ((int)uVar3 < 2) {
    *param_1 = *param_1 + -1;
    if (*param_1 == 0) {
      (**(code **)(param_1[1] + 0x18))(param_1);
    }
    *param_2 = *param_2 + -1;
    if (*param_2 == 0) {
      (**(code **)(param_2[1] + 0x18))(param_2);
    }
    return uVar3;
  }
LAB_0070daaf:
  if ((param_2[1] != 0xa1eb98) || (uVar3 = func_0x0070d850(param_2,param_1), 1 < (int)uVar3)) {
    *param_1 = *param_1 + -1;
    if (*param_1 == 0) {
      (**(code **)(param_1[1] + 0x18))(param_1);
    }
    *param_2 = *param_2 + -1;
    if (*param_2 == 0) {
      (**(code **)(param_2[1] + 0x18))(param_2);
    }
    return 2;
  }
  *param_1 = *param_1 + -1;
  if (*param_1 == 0) {
    (**(code **)(param_1[1] + 0x18))(param_1);
  }
  *param_2 = *param_2 + -1;
  if (*param_2 == 0) {
    (**(code **)(param_2[1] + 0x18))(param_2);
  }
  if (-2 < (int)uVar3) {
    uVar3 = -uVar3;
  }
  return uVar3;
}

