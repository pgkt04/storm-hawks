
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0070f2d0(int param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  undefined4 uVar6;
  
  if (_DAT_00a6d388 == 0) {
    _DAT_00a6d388 = FUN_006f1a70("__repr__");
    if (_DAT_00a6d388 == 0) {
      return 0;
    }
  }
  piVar1 = (int *)FUN_0070f250(param_1,_DAT_00a6d388);
  if (piVar1 != (int *)0x0) {
    uVar6 = FUN_00707680(piVar1,0,0);
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)(piVar1[1] + 0x18))(piVar1);
    }
    return uVar6;
  }
  iVar2 = FUN_006e1110(PTR_DAT_00a178f0);
  if (iVar2 == 0) {
    return 0;
  }
  FUN_006e1160();
  iVar2 = *(int *)(*(int *)(param_1 + 8) + 0x10);
  iVar3 = FUN_006fd8b0(*(undefined4 *)(*(int *)(param_1 + 8) + 0xc),"__module__");
  if (iVar2 == 0) {
LAB_0070f36c:
    puVar5 = &UNK_008d0e38;
  }
  else {
    if (*(int *)(iVar2 + 4) != 0xa1b450) {
      iVar4 = FUN_006d5670(*(int *)(iVar2 + 4),0xa1b450);
      if (iVar4 == 0) goto LAB_0070f36c;
    }
    puVar5 = (undefined *)FUN_006ecc50(iVar2);
  }
  if (iVar3 == 0) {
LAB_0070f3ae:
    uVar6 = FUN_006f2070("<?.%s instance at %p>",puVar5,param_1);
    return uVar6;
  }
  if (*(int *)(iVar3 + 4) != 0xa1b450) {
    iVar2 = FUN_006d5670(*(int *)(iVar3 + 4),0xa1b450);
    if (iVar2 == 0) goto LAB_0070f3ae;
  }
  uVar6 = FUN_006ecc50(iVar3,puVar5,param_1);
  uVar6 = FUN_006f2070("<%s.%s instance at %p>",uVar6);
  return uVar6;
}

