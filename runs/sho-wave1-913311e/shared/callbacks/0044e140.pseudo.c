
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0044e140(undefined4 param_1,char *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  undefined4 *puVar4;
  int *unaff_FS_OFFSET;
  undefined4 *puStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined4 **ppuStack_18;
  char *pcStack_c;
  undefined4 *puStack_4;
  
  pcStack_c = param_2;
  uVar2 = FUN_006dfe20();
  if (1 < uVar2) {
    pcStack_c = "SpaceID";
    uVar1 = FUN_00656d60();
    return uVar1;
  }
  puVar4 = (undefined4 *)0x0;
  if (0 < (int)uVar2) {
    pcStack_c = (char *)0x0;
    FUN_006dfe60();
    ppuStack_18 = &puStack_4;
    iVar3 = FUN_00657610();
    puVar4 = puStack_4;
    if (iVar3 != 0) {
      return 0;
    }
  }
  puStack_4 = (undefined4 *)0xffffffff;
  pcStack_c = (char *)*unaff_FS_OFFSET;
  uStack_24 = (undefined4 *)(_DAT_00a14188 ^ (int)register0x00000010 - 0x20U);
  *unaff_FS_OFFSET = (int)&pcStack_c;
  if (puVar4 == (undefined4 *)0x0) {
    uStack_28 = 0;
    puStack_4 = (undefined4 *)0x2;
    iVar3 = FUN_005a74f0();
    puStack_2c = (undefined4 *)(iVar3 + 0x1a0);
    FUN_00574e60();
    puStack_4 = (undefined4 *)0xffffffff;
    FUN_00573f30();
  }
  else {
    uStack_28 = 0;
    FUN_00574e60();
    FUN_00574140();
    if (uStack_24 == (undefined4 *)0x0) {
      FUN_006e15d0(PTR_DAT_00a17e2c,"BigWorld.cameraSpaceID: No such space ID %d\n");
      puVar4 = uStack_24;
      if (uStack_24 != (undefined4 *)0x0) {
        iVar3 = FUN_00401ae0();
        if ((iVar3 == 1) && (puVar4 != (undefined4 *)0x0)) {
          (**(code **)*puVar4)();
        }
      }
      *unaff_FS_OFFSET = (int)ppuStack_18;
      return 0;
    }
    if (uStack_24 != (undefined4 *)0x0) {
      FUN_00401ad0();
    }
    iVar3 = FUN_005a74f0();
    FUN_00574e60(iVar3 + 0x1a0);
    FUN_00573f30();
    if (puVar4 != (undefined4 *)0x0) {
      iVar3 = FUN_00401ae0();
      if ((iVar3 == 1) && (puVar4 != (undefined4 *)0x0)) {
        (**(code **)*puVar4)(1);
      }
    }
    puStack_2c = (undefined4 *)0x0;
  }
  FUN_00574e60(&uStack_28);
  FUN_00574230();
  if (puStack_2c == (undefined4 *)0x0) {
    uVar1 = 0;
  }
  else {
    uVar1 = puStack_2c[2];
  }
  uVar1 = FUN_00711280(uVar1);
  if (puStack_2c != (undefined4 *)0x0) {
    iVar3 = FUN_00401ae0();
    if ((iVar3 == 1) && (puStack_2c != (undefined4 *)0x0)) {
      (**(code **)*puStack_2c)(1);
    }
  }
  *unaff_FS_OFFSET = (int)uStack_24;
  return uVar1;
}

