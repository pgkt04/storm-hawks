
void FUN_006c3bc0(int param_1,int param_2)

{
  if (param_1 == 0) {
    (**(code **)(iRam00000000 + 4))(param_2 + 0x14);
    return;
  }
  (**(code **)(*(int *)(param_1 + -4) + 4))(param_2 + 0x14);
  return;
}

