
void FUN_00530ce0(int param_1,int param_2,int param_3)

{
  param_2 = param_2 + 0x14;
  if (param_3 == 0) {
    if (param_1 == 0) {
      FUN_0052cf30(param_2);
      return;
    }
    FUN_0052cf30(param_2);
    return;
  }
  if (param_1 == 0) {
    FUN_0052fdf0(param_2,param_3);
    return;
  }
  FUN_0052fdf0(param_2,param_3);
  return;
}

