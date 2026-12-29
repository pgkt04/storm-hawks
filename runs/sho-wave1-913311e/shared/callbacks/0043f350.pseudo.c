
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_0043f350(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined *puVar2;
  
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 != 0) {
    puVar2 = (undefined *)FUN_00656d60("server",0,0);
    return puVar2;
  }
  iVar1 = FUN_0043efb0();
  if (*(char *)(iVar1 + 8) != '\0') {
    iVar1 = _c_str___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QBEPBDXZ();
    if (iVar1 != 0) {
      puVar2 = (undefined *)thunk_FUN_006ecac0(iVar1);
      return puVar2;
    }
  }
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  return &DAT_00a163b8;
}

