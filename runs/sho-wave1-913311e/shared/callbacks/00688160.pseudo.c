
void __thiscall FUN_00688160(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined1 uVar1;
  int iVar2;
  
  iVar2 = FUN_006dfe20(param_3,param_1);
  if (iVar2 == 0) {
    uVar1 = func_0x005d9400();
    FUN_00656bd0(uVar1);
    return;
  }
  FUN_00656d60("graphicsSettingsNeedRestart",0,0);
  return;
}

