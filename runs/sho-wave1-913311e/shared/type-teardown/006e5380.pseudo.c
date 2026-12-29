
int * FUN_006e5380(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int *piVar2;
  undefined *puStack_4;
  
  puStack_4 = &DAT_00a191d8;
  iVar1 = FUN_006e7b00(param_2,param_3,&UNK_008d35dc,0xa18f90,&puStack_4);
  if (iVar1 != 0) {
    iVar1 = FUN_006dea90(puStack_4);
    if (-1 < iVar1) {
      piVar2 = (int *)&DAT_00a191e4;
      if (iVar1 == 0) {
        piVar2 = (int *)&DAT_00a191d8;
      }
      *piVar2 = *piVar2 + 1;
      return piVar2;
    }
  }
  return (int *)0x0;
}

