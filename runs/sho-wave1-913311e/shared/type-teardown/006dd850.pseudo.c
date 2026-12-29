
undefined4 FUN_006dd850(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((*(uint *)(param_1 + 0x54) & 0x200) == 0) {
    FUN_006e15d0(PTR_DAT_00a16b7c,"can\'t set attributes of built-in/extension type \'%s\'",
                 *(undefined4 *)(param_1 + 0xc));
    return 0xffffffff;
  }
  iVar1 = FUN_006de870(param_1,param_2,param_3);
  if (iVar1 < 0) {
    return 0xffffffff;
  }
  uVar2 = FUN_006dcb10();
  return uVar2;
}

