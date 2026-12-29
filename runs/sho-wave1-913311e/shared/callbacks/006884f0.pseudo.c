
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_006884f0(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  int *unaff_FS_OFFSET;
  int iStack_20;
  char *pcStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = param_2;
  puStack_8 = (undefined1 *)0x6884fa;
  iVar8 = FUN_006dfe20();
  if (iVar8 != 0) {
    uStack_4 = 0;
    puStack_8 = (undefined1 *)0x0;
    pcStack_c = "getMaterialKinds";
    uVar4 = FUN_00656d60();
    return uVar4;
  }
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0087762b;
  pcStack_c = (char *)*unaff_FS_OFFSET;
  *unaff_FS_OFFSET = (int)&pcStack_c;
  iVar8 = FUN_0060dc80();
  uVar4 = FUN_006f2650();
  piVar9 = (int *)**(int **)(iVar8 + 0x2c);
  iStack_20 = 0;
  if (piVar9 == *(int **)(iVar8 + 0x2c)) {
    *unaff_FS_OFFSET = (int)pcStack_c;
    return uVar4;
  }
  do {
    uVar5 = FUN_006dfd20();
    uVar6 = FUN_007050a0();
    FUN_006dfec0(uVar5,0,uVar6);
    iVar7 = __2_YAPAXI_Z(0xc);
    uStack_4 = 0;
    if (iVar7 != 0) {
      if (piVar9[4] != 0) {
        FUN_00401ad0();
      }
      FUN_00680400();
    }
    uStack_4 = 0xffffffff;
    FUN_006dfec0(uVar5);
    FUN_006f2810(uVar4,iStack_20,uVar5);
    iStack_20 = iStack_20 + 1;
    if (*(char *)((int)piVar9 + 0x15) == '\0') {
      piVar2 = (int *)piVar9[2];
      if (*(char *)((int)piVar2 + 0x15) == '\0') {
        cVar1 = *(char *)(*piVar2 + 0x15);
        piVar9 = piVar2;
        piVar2 = (int *)*piVar2;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*piVar2 + 0x15);
          piVar9 = piVar2;
          piVar2 = (int *)*piVar2;
        }
      }
      else {
        cVar1 = *(char *)(piVar9[1] + 0x15);
        piVar3 = (int *)piVar9[1];
        piVar2 = piVar9;
        while ((piVar9 = piVar3, cVar1 == '\0' && (piVar2 == (int *)piVar9[2]))) {
          cVar1 = *(char *)(piVar9[1] + 0x15);
          piVar3 = (int *)piVar9[1];
          piVar2 = piVar9;
        }
      }
    }
  } while (piVar9 != *(int **)(iVar8 + 0x2c));
  *unaff_FS_OFFSET = (int)pcStack_c;
  return uVar4;
}

