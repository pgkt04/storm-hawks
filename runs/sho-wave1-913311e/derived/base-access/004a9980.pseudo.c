
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * __thiscall FUN_004a9980(int param_1,undefined4 param_2)

{
  int iVar1;
  char cVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar3 = FUN_0044a970();
  if (((*(int *)(iVar3 + 4) != 0) && (*(int *)(*(int *)(param_1 + 8) + 8) < 0x40000000)) &&
     (cVar2 = FUN_00451e40(), cVar2 != '\0')) {
    cVar2 = FUN_00630d80(0,param_2,1);
    if (cVar2 == '\0') {
      return (undefined *)0x0;
    }
    iVar3 = FUN_0044a970();
    uVar4 = *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x44);
    if (*(char *)(param_1 + 0x10) == '\0') {
      iVar1 = *(int *)(*(int *)(param_1 + 8) + 8);
      if (*(int *)(iVar3 + 8) == iVar1) {
        uVar4 = FUN_00453840(uVar4);
      }
      else {
        uVar4 = FUN_00452ed0(uVar4,iVar1);
      }
    }
    else {
      if (*(int *)(iVar3 + 8) != *(int *)(*(int *)(param_1 + 8) + 8)) {
        FUN_006e0f80(PTR_DAT_00a16b7c,"Can only call base methods on the player");
        return (undefined *)0x0;
      }
      uVar4 = FUN_00452e20(uVar4);
    }
    cVar2 = FUN_00631020(0,param_2,uVar4);
    if (cVar2 == '\0') {
      uVar4 = _c_str___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QBEPBDXZ();
      FUN_006e15d0(PTR_DAT_00a18720,"Unexpected error in call to %s",uVar4);
      return (undefined *)0x0;
    }
  }
  _DAT_00a163b8 = _DAT_00a163b8 + 1;
  return &DAT_00a163b8;
}

