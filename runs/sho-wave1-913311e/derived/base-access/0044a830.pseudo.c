
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 * __fastcall FUN_0044a830(undefined4 *param_1)

{
  uint uVar1;
  int iVar2;
  int *unaff_FS_OFFSET;
  undefined1 auStackY_a0 [128];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00833ca2;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStackY_a0 + 0x84);
  *unaff_FS_OFFSET = (int)&iStack_c;
  *param_1 = &UNK_008ac308;
  param_1[1] = 0;
  param_1[2] = 0;
  iVar2 = FUN_00663ed0(uVar1);
  param_1[4] = iVar2;
  *(undefined1 *)(iVar2 + 0x15) = 1;
  *(undefined4 *)(param_1[4] + 4) = param_1[4];
  *(undefined4 *)param_1[4] = param_1[4];
  *(undefined4 *)(param_1[4] + 8) = param_1[4];
  param_1[5] = 0;
  uStack_4 = 0;
  iVar2 = FUN_00663ed0();
  param_1[7] = iVar2;
  *(undefined1 *)(iVar2 + 0x15) = 1;
  *(undefined4 *)(param_1[7] + 4) = param_1[7];
  *(undefined4 *)param_1[7] = param_1[7];
  *(undefined4 *)(param_1[7] + 8) = param_1[7];
  param_1[8] = 0;
  uStack_4._0_1_ = 1;
  iVar2 = FUN_004706b0();
  param_1[10] = iVar2;
  *(undefined1 *)(iVar2 + 0x49) = 1;
  *(undefined4 *)(param_1[10] + 4) = param_1[10];
  *(undefined4 *)param_1[10] = param_1[10];
  *(undefined4 *)(param_1[10] + 8) = param_1[10];
  param_1[0xb] = 0;
  uStack_4._0_1_ = 2;
  iVar2 = FUN_006c7420();
  param_1[0xd] = iVar2;
  *(undefined1 *)(iVar2 + 0x21) = 1;
  *(undefined4 *)(param_1[0xd] + 4) = param_1[0xd];
  *(undefined4 *)param_1[0xd] = param_1[0xd];
  *(undefined4 *)(param_1[0xd] + 8) = param_1[0xd];
  param_1[0xe] = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  uStack_4 = CONCAT31(uStack_4._1_3_,5);
  *(undefined1 *)(param_1 + 0x17) = 0;
  iVar2 = FUN_007c92b0();
  param_1[0x1b] = iVar2;
  *(undefined1 *)(iVar2 + 0x11) = 1;
  *(undefined4 *)(param_1[0x1b] + 4) = param_1[0x1b];
  *(undefined4 *)param_1[0x1b] = param_1[0x1b];
  *(undefined4 *)(param_1[0x1b] + 8) = param_1[0x1b];
  param_1[0x1c] = 0;
  *unaff_FS_OFFSET = iStack_c;
  return param_1;
}

