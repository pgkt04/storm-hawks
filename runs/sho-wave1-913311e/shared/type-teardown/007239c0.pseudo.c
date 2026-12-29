
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_007239c0(int *param_1)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int *piVar6;
  
  iVar5 = _DAT_00a6dbc0;
  if (param_1 != (int *)0x0) {
    piVar6 = (int *)((uint)param_1 & 0xfffff000);
    if (((_DAT_00a6dbc4 <= (uint)piVar6[4]) ||
        (iVar2 = *(int *)(_DAT_00a6dbc0 + piVar6[4] * 0x1c), 0x3ffff < (uint)((int)param_1 - iVar2))
        ) || (iVar2 == 0)) {
                    /* WARNING: Could not recover jumptable at 0x00723b4d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      free();
      return;
    }
    iVar2 = piVar6[1];
    *param_1 = iVar2;
    piVar6[1] = (int)param_1;
    if (iVar2 == 0) {
      *piVar6 = *piVar6 + -1;
      iVar5 = *(int *)(piVar6[5] * 8 + 0xa23be0);
      iVar2 = *(int *)(iVar5 + 0xc);
      piVar6[2] = iVar5;
      piVar6[3] = iVar2;
      *(int **)(iVar5 + 0xc) = piVar6;
      *(int **)(iVar2 + 8) = piVar6;
      return;
    }
    *piVar6 = *piVar6 + -1;
    if (*piVar6 == 0) {
      iVar2 = piVar6[2];
      iVar3 = piVar6[3];
      *(int *)(iVar2 + 0xc) = iVar3;
      *(int *)(iVar3 + 8) = iVar2;
      puVar1 = (undefined4 *)(iVar5 + piVar6[4] * 0x1c);
      piVar6[2] = *(int *)(iVar5 + 0x10 + piVar6[4] * 0x1c);
      puVar1[2] = puVar1[2] + 1;
      uVar4 = puVar1[2];
      puVar1[4] = piVar6;
      if (uVar4 == puVar1[3]) {
        if (puVar1[6] == 0) {
          _DAT_00a6dbcc = (undefined4 *)puVar1[5];
        }
        else {
          *(undefined4 *)(puVar1[6] + 0x14) = puVar1[5];
        }
        if (puVar1[5] != 0) {
          *(undefined4 *)(puVar1[5] + 0x18) = puVar1[6];
        }
        puVar1[5] = _DAT_00a6dbc8;
        _DAT_00a6dbc8 = puVar1;
        free(*puVar1);
        _DAT_00a6dbd0 = _DAT_00a6dbd0 + -1;
        *puVar1 = 0;
      }
      else {
        if (uVar4 == 1) {
          puVar1[5] = _DAT_00a6dbcc;
          puVar1[6] = 0;
          if (_DAT_00a6dbcc != (undefined4 *)0x0) {
            *(undefined4 **)((int)_DAT_00a6dbcc + 0x18) = puVar1;
          }
          _DAT_00a6dbcc = puVar1;
          return;
        }
        iVar5 = puVar1[5];
        if ((iVar5 != 0) && (*(uint *)(iVar5 + 8) < uVar4)) {
          if (puVar1[6] == 0) {
            _DAT_00a6dbcc = (undefined4 *)iVar5;
          }
          else {
            *(int *)(puVar1[6] + 0x14) = iVar5;
          }
          *(undefined4 *)(puVar1[5] + 0x18) = puVar1[6];
          iVar5 = puVar1[5];
          while ((iVar5 != 0 && (iVar5 = puVar1[5], *(uint *)(iVar5 + 8) < uVar4))) {
            puVar1[6] = iVar5;
            iVar5 = *(int *)(iVar5 + 0x14);
            puVar1[5] = iVar5;
          }
          *(undefined4 **)(puVar1[6] + 0x14) = puVar1;
          if (puVar1[5] != 0) {
            *(undefined4 **)(puVar1[5] + 0x18) = puVar1;
            return;
          }
        }
      }
    }
  }
  return;
}

