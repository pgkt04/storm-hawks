
undefined4 FUN_006e00a0(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  code *pcVar4;
  
  pcVar4 = fprintf_exref;
  fprintf(param_2,&UNK_008d1ef4);
  iVar2 = 0;
  if (0 < *(int *)(param_1 + 8)) {
    puVar3 = (undefined4 *)(param_1 + 0xc);
    do {
      if (0 < iVar2) {
        fprintf(param_2,&DAT_008aa2d0);
      }
      iVar1 = FUN_006defc0(*puVar3,param_2,0);
      if (iVar1 != 0) {
        return 0xffffffff;
      }
      iVar2 = iVar2 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar2 < *(int *)(param_1 + 8));
    pcVar4 = fprintf_exref;
  }
  if (*(int *)(param_1 + 8) == 1) {
    (*pcVar4)(param_2,&UNK_008d1ef0);
  }
  (*pcVar4)(param_2,&DAT_008b3b14);
  return 0;
}

