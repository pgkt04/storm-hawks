
int FUN_00665cb0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 0) {
    iVar1 = FUN_00656d60("Vector4Swizzle",0,0);
    return iVar1;
  }
  iVar1 = FUN_00665c20();
  if (iVar1 == 0) {
    return 0;
  }
  return iVar1 + 4;
}

