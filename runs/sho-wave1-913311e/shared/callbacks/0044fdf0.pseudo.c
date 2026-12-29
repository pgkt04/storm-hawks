
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0044fdf0(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  undefined4 *puVar8;
  uint *unaff_FS_OFFSET;
  undefined1 auStack_5bc [2];
  undefined1 auStack_5ba [1430];
  undefined4 *puStack_24;
  undefined4 *puStack_20;
  uint uStack_10;
  char *pcStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = param_2;
  puStack_8 = (undefined1 *)0x44fdfa;
  iVar7 = FUN_006dfe20();
  if (iVar7 != 0) {
    uStack_4 = 0;
    puStack_8 = (undefined1 *)0x0;
    pcStack_c = "listVideoModes";
    uStack_10 = 0x44fe14;
    FUN_00656d60();
    return;
  }
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083460b;
  pcStack_c = (char *)*unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)auStack_5bc;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_5bc + -0x10);
  *unaff_FS_OFFSET = (uint)&pcStack_c;
  iVar7 = FUN_005a74f0(uVar1);
  iVar7 = *(int *)(iVar7 + 0x78);
  iVar2 = FUN_005a74f0();
  FUN_0044f650(iVar7 * 0x5a8 + *(int *)(iVar2 + 0x8c));
  puVar8 = puStack_24;
  iVar7 = 0;
  puStack_8 = (undefined1 *)0x0;
  if (puStack_24 == (undefined4 *)0x0) {
    iVar2 = 0;
  }
  else {
    iVar2 = (int)puStack_20 - (int)puStack_24 >> 4;
  }
  uVar3 = FUN_006f2650(iVar2);
  if (puVar8 < puStack_20) {
    do {
      uVar4 = FUN_006dfd20(5);
      uVar5 = thunk_FUN_007050a0(iVar7);
      FUN_006dfec0(uVar4,0,uVar5);
      uVar5 = FUN_00711280(*puVar8);
      FUN_006dfec0(uVar4,1,uVar5);
      uVar5 = FUN_00711280(puVar8[1]);
      FUN_006dfec0(uVar4,2,uVar5);
      switch(puVar8[3]) {
      case 0x15:
      case 0x16:
      case 0x23:
        uVar5 = 0x20;
        break;
      case 0x17:
      case 0x18:
      case 0x19:
        uVar5 = 0x10;
        break;
      default:
        uVar5 = 0;
      }
      uVar6 = thunk_FUN_007050a0(uVar5);
      FUN_006dfec0(uVar4,3,uVar6);
      uVar5 = FUN_006f2070(&UNK_008ac9cc,*puVar8,puVar8[1],uVar5);
      FUN_006dfec0(uVar4,4,uVar5);
      FUN_006f2810(uVar3,iVar7,uVar4);
      puVar8 = puVar8 + 4;
      iVar7 = iVar7 + 1;
    } while (puVar8 < puStack_20);
    puVar8 = puStack_24;
  }
  if (puVar8 != (undefined4 *)0x0) {
    __3_YAXPAX_Z(puVar8);
  }
  *unaff_FS_OFFSET = uStack_10;
  FUN_00694b8e();
  return;
}

