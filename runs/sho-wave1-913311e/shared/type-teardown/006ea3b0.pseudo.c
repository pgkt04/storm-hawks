
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006ea3b0(undefined4 *param_1)

{
  undefined4 uVar1;
  int iVar2;
  char *pcVar3;
  
  uVar1 = _DAT_00a6c638;
  iVar2 = param_1[4];
  if (iVar2 != 0) {
    if (iVar2 == 1) {
      *param_1 = 3;
      iVar2 = FUN_006fbe60(uVar1,param_1);
      if (iVar2 == 0) goto LAB_006ea401;
      pcVar3 = "deletion of interned string failed";
    }
    else {
      if (iVar2 == 2) {
        FUN_006e86f0("Immortal interned string died.");
      }
      pcVar3 = "Inconsistent interned string state.";
    }
    FUN_006e86f0(pcVar3);
  }
LAB_006ea401:
  (**(code **)(param_1[1] + 0xa0))(param_1);
  return;
}

