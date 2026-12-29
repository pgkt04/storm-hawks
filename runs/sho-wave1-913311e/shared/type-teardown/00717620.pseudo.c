
void FUN_00717620(undefined4 param_1)

{
  undefined *puVar1;
  int iVar2;
  
  puVar1 = (undefined *)FUN_00717280(param_1);
  if (puVar1 == (undefined *)0x0) {
    FUN_006e1160();
    puVar1 = &UNK_008d0e38;
  }
  iVar2 = func_0x00717310(param_1);
  if (iVar2 == 0) {
    FUN_006e1160();
    FUN_006f2070("<module \'%s\' (built-in)>",puVar1);
    return;
  }
  FUN_006f2070("<module \'%s\' from \'%s\'>",puVar1,iVar2);
  return;
}

