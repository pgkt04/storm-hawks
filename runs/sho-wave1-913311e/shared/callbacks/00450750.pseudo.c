
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00450750(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  uint uVar3;
  undefined4 uVar4;
  float10 fVar5;
  char *pcVar6;
  int *piStack_28;
  undefined4 uStack_24;
  double dStack_20;
  double dStack_18;
  int *piStack_10;
  undefined4 uStack_c;
  char *pcStack_8;
  undefined4 uStack_4;
  
  dStack_20 = 0.0;
  piStack_28 = (int *)0x0;
  iVar1 = FUN_006e7c80(param_2,&UNK_008acadc,&dStack_20,&piStack_28);
  if (((iVar1 == 0) || (piStack_28 == (int *)0x0)) || (iVar1 = FUN_006df870(piStack_28), iVar1 == 0)
     ) {
    pcVar6 = "py_callback: Argument parsing error.";
LAB_00450730:
    FUN_006e0f80(PTR_DAT_00a16b7c,pcVar6);
    return 0;
  }
  if (dStack_20 < 0.0) {
    dStack_20 = 0.0;
  }
  fVar5 = (float10)FUN_0041fc20();
  dStack_20 = (double)(fVar5 + (float10)dStack_20);
  *piStack_28 = *piStack_28 + 1;
  if (_DAT_00a56148 == 0) {
    uVar3 = FUN_004d31f0();
    if (0xfffe < uVar3) {
      pcVar6 = "py_callback: Callback handle overflow.";
      goto LAB_00450730;
    }
    uStack_24 = CONCAT22(1,(short)uVar3 + 1);
  }
  else {
    puVar2 = (undefined4 *)FUN_0044ec00();
    _DAT_00a56148 = _DAT_00a56148 + -1;
    uStack_24 = CONCAT22((short)((uint)*puVar2 >> 0x10) + 1,(short)*puVar2);
    if (_DAT_00a56148 == 0) {
      _DAT_00a56144 = 0;
    }
  }
  dStack_18 = dStack_20;
  piStack_10 = piStack_28;
  uStack_c = FUN_006dfd20(0);
  uVar4 = uStack_24;
  pcStack_8 = "BigWorld Callback: ";
  uStack_4 = uStack_24;
  FUN_00450370(&dStack_18);
  uVar4 = FUN_007050a0(uVar4);
  return uVar4;
}

