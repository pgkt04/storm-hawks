
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_00721040(undefined4 param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  char *pcVar3;
  undefined *puVar4;
  
  uVar1 = func_0x00720f60(param_1,param_2);
  if ((uVar1 != 0xffffffff) || (iVar2 = FUN_006e0fc0(), iVar2 == 0)) {
    switch(param_3) {
    case 0:
      puVar4 = (undefined *)FUN_006e5360(uVar1 == 0xffffffff);
      return puVar4;
    case 1:
      puVar4 = (undefined *)FUN_006e5360((int)uVar1 < 1);
      return puVar4;
    case 2:
      puVar4 = (undefined *)FUN_006e5360(uVar1 == 0);
      return puVar4;
    case 3:
      puVar4 = (undefined *)FUN_006e5360(uVar1 != 0);
      return puVar4;
    case 4:
      uVar1 = (uint)(uVar1 == 1);
      break;
    case 5:
      puVar4 = (undefined *)FUN_006e5360(-1 < (int)uVar1);
      return puVar4;
    }
    puVar4 = (undefined *)FUN_006e5360(uVar1);
    return puVar4;
  }
  iVar2 = FUN_006e1110(PTR_DAT_00a16b7c);
  if (iVar2 != 0) {
    FUN_006e1160();
    _DAT_00a16480 = _DAT_00a16480 + 1;
    return &DAT_00a16480;
  }
  if (((param_3 == 2) || (param_3 == 3)) && (iVar2 = FUN_006e1110(PTR_DAT_00a18044), iVar2 != 0)) {
    FUN_006e1160();
    pcVar3 = 
    "Unicode equal comparison failed to convert both arguments to Unicode - interpreting them as being unequal"
    ;
    if (param_3 != 2) {
      pcVar3 = 
      "Unicode unequal comparison failed to convert both arguments to Unicode - interpreting them as being unequal"
      ;
    }
    iVar2 = FUN_006e1970(PTR_DAT_00a18ecc,pcVar3,1);
    if (-1 < iVar2) {
      puVar4 = (undefined *)FUN_006e5360(param_3 == 3);
      return puVar4;
    }
  }
  return (undefined *)0x0;
}

