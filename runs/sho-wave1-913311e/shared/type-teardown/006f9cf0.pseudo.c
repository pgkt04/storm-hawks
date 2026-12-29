
int * FUN_006f9cf0(int param_1,undefined4 param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = FUN_006e7b00(param_2,param_3,":__call__",0xa6cbb4);
  if (iVar2 == 0) {
    return (int *)0x0;
  }
  piVar1 = *(int **)(param_1 + 8);
  *piVar1 = *piVar1 + 1;
  return piVar1;
}

