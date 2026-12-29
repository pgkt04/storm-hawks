
undefined4 FUN_00751910(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  code *pcVar7;
  
  iVar2 = param_1;
  if (*(int *)(param_1 + 8) == 0) {
    iVar6 = *(int *)(param_1 + 0x10);
    param_1 = *(int *)(param_1 + 0xc);
LAB_00751926:
    uVar3 = FUN_006ec9b0(param_1,iVar6);
    return uVar3;
  }
  puVar1 = *(undefined4 **)(*(int *)(*(int *)(param_1 + 8) + 4) + 0x50);
  iVar4 = (*(code *)puVar1[2])(*(int *)(param_1 + 8),0);
  if (iVar4 == 1) {
    if (*(int *)(iVar2 + 0x18) == 0) {
      pcVar7 = (code *)puVar1[1];
    }
    else {
      pcVar7 = (code *)*puVar1;
    }
    if (pcVar7 == (code *)0x0) {
      FUN_006e15d0(PTR_DAT_00a16b7c,"%s buffer type not available",&UNK_008df610);
      return 0;
    }
    iVar4 = (*pcVar7)(*(undefined4 *)(iVar2 + 8),0,&param_1);
    if (-1 < iVar4) {
      iVar5 = *(int *)(iVar2 + 0x14);
      if (iVar4 < *(int *)(iVar2 + 0x14)) {
        iVar5 = iVar4;
      }
      param_1 = param_1 + iVar5;
      iVar6 = *(int *)(iVar2 + 0x10);
      if (*(int *)(iVar2 + 0x10) == -1) {
        iVar6 = iVar4;
      }
      if (iVar4 < iVar5 + iVar6) {
        uVar3 = FUN_006ec9b0(param_1,iVar4 - iVar5);
        return uVar3;
      }
      goto LAB_00751926;
    }
  }
  else {
    FUN_006e0f80(PTR_DAT_00a16b7c,"single-segment buffer object expected");
  }
  return 0;
}

