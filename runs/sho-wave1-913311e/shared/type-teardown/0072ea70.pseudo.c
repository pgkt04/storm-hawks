
void FUN_0072ea70(int param_1)

{
  code *pcVar1;
  
  pcVar1 = *(code **)(param_1 + 0x10);
  if (pcVar1 != (code *)0x0) {
    if (*(int *)(param_1 + 0xc) != 0) {
      (*pcVar1)(*(undefined4 *)(param_1 + 8),*(int *)(param_1 + 0xc));
      FUN_007239c0(param_1);
      return;
    }
    (*pcVar1)(*(undefined4 *)(param_1 + 8));
  }
  FUN_007239c0(param_1);
  return;
}

