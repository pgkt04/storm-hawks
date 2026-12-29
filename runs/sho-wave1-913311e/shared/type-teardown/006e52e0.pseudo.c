
undefined4 FUN_006e52e0(int param_1,undefined4 param_2)

{
  char *pcVar1;
  
  pcVar1 = "False";
  if (*(int *)(param_1 + 8) != 0) {
    pcVar1 = "True";
  }
  fputs(pcVar1,param_2);
  return 0;
}

