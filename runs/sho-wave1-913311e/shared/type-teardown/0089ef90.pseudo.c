
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089ef90(void)

{
  int iVar1;
  undefined1 auStack_2 [2];
  
  iVar1 = _DAT_00a597c8;
  if (_DAT_00a597c8 != 0) {
    CloseHandle(*(undefined4 *)(_DAT_00a597c8 + 0xc));
    func_0x004ee260(auStack_2 + -6,**(undefined4 **)(iVar1 + 4),*(undefined4 **)(iVar1 + 4));
    __3_YAXPAX_Z(*(undefined4 *)(iVar1 + 4));
    *(undefined4 *)(iVar1 + 4) = 0;
    *(undefined4 *)(iVar1 + 8) = 0;
    __3_YAXPAX_Z(iVar1);
    _DAT_00a597c8 = 0;
  }
  return;
}

