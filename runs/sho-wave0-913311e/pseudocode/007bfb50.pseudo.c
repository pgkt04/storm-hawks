
undefined4 FUN_007bfb50(undefined4 param_1,int *param_2)

{
  int iVar1;
  
  iVar1 = inet_addr(param_1);
  if (iVar1 != -1) {
    *param_2 = iVar1;
    return 0;
  }
  iVar1 = gethostbyname(param_1);
  if (iVar1 == 0) {
    return 0xffffffff;
  }
  *param_2 = *(int *)**(undefined4 **)(iVar1 + 0xc);
  return 0;
}

