
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089f9a0(void)

{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int *piVar4;
  int iVar5;
  undefined *puVar6;
  undefined *unaff_ESI;
  undefined *puStack_18;
  undefined4 uStack_14;
  
  puVar3 = _DAT_00a62cd4;
  _DAT_00a5b924 = &UNK_008bcd4c;
  puVar6 = &DAT_00a5b92c;
  _DAT_00a5b92c = &UNK_008c38dc;
  if (_DAT_00a62cc8 != 0) {
    puStack_18 = (undefined *)*_DAT_00a62cd4;
    uStack_14 = 0xffffffff;
    WaitForSingleObject();
    *(undefined1 *)(puVar3 + 1) = 1;
    iVar2 = _DAT_00a62cc8;
    piVar1 = *(int **)(_DAT_00a62cc8 + 4);
    piVar4 = (int *)*piVar1;
    if (piVar4 != piVar1) {
      do {
        if ((undefined *)piVar4[2] == &DAT_00a5b92c) break;
        piVar4 = (int *)*piVar4;
      } while (piVar4 != piVar1);
      if (piVar4 != piVar1) {
        *(int *)piVar4[1] = *piVar4;
        *(int *)(*piVar4 + 4) = piVar4[1];
        __3_YAXPAX_Z(piVar4);
        *(int *)(iVar2 + 8) = *(int *)(iVar2 + 8) + -1;
      }
    }
    puVar3 = _DAT_00a62cd4;
    iVar2 = *(int *)(_DAT_00a62cc8 + 8);
    *(undefined1 *)(_DAT_00a62cd4 + 1) = 0;
    ReleaseMutex(*puVar3);
    iVar5 = _DAT_00a62cc8;
    if (iVar2 == 0) {
      if (_DAT_00a62cc8 != 0) {
        FUN_005cab80();
        __3_YAXPAX_Z(iVar5);
      }
      puVar3 = _DAT_00a62cd4;
      _DAT_00a62cc8 = 0;
      if (_DAT_00a62cd4 != (undefined4 *)0x0) {
        CloseHandle(*_DAT_00a62cd4);
        __3_YAXPAX_Z(puVar3);
      }
      iVar2 = _DAT_00a62ccc;
      _DAT_00a62cd4 = (undefined4 *)0x0;
      if (_DAT_00a62ccc != 0) {
        FUN_005cab80();
        __3_YAXPAX_Z(iVar2);
      }
      puVar3 = _DAT_00a62cd0;
      _DAT_00a62ccc = 0;
      if (_DAT_00a62cd0 != (undefined4 *)0x0) {
        CloseHandle(*_DAT_00a62cd0);
        __3_YAXPAX_Z(puVar3);
      }
      _DAT_00a62cd0 = (undefined4 *)0x0;
      puVar6 = unaff_ESI;
    }
    puVar3 = _DAT_00a62cd0;
    if (_DAT_00a62ccc != 0) {
      WaitForSingleObject(*_DAT_00a62cd0,0xffffffff);
      *(undefined1 *)(puVar3 + 1) = 1;
      iVar2 = *(int *)(_DAT_00a62ccc + 4);
      puStack_18 = puVar6;
      iVar5 = FUN_008119c0(iVar2,*(undefined4 *)(iVar2 + 4),&puStack_18);
      FUN_005b6110(1);
      puVar3 = _DAT_00a62cd0;
      *(int *)(iVar2 + 4) = iVar5;
      **(int **)(iVar5 + 4) = iVar5;
      *(undefined1 *)(puVar3 + 1) = 0;
      ReleaseMutex(*puVar3);
    }
  }
  return;
}

