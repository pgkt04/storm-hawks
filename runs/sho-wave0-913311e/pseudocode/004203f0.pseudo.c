
void __thiscall FUN_004203f0(int param_1,char param_2)

{
  undefined4 uVar1;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 auStack_44 [17];
  
  if (param_2 != '\0') {
    memset(auStack_44,0,0x44);
    auStack_44[0] = 0x44;
    uStack_54 = 0;
    uStack_50 = 0;
    uStack_4c = 0;
    uStack_48 = 0;
    uVar1 = GetCommandLineA(0,0,0,0,0,0,auStack_44,&uStack_54);
    CreateProcessA(0,uVar1);
  }
  PostMessageA(*(undefined4 *)(param_1 + 0x4e8),0x10,0,0);
  return;
}

