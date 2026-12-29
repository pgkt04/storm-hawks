
int FUN_00755bd0(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 4) == 0xa35290) {
    iVar1 = FUN_006ddd80(0xa353a8);
    if (iVar1 != 0) {
      *(undefined4 *)(iVar1 + 8) = 0;
      *(undefined4 *)(iVar1 + 0xc) = *(undefined4 *)(param_1 + 8);
      *(undefined4 *)(iVar1 + 0x10) = *(undefined4 *)(param_1 + 0xc);
      *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(param_1 + 0x10);
      return iVar1;
    }
  }
  else {
    FUN_006e1dc0("..\\Objects\\rangeobject.c",0x108);
  }
  return 0;
}

