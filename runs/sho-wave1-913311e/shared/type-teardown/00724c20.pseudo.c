
/* WARNING: Removing unreachable block (ram,0x0070384f) */

int * FUN_00724c20(int *param_1,undefined *param_2,undefined *param_3)

{
  int iVar1;
  int *piVar2;
  
  if ((param_2 == (undefined *)0x0) || (param_2 == &DAT_00a163b8)) {
    *param_1 = *param_1 + 1;
    return param_1;
  }
  iVar1 = param_1[2];
  if (iVar1 == 0) {
    FUN_006e0f80(PTR_DAT_00a178f0,"unreadable attribute");
    return (int *)0x0;
  }
  param_3 = param_2;
  if (iVar1 != 0) {
    FUN_006ea240(&UNK_008abe4c,&param_3);
    piVar2 = (int *)FUN_00703780(iVar1);
    return piVar2;
  }
  iVar1 = FUN_006e0fc0();
  if (iVar1 == 0) {
    FUN_006e0f80(PTR_DAT_00a18720,"null argument to internal routine");
  }
  return (int *)0x0;
}

