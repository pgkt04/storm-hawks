
undefined4 FUN_0070e190(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int iStack_c;
  undefined *puStack_8;
  undefined4 uStack_4;
  
  iStack_c = 0;
  iVar1 = FUN_006e5c00("instancemethod",param_3);
  if (iVar1 == 0) {
    return 0;
  }
  iVar1 = FUN_006e5ad0(param_2,"instancemethod",2,3,&uStack_4,&puStack_8,&iStack_c);
  if (iVar1 == 0) {
    return 0;
  }
  iVar1 = FUN_006df870(uStack_4);
  if (iVar1 == 0) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"first argument must be callable");
    return 0;
  }
  if (puStack_8 == &DAT_00a163b8) {
    puStack_8 = (undefined *)0x0;
  }
  else if (puStack_8 != (undefined *)0x0) goto LAB_0070e23b;
  if (iStack_c == 0) {
    FUN_006e0f80(PTR_DAT_00a16b7c,"unbound methods must have non-NULL im_class");
    return 0;
  }
LAB_0070e23b:
  uVar2 = FUN_0070e000(uStack_4,puStack_8,iStack_c);
  return uVar2;
}

