
undefined4 FUN_0072f520(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 uStack_4;
  
  uStack_4 = FUN_006ecac0(&UNK_008dacf0);
  piVar1 = (int *)FUN_006ecac0(&DAT_008aa2d0);
  uVar2 = FUN_006dddb0(*(undefined4 *)(param_1 + 8));
  FUN_006ec4c0(&uStack_4,uVar2);
  FUN_006ec440(&uStack_4,piVar1);
  uVar2 = FUN_006dddb0(*(undefined4 *)(param_1 + 0xc));
  FUN_006ec4c0(&uStack_4,uVar2);
  FUN_006ec440(&uStack_4,piVar1);
  uVar2 = FUN_006dddb0(*(undefined4 *)(param_1 + 0x10));
  FUN_006ec4c0(&uStack_4,uVar2);
  uVar2 = FUN_006ecac0(&DAT_008b3b14);
  FUN_006ec4c0(&uStack_4,uVar2);
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
  return uStack_4;
}

