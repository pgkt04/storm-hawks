
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0070e660(int param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  undefined4 uStack_20c;
  undefined4 uStack_208;
  undefined1 auStack_204 [256];
  undefined1 auStack_104 [256];
  uint uStack_4;
  
  uStack_4 = _DAT_00a14188 ^ (uint)&uStack_20c;
  uStack_20c = *(undefined4 *)(param_1 + 8);
  uVar5 = *(undefined4 *)(param_1 + 0x10);
  piVar7 = *(int **)(param_1 + 0xc);
  uStack_208 = param_3;
  iVar2 = FUN_006dfe20(param_2);
  if (piVar7 == (int *)0x0) {
    iVar8 = 0;
    if ((0 < iVar2) && (iVar8 = param_2[3], iVar8 != 0)) {
      iVar2 = func_0x00703ef0(iVar8,uVar5);
      if (iVar2 < 0) goto LAB_0070e7a0;
      if (iVar2 != 0) {
        *param_2 = *param_2 + 1;
        piVar6 = param_2;
        goto LAB_0070e778;
      }
    }
    FUN_0070e580();
    FUN_0070e5f0(0x100);
    uVar5 = uStack_20c;
    pcVar3 = "";
    if (iVar8 != 0) {
      pcVar3 = " instance";
    }
    uVar4 = FUN_007077c0(uStack_20c,auStack_104,auStack_204,pcVar3);
    uVar5 = FUN_00707750(uVar5,uVar4);
    FUN_006e15d0(PTR_DAT_00a16b7c,
                 "unbound method %s%s must be called with %s instance as first argument (got %s%s instead)"
                 ,uVar5);
  }
  else {
    piVar6 = (int *)FUN_006dfd20(iVar2 + 1);
    if (piVar6 == (int *)0x0) goto LAB_0070e7a0;
    *piVar7 = *piVar7 + 1;
    piVar6[3] = (int)piVar7;
    if (0 < iVar2) {
      piVar7 = piVar6 + 4;
      param_2 = param_2 + 3;
      do {
        piVar1 = (int *)*param_2;
        if (piVar1 != (int *)0x0) {
          *piVar1 = *piVar1 + 1;
        }
        *piVar7 = (int)piVar1;
        param_2 = param_2 + 1;
        piVar7 = piVar7 + 1;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
    }
LAB_0070e778:
    FUN_00703710(uStack_20c,piVar6,uStack_208);
    *piVar6 = *piVar6 + -1;
    if (*piVar6 == 0) {
      (**(code **)(piVar6[1] + 0x18))(piVar6);
    }
  }
LAB_0070e7a0:
  FUN_00694b8e();
  return;
}

