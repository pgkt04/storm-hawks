
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_006690a0(undefined4 param_1,int *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *unaff_FS_OFFSET;
  int *piStack_20;
  undefined4 uStack_1c;
  int *piStack_14;
  int iStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_00873498;
  iStack_c = *unaff_FS_OFFSET;
  uStack_1c = _DAT_00a14188 ^ (int)register0x00000010 - 0x18U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  piStack_20 = param_2;
  iVar1 = FUN_006dfe20();
  if (iVar1 != 1) {
    piStack_20 = (int *)&UNK_008cb898;
    uVar2 = FUN_00656d60("getRegister",1,1);
    *unaff_FS_OFFSET = iStack_c;
    return uVar2;
  }
  piStack_20 = (int *)0x0;
  uVar2 = FUN_006dfe60(param_2);
  iVar1 = FUN_00657610(uVar2,&piStack_14,"() argument 1");
  if (iVar1 != 0) {
    *unaff_FS_OFFSET = iStack_c;
    return 0;
  }
  piStack_20 = piStack_14;
  piStack_20 = (int *)FUN_00665f70(&iStack_10);
  piStack_20 = (int *)*piStack_20;
  piStack_14 = (int *)&piStack_20;
  uStack_4 = 0;
  if (piStack_20 != (int *)0x0) {
    piStack_20[1] = piStack_20[1] + 1;
  }
  uVar2 = FUN_00662e60();
  uStack_4 = 0xffffffff;
  if (iStack_10 != 0) {
    piStack_20 = (int *)(iStack_10 + 4);
    *piStack_20 = *piStack_20 + -1;
    if (*piStack_20 == 0) {
      (**(code **)(*(int *)(iStack_10 + 8) + 0x18))();
    }
  }
  *unaff_FS_OFFSET = iStack_c;
  return uVar2;
}

