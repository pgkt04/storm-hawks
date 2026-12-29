
int __thiscall
FUN_004a9a70(int param_1,undefined1 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5
            )

{
  undefined4 unaff_ESI;
  undefined4 unaff_retaddr;
  
  FUN_0068a970(param_5,0);
  *(undefined1 *)(param_1 + 0x10) = param_2;
  *(undefined4 *)(param_1 + 8) = unaff_ESI;
  *(undefined4 *)(param_1 + 0xc) = unaff_retaddr;
  return param_1;
}

