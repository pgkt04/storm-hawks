
int FUN_0073ad50(int param_1,code *param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  
  if ((((((*(int *)(param_1 + 0xc) == 0) ||
         (iVar1 = (*param_2)(*(int *)(param_1 + 0xc),param_3), iVar1 == 0)) &&
        ((*(int *)(param_1 + 0x10) == 0 ||
         (iVar1 = (*param_2)(*(int *)(param_1 + 0x10),param_3), iVar1 == 0)))) &&
       ((*(int *)(param_1 + 0x14) == 0 ||
        (iVar1 = (*param_2)(*(int *)(param_1 + 0x14),param_3), iVar1 == 0)))) &&
      ((*(int *)(param_1 + 0x18) == 0 ||
       (iVar1 = (*param_2)(*(int *)(param_1 + 0x18),param_3), iVar1 == 0)))) &&
     (((((*(int *)(param_1 + 0x1c) == 0 ||
         (iVar1 = (*param_2)(*(int *)(param_1 + 0x1c),param_3), iVar1 == 0)) &&
        ((*(int *)(param_1 + 0x28) == 0 ||
         (iVar1 = (*param_2)(*(int *)(param_1 + 0x28),param_3), iVar1 == 0)))) &&
       ((*(int *)(param_1 + 0x2c) == 0 ||
        (iVar1 = (*param_2)(*(int *)(param_1 + 0x2c),param_3), iVar1 == 0)))) &&
      (((*(int *)(param_1 + 0x30) == 0 ||
        (iVar1 = (*param_2)(*(int *)(param_1 + 0x30),param_3), iVar1 == 0)) &&
       ((*(int *)(param_1 + 0x34) == 0 ||
        (iVar1 = (*param_2)(*(int *)(param_1 + 0x34),param_3), iVar1 == 0)))))))) {
    iVar1 = *(int *)(param_1 + 0x10);
    piVar3 = (int *)(param_1 + 0x138);
    for (iVar1 = *(int *)(*(int *)(iVar1 + 0x2c) + 8) + *(int *)(*(int *)(iVar1 + 0x28) + 8) + -1 +
                 *(int *)(iVar1 + 0xc); -1 < iVar1; iVar1 = iVar1 + -1) {
      if ((*piVar3 != 0) && (iVar2 = (*param_2)(*piVar3,param_3), iVar2 != 0)) {
        return iVar2;
      }
      piVar3 = piVar3 + 1;
    }
    if ((*(int **)(param_1 + 0x24) != (int *)0x0) &&
       (piVar3 = *(int **)(param_1 + 0x20), piVar3 < *(int **)(param_1 + 0x24))) {
      do {
        if ((*piVar3 != 0) && (iVar1 = (*param_2)(*piVar3,param_3), iVar1 != 0)) {
          return iVar1;
        }
        piVar3 = piVar3 + 1;
      } while (piVar3 < *(int **)(param_1 + 0x24));
    }
    iVar1 = 0;
  }
  return iVar1;
}

