
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0043f020(undefined4 param_1,int *param_2,int *param_3)

{
  int unaff_EDI;
  int *unaff_FS_OFFSET;
  int iStack_c;
  undefined1 *puStack_8;
  undefined1 uStack_4;
  undefined3 uStack_3;
  
  puStack_8 = &LAB_00832c48;
  iStack_c = *unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&iStack_c;
  if (param_3 != (int *)0x0) {
    *param_3 = *param_3 + 1;
  }
  uStack_4 = 2;
  uStack_3 = 0;
  FUN_0043efb0(param_1,param_2);
  _uStack_4 = CONCAT31(uStack_3,1);
  FUN_0043e5b0();
  if ((param_2 != (int *)0x0) && (*param_2 = *param_2 + -1, *param_2 == 0)) {
    (**(code **)(param_2[1] + 0x18))(param_2);
  }
  if ((param_3 != (int *)0x0) && (*param_3 = *param_3 + -1, *param_3 == 0)) {
    (**(code **)(param_3[1] + 0x18))(param_3);
  }
  *unaff_FS_OFFSET = unaff_EDI;
  return;
}

