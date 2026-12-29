
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0053a080(undefined4 param_1,int *param_2)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  int *piStack_20;
  undefined4 uStack_1c;
  int *piStack_14;
  undefined1 *puStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0084e7f8;
  iStack_c = *unaff_FS_OFFSET;
  uStack_1c = _DAT_00a14188 ^ (int)register0x00000010 - 0x18U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  piStack_20 = param_2;
  uVar1 = FUN_006dfe20();
  if (1 < uVar1) {
    piStack_20 = (int *)0x8abf10;
    iVar3 = FUN_00656d60("Tracker",0,1);
    *unaff_FS_OFFSET = iStack_c;
    return iVar3;
  }
  piStack_14 = (int *)0x0;
  uStack_4 = 0;
  if (0 < (int)uVar1) {
    piStack_20 = (int *)0x8a8e90;
    uVar2 = FUN_006dfe60(param_2,0,&piStack_14);
    iVar3 = FUN_00658330(uVar2);
    if (iVar3 != 0) {
      uStack_4 = 0xffffffff;
      piStack_20 = (int *)0x53a0ff;
      FUN_00531c80();
      *unaff_FS_OFFSET = iStack_c;
      return 0;
    }
  }
  puStack_10 = (undefined1 *)&piStack_20;
  piStack_20 = piStack_14;
  if (piStack_14 != (int *)0x0) {
    *piStack_14 = *piStack_14 + 1;
  }
  iVar3 = FUN_00539ff0();
  if (iVar3 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = iVar3 + 4;
  }
  uStack_4 = 0xffffffff;
  if ((piStack_14 != (int *)0x0) && (*piStack_14 = *piStack_14 + -1, *piStack_14 == 0)) {
    piStack_20 = piStack_14;
    (**(code **)(piStack_14[1] + 0x18))();
  }
  *unaff_FS_OFFSET = iStack_c;
  return iVar3;
}

