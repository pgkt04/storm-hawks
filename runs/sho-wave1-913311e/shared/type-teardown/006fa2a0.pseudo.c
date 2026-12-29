
undefined4 FUN_006fa2a0(int param_1,int *param_2,int param_3)

{
  int iVar1;
  undefined *puVar2;
  int iVar3;
  code *pcVar4;
  undefined4 uVar5;
  char *pcVar6;
  int *piVar7;
  
  puVar2 = *(undefined **)(param_1 + 8);
  if (puVar2 == &DAT_00a163b8) {
    FUN_006e0f80(PTR_DAT_00a18724,"weakly-referenced object no longer exists");
    return 0xffffffff;
  }
  iVar1 = *(int *)(puVar2 + 4);
  if ((param_2[1] == 0xa1b450) || (iVar3 = FUN_006d5670(param_2[1],0xa1b450), iVar3 != 0)) {
    *param_2 = *param_2 + 1;
  }
  else {
    if ((param_2[1] != 0xa23b20) && (iVar3 = FUN_006d5670(param_2[1],0xa23b20), iVar3 == 0)) {
      FUN_006e15d0(PTR_DAT_00a16b7c,"attribute name must be string, not \'%.200s\'",
                   *(undefined4 *)(param_2[1] + 0xc));
      return 0xffffffff;
    }
    param_2 = (int *)FUN_0071fb20(param_2,0,0);
    if (param_2 == (int *)0x0) {
      return 0xffffffff;
    }
  }
  FUN_006ec890(&param_2);
  pcVar4 = *(code **)(iVar1 + 0x4c);
  if (pcVar4 == (code *)0x0) {
    pcVar4 = *(code **)(iVar1 + 0x24);
    if (pcVar4 == (code *)0x0) {
      *param_2 = *param_2 + -1;
      if (*param_2 == 0) {
        (**(code **)(param_2[1] + 0x18))(param_2);
      }
      if ((*(int *)(iVar1 + 0x20) == 0) && (*(int *)(iVar1 + 0x48) == 0)) {
        pcVar6 = "del";
        if (param_3 != 0) {
          pcVar6 = "assign to";
        }
        FUN_006e15d0(PTR_DAT_00a16b7c,"\'%.100s\' object has no attributes (%s .%.100s)",
                     *(undefined4 *)(iVar1 + 0xc),pcVar6,param_2 + 5);
        return 0xffffffff;
      }
      pcVar6 = "del";
      if (param_3 != 0) {
        pcVar6 = "assign to";
      }
      FUN_006e15d0(PTR_DAT_00a16b7c,"\'%.100s\' object has only read-only attributes (%s .%.100s)",
                   *(undefined4 *)(iVar1 + 0xc),pcVar6,param_2 + 5);
      return 0xffffffff;
    }
    piVar7 = param_2 + 5;
  }
  else {
    piVar7 = param_2;
  }
  uVar5 = (*pcVar4)(puVar2,piVar7,param_3);
  *param_2 = *param_2 + -1;
  if (*param_2 == 0) {
    (**(code **)(param_2[1] + 0x18))(param_2);
  }
  return uVar5;
}

