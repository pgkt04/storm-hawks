
void FUN_006bc9c0(int param_1,int param_2,int param_3)

{
  param_2 = param_2 + 0x14;
  if (param_3 == 0) {
    if (param_1 == 0) {
      FUN_0068b540(param_2);
      return;
    }
    FUN_0068b540(param_2);
    return;
  }
  if (param_1 == 0) {
    FUN_006bc7e0(param_2,param_3);
    return;
  }
  FUN_006bc7e0(param_2,param_3);
  return;
}

