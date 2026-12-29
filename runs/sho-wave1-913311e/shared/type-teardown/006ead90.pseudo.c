
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006ead90(int param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  byte *pbVar6;
  uint uVar7;
  byte *pbVar8;
  
  if (((*(int *)(param_1 + 4) != 0xa1b450) &&
      (iVar2 = FUN_006d5670(*(int *)(param_1 + 4),0xa1b450), iVar2 == 0)) ||
     ((*(int *)(param_2 + 4) != 0xa1b450 &&
      (iVar2 = FUN_006d5670(*(int *)(param_2 + 4),0xa1b450), iVar2 == 0)))) {
    _DAT_00a16480 = _DAT_00a16480 + 1;
    return;
  }
  if (param_1 == param_2) {
    switch(param_3) {
    case 0:
    case 3:
    case 4:
      _DAT_00a191d8 = _DAT_00a191d8 + 1;
      return;
    case 1:
    case 2:
    case 5:
      _DAT_00a191e4 = _DAT_00a191e4 + 1;
      return;
    }
  }
  if (param_3 == 2) {
    uVar3 = *(uint *)(param_1 + 8);
    if (uVar3 != *(uint *)(param_2 + 8)) goto LAB_006eafd0;
    pbVar8 = (byte *)(param_1 + 0x14);
    pbVar6 = (byte *)(param_2 + 0x14);
    if (*(char *)(param_1 + 0x14) != *(char *)(param_2 + 0x14)) goto LAB_006eafd0;
    for (; 3 < uVar3; uVar3 = uVar3 - 4) {
      if (*(int *)pbVar8 != *(int *)pbVar6) goto LAB_006eae4e;
      pbVar6 = pbVar6 + 4;
      pbVar8 = pbVar8 + 4;
    }
    if (uVar3 == 0) {
LAB_006eaeab:
      iVar4 = 0;
    }
    else {
LAB_006eae4e:
      iVar2 = (uint)*pbVar8 - (uint)*pbVar6;
      if (iVar2 == 0) {
        if (uVar3 == 1) goto LAB_006eaeab;
        iVar2 = (uint)pbVar8[1] - (uint)pbVar6[1];
        if (iVar2 == 0) {
          if (uVar3 == 2) goto LAB_006eaeab;
          iVar2 = (uint)pbVar8[2] - (uint)pbVar6[2];
          if (iVar2 == 0) {
            if ((uVar3 == 3) || (iVar2 = (uint)pbVar8[3] - (uint)pbVar6[3], iVar2 == 0))
            goto LAB_006eaeab;
          }
        }
      }
      iVar4 = 1;
      if (iVar2 < 1) {
        iVar4 = -1;
      }
    }
    if (iVar4 != 0) goto LAB_006eafd0;
    goto code_r0x006eaeb5;
  }
  uVar3 = *(uint *)(param_2 + 8);
  uVar1 = *(uint *)(param_1 + 8);
  uVar5 = uVar1;
  if ((int)uVar3 <= (int)uVar1) {
    uVar5 = uVar3;
  }
  if ((int)uVar5 < 1) {
LAB_006eaf74:
    if ((int)uVar1 < (int)uVar3) {
      uVar7 = 0xffffffff;
    }
    else {
      uVar7 = (uint)((int)uVar3 < (int)uVar1);
    }
  }
  else {
    pbVar8 = (byte *)(param_1 + 0x14);
    pbVar6 = (byte *)(param_2 + 0x14);
    uVar7 = (uint)*(byte *)(param_1 + 0x14) - (uint)*(byte *)(param_2 + 0x14);
    if (uVar7 == 0) {
      for (; 3 < uVar5; uVar5 = uVar5 - 4) {
        if (*(int *)pbVar8 != *(int *)pbVar6) goto LAB_006eaf0d;
        pbVar6 = pbVar6 + 4;
        pbVar8 = pbVar8 + 4;
      }
      if (uVar5 == 0) {
LAB_006eaf6a:
        uVar7 = 0;
      }
      else {
LAB_006eaf0d:
        iVar2 = (uint)*pbVar8 - (uint)*pbVar6;
        if (iVar2 == 0) {
          if (uVar5 == 1) goto LAB_006eaf6a;
          iVar2 = (uint)pbVar8[1] - (uint)pbVar6[1];
          if (iVar2 == 0) {
            if (uVar5 == 2) goto LAB_006eaf6a;
            iVar2 = (uint)pbVar8[2] - (uint)pbVar6[2];
            if (iVar2 == 0) {
              if ((uVar5 == 3) || (iVar2 = (uint)pbVar8[3] - (uint)pbVar6[3], iVar2 == 0))
              goto LAB_006eaf6a;
            }
          }
        }
        uVar7 = 1;
        if (iVar2 < 1) {
          uVar7 = 0xffffffff;
        }
      }
      if (uVar7 == 0) goto LAB_006eaf74;
    }
  }
  switch(param_3) {
  case 0:
    uVar7 = (uint)((int)uVar7 < 0);
    break;
  case 1:
    uVar7 = (uint)((int)uVar7 < 1);
    break;
  case 2:
    break;
  case 3:
    uVar7 = (uint)(uVar7 != 0);
    break;
  case 4:
    uVar7 = (uint)(0 < (int)uVar7);
    break;
  case 5:
    uVar7 = (uint)(-1 < (int)uVar7);
    break;
  default:
    _DAT_00a16480 = _DAT_00a16480 + 1;
    return;
  }
  if (uVar7 == 0) {
LAB_006eafd0:
    _DAT_00a191d8 = _DAT_00a191d8 + 1;
    return;
  }
code_r0x006eaeb5:
  _DAT_00a191e4 = _DAT_00a191e4 + 1;
  return;
}

