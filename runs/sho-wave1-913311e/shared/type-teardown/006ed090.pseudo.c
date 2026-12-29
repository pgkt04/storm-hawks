
void FUN_006ed090(int *param_1)

{
  if (param_1[1] == 0xa1b450) {
    *param_1 = *param_1 + 1;
    return;
  }
  FUN_006ec9b0(param_1 + 5,param_1[2]);
  return;
}

