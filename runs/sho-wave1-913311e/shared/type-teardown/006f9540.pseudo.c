
undefined4 FUN_006f9540(int param_1,int param_2,int param_3)

{
  code *pcVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = *(undefined4 *)(param_1 + 0xc);
  pcVar1 = *(code **)(*(int *)(param_1 + 8) + 4);
  switch(*(uint *)(*(int *)(param_1 + 8) + 8) & 0xffffff8f) {
  case 0:
    if ((param_3 == 0) || (iVar2 = FUN_006fcf20(param_3), iVar2 == 0)) {
      if (*(int *)(param_2 + 8) == 1) {
        uVar3 = (*pcVar1)(uVar3,*(undefined4 *)(param_2 + 0xc));
        return uVar3;
      }
      if (*(int *)(param_2 + 8) == 0) {
        param_2 = 0;
      }
      uVar3 = (*pcVar1)(uVar3,param_2);
      return uVar3;
    }
    break;
  case 1:
    if ((param_3 == 0) || (iVar2 = FUN_006fcf20(param_3), iVar2 == 0)) {
      uVar3 = (*pcVar1)(uVar3,param_2);
      return uVar3;
    }
    break;
  case 2:
  case 3:
    uVar3 = (*pcVar1)(uVar3,param_2,param_3);
    return uVar3;
  case 4:
    if ((param_3 == 0) || (iVar2 = FUN_006fcf20(param_3), iVar2 == 0)) {
      if (*(int *)(param_2 + 8) == 0) {
        uVar3 = (*pcVar1)(uVar3,0);
        return uVar3;
      }
      FUN_006e15d0(PTR_DAT_00a16b7c,"%.200s() takes no arguments (%zd given)",
                   **(undefined4 **)(param_1 + 8),*(int *)(param_2 + 8));
      return 0;
    }
    break;
  default:
    FUN_006e1dc0("..\\Objects\\methodobject.c",0x70);
    return 0;
  case 8:
    if ((param_3 == 0) || (iVar2 = FUN_006fcf20(param_3), iVar2 == 0)) {
      if (*(int *)(param_2 + 8) == 1) {
        uVar3 = (*pcVar1)(uVar3,*(undefined4 *)(param_2 + 0xc));
        return uVar3;
      }
      FUN_006e15d0(PTR_DAT_00a16b7c,"%.200s() takes exactly one argument (%zd given)",
                   **(undefined4 **)(param_1 + 8),*(int *)(param_2 + 8));
      return 0;
    }
  }
  FUN_006e15d0(PTR_DAT_00a16b7c,"%.200s() takes no keyword arguments",**(undefined4 **)(param_1 + 8)
              );
  return 0;
}

