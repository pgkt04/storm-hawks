
int * FUN_006f9f50(int param_1,undefined4 param_2)

{
  int iVar1;
  int *piVar2;
  int *piStack_10;
  int *piStack_c;
  int iStack_8;
  int iStack_4;
  
  piVar2 = (int *)0x0;
  piStack_10 = (int *)0x0;
  iVar1 = FUN_006e5ad0(param_2,"__new__",1,2,&iStack_8,&piStack_10);
  if (iVar1 != 0) {
    iVar1 = *(int *)(iStack_8 + 4);
    if (((*(byte *)(iVar1 + 0x54) & 0x40) == 0) || (*(int *)(iVar1 + 0x68) < 1)) {
      FUN_006e15d0(PTR_DAT_00a16b7c,"cannot create weak reference to \'%s\' object",
                   *(undefined4 *)(iVar1 + 0xc));
      return (int *)0x0;
    }
    if (piStack_10 == (int *)&DAT_00a163b8) {
      piStack_10 = (int *)0x0;
    }
    FUN_006f9ec0();
    if ((piStack_10 == (int *)0x0) && (param_1 == 0xa1c758)) {
      if (piStack_c != (int *)0x0) {
        *piStack_c = *piStack_c + 1;
        return piStack_c;
      }
    }
    piVar2 = (int *)(**(code **)(param_1 + 0x98))(param_1,0);
    if (piVar2 != (int *)0x0) {
      piVar2[4] = -1;
      piVar2[2] = iStack_8;
      if (piStack_10 != (int *)0x0) {
        *piStack_10 = *piStack_10 + 1;
      }
      piVar2[3] = (int)piStack_10;
      if ((piStack_10 != (int *)0x0) || (param_1 != 0xa1c758)) {
        FUN_006f9ec0();
        if ((iStack_4 != 0) || (piStack_c != (int *)0x0)) {
          FUN_006f9f10();
          return piVar2;
        }
      }
      FUN_006f9f30();
    }
  }
  return piVar2;
}

