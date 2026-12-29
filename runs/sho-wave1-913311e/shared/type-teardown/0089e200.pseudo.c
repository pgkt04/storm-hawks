
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089e200(void)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  int *piVar6;
  int *piVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  int *piVar11;
  int *piVar12;
  int *unaff_FS_OFFSET;
  int iStack_2c;
  undefined4 uStack_28;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0083b3d6;
  iStack_c = *unaff_FS_OFFSET;
  uStack_28 = _DAT_00a14188 ^ (int)register0x00000010 - 0x24U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  puVar5 = _DAT_00a56e0c;
  puRam00a56e00 = &UNK_008b1d1c;
  uStack_4 = 1;
  puVar9 = (undefined4 *)*_DAT_00a56e0c;
  while (puVar9 != puVar5) {
    puVar10 = puVar9;
    if (*(char *)((int)puVar9 + 0x15) == '\0') {
      puVar10 = (undefined4 *)puVar9[2];
      if (*(char *)((int)puVar10 + 0x15) == '\0') {
        cVar1 = *(char *)((int)*puVar10 + 0x15);
        puVar4 = (undefined4 *)*puVar10;
        while (cVar1 == '\0') {
          cVar1 = *(char *)((int)*puVar4 + 0x15);
          puVar10 = puVar4;
          puVar4 = (undefined4 *)*puVar4;
        }
      }
      else {
        cVar1 = *(char *)((int)puVar9[1] + 0x15);
        puVar8 = (undefined4 *)puVar9[1];
        puVar4 = puVar9;
        while ((puVar10 = puVar8, cVar1 == '\0' && (puVar4 == (undefined4 *)puVar10[2]))) {
          cVar1 = *(char *)((int)puVar10[1] + 0x15);
          puVar8 = (undefined4 *)puVar10[1];
          puVar4 = puVar10;
        }
      }
    }
    iVar2 = puVar9[4];
    puVar9 = puVar10;
    if (iVar2 != 0) {
      iStack_2c = 0x49157f;
      FUN_00490590();
      iStack_2c = iVar2;
      __3_YAXPAX_Z();
    }
  }
  iStack_2c = _DAT_00a56e0c[1];
  FUN_006ccec0();
  _DAT_00a56e0c[1] = _DAT_00a56e0c;
  uRam00a56e10 = 0;
  *_DAT_00a56e0c = _DAT_00a56e0c;
  _DAT_00a56e0c[2] = _DAT_00a56e0c;
  piVar6 = _DAT_00a56e18;
  puVar9 = (undefined4 *)0xa56e00;
  piVar11 = (int *)*_DAT_00a56e18;
  if ((int *)*_DAT_00a56e18 != _DAT_00a56e18) {
    do {
      piVar12 = piVar11;
      if (*(char *)((int)piVar11 + 0x15) == '\0') {
        piVar12 = (int *)piVar11[2];
        if (*(char *)((int)piVar12 + 0x15) == '\0') {
          cVar1 = *(char *)(*piVar12 + 0x15);
          piVar3 = (int *)*piVar12;
          while (cVar1 == '\0') {
            cVar1 = *(char *)(*piVar3 + 0x15);
            piVar12 = piVar3;
            piVar3 = (int *)*piVar3;
          }
        }
        else {
          cVar1 = *(char *)(piVar11[1] + 0x15);
          piVar7 = (int *)piVar11[1];
          piVar3 = piVar11;
          while ((piVar12 = piVar7, cVar1 == '\0' && (piVar3 == (int *)piVar12[2]))) {
            cVar1 = *(char *)(piVar12[1] + 0x15);
            piVar7 = (int *)piVar12[1];
            piVar3 = piVar12;
          }
        }
      }
      iVar2 = piVar11[4];
      if (iVar2 != 0) {
        FUN_00490590();
        __3_YAXPAX_Z(iVar2);
      }
      piVar11 = piVar12;
    } while (piVar12 != piVar6);
    puVar9 = puVar5;
  }
  FUN_006ccec0(*(undefined4 *)(puVar9[6] + 4));
  *(undefined4 *)(puVar9[6] + 4) = puVar9[6];
  puVar9[7] = 0;
  *(undefined4 *)puVar9[6] = puVar9[6];
  *(undefined4 *)(puVar9[6] + 8) = puVar9[6];
  FUN_006233b0(puVar9);
  FUN_00624130();
  FUN_004908e0((int)register0x00000010 + -0x24,*(undefined4 *)puVar9[6],(undefined4 *)puVar9[6]);
  __3_YAXPAX_Z(puVar9[6]);
  puVar9[6] = 0;
  puVar9[7] = 0;
  FUN_004908e0(&iStack_2c,*_DAT_00a56e0c,_DAT_00a56e0c);
  __3_YAXPAX_Z(_DAT_00a56e0c);
  _DAT_00a56e0c = (undefined4 *)0x0;
  uRam00a56e10 = 0;
  *unaff_FS_OFFSET = (int)&UNK_008b1d14;
  return;
}

