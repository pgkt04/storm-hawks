
int FUN_006bb0e0(void)

{
  int iVar1;
  
  iVar1 = FUN_006bb060();
  *(int *)(iVar1 + 4) = *(int *)(iVar1 + 4) + 1;
  return iVar1 + 4;
}

