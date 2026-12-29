
undefined4 FUN_006d9980(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int *piStack_8;
  int *piStack_4;
  
  piStack_8 = (int *)0x0;
  iVar2 = 0;
  iVar1 = FUN_006e5c00("super",param_3);
  if (iVar1 != 0) {
    iVar1 = FUN_006e7c80(param_2,&UNK_008d13b4,0xa15380,&piStack_4,&piStack_8);
    if (iVar1 != 0) {
      if (piStack_8 == (int *)&DAT_00a163b8) {
        piStack_8 = (int *)0x0;
      }
      else if (piStack_8 != (int *)0x0) {
        iVar2 = FUN_006d9800(piStack_4);
        if (iVar2 == 0) {
          return 0xffffffff;
        }
        *piStack_8 = *piStack_8 + 1;
      }
      *piStack_4 = *piStack_4 + 1;
      *(int *)(param_1 + 0x10) = iVar2;
      *(int **)(param_1 + 8) = piStack_4;
      *(int **)(param_1 + 0xc) = piStack_8;
      return 0;
    }
  }
  return 0xffffffff;
}

