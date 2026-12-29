
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006fefd0(int param_1)

{
  int *piVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int *piVar7;
  
  piVar1 = (int *)(param_1 + -0x10);
  if (*(int *)(param_1 + -8) != -2) {
    **(int **)(param_1 + -0xc) = *piVar1;
    *(undefined4 *)(*piVar1 + 4) = *(undefined4 *)(param_1 + -0xc);
    *piVar1 = 0;
  }
  iVar6 = _DAT_00a6dbc0;
  if (0 < _DAT_00a1d524) {
    _DAT_00a1d524 = _DAT_00a1d524 + -1;
  }
  if (piVar1 != (int *)0x0) {
    piVar7 = (int *)((uint)piVar1 & 0xfffff000);
    if (((_DAT_00a6dbc4 <= (uint)piVar7[4]) ||
        (iVar3 = *(int *)(_DAT_00a6dbc0 + piVar7[4] * 0x1c), 0x3ffff < (uint)((int)piVar1 - iVar3)))
       || (iVar3 == 0)) {
                    /* WARNING: Could not recover jumptable at 0x00723b4d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      free();
      return;
    }
    iVar3 = piVar7[1];
    *piVar1 = iVar3;
    piVar7[1] = (int)piVar1;
    if (iVar3 == 0) {
      *piVar7 = *piVar7 + -1;
      iVar6 = *(int *)(piVar7[5] * 8 + 0xa23be0);
      iVar3 = *(int *)(iVar6 + 0xc);
      piVar7[2] = iVar6;
      piVar7[3] = iVar3;
      *(int **)(iVar6 + 0xc) = piVar7;
      *(int **)(iVar3 + 8) = piVar7;
      return;
    }
    *piVar7 = *piVar7 + -1;
    if (*piVar7 == 0) {
      iVar3 = piVar7[2];
      iVar4 = piVar7[3];
      *(int *)(iVar3 + 0xc) = iVar4;
      *(int *)(iVar4 + 8) = iVar3;
      puVar2 = (undefined4 *)(iVar6 + piVar7[4] * 0x1c);
      piVar7[2] = *(int *)(iVar6 + 0x10 + piVar7[4] * 0x1c);
      puVar2[2] = puVar2[2] + 1;
      uVar5 = puVar2[2];
      puVar2[4] = piVar7;
      if (uVar5 == puVar2[3]) {
        if (puVar2[6] == 0) {
          _DAT_00a6dbcc = (undefined4 *)puVar2[5];
        }
        else {
          *(undefined4 *)(puVar2[6] + 0x14) = puVar2[5];
        }
        if (puVar2[5] != 0) {
          *(undefined4 *)(puVar2[5] + 0x18) = puVar2[6];
        }
        puVar2[5] = _DAT_00a6dbc8;
        _DAT_00a6dbc8 = puVar2;
        free(*puVar2);
        _DAT_00a6dbd0 = _DAT_00a6dbd0 + -1;
        *puVar2 = 0;
      }
      else {
        if (uVar5 == 1) {
          puVar2[5] = _DAT_00a6dbcc;
          puVar2[6] = 0;
          if (_DAT_00a6dbcc != (undefined4 *)0x0) {
            *(undefined4 **)((int)_DAT_00a6dbcc + 0x18) = puVar2;
          }
          _DAT_00a6dbcc = puVar2;
          return;
        }
        iVar6 = puVar2[5];
        if ((iVar6 != 0) && (*(uint *)(iVar6 + 8) < uVar5)) {
          if (puVar2[6] == 0) {
            _DAT_00a6dbcc = (undefined4 *)iVar6;
          }
          else {
            *(int *)(puVar2[6] + 0x14) = iVar6;
          }
          *(undefined4 *)(puVar2[5] + 0x18) = puVar2[6];
          iVar6 = puVar2[5];
          while ((iVar6 != 0 && (iVar6 = puVar2[5], *(uint *)(iVar6 + 8) < uVar5))) {
            puVar2[6] = iVar6;
            iVar6 = *(int *)(iVar6 + 0x14);
            puVar2[5] = iVar6;
          }
          *(undefined4 **)(puVar2[6] + 0x14) = puVar2;
          if (puVar2[5] != 0) {
            *(undefined4 **)(puVar2[5] + 0x18) = puVar2;
            return;
          }
        }
      }
    }
  }
  return;
}

