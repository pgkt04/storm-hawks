
undefined4 FUN_0070c8c0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &DAT_00a163b8;
  iVar1 = FUN_006e7c80(param_2,"O!|O:instance",0xa1e968,&uStack_4,&puStack_8);
  if (iVar1 != 0) {
    if (puStack_8 == &DAT_00a163b8) {
      puStack_8 = (undefined *)0x0;
      uVar2 = FUN_0070c7d0(uStack_4,0);
      return uVar2;
    }
    if ((*(int *)(puStack_8 + 4) == 0xa1d1b8) ||
       (iVar1 = FUN_006d5670(*(undefined4 *)(puStack_8 + 4),0xa1d1b8), iVar1 != 0)) {
      uVar2 = FUN_0070c7d0(uStack_4,puStack_8);
      return uVar2;
    }
    FUN_006e0f80(PTR_DAT_00a16b7c,"instance() second arg must be dictionary or None");
  }
  return 0;
}

