
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_007d93a0(undefined4 param_1,int param_2)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  int iVar5;
  undefined4 unaff_EBP;
  int *piVar6;
  undefined4 *unaff_ESI;
  int *unaff_FS_OFFSET;
  int iStack_48;
  int *piStack_44;
  undefined1 **ppuStack_40;
  undefined4 uStack_3c;
  int iStack_28;
  undefined1 *puStack_24;
  undefined4 uStack_20;
  int iStack_1c;
  int *piStack_18;
  undefined4 uStack_14;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  iStack_48 = param_2;
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_008846a0;
  iStack_c = *unaff_FS_OFFSET;
  uStack_3c = _DAT_00a14188 ^ (int)register0x00000010 - 0x38U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  ppuStack_40 = (undefined1 **)&iStack_28;
  piStack_44 = (int *)&UNK_008a8a18;
  iVar5 = FUN_006e7c80();
  if ((iVar5 == 0) || (iStack_28 == 0)) {
LAB_007d936c:
    ppuStack_40 = (undefined1 **)0x8cbda0;
    piStack_44 = (int *)PTR_DAT_00a16b7c;
    iStack_48 = 0x7d937d;
    FUN_006e0f80();
    *unaff_FS_OFFSET = iStack_c;
    return 0;
  }
  piStack_44 = *(int **)(iStack_28 + 4);
  if (piStack_44 != (int *)0xa13758) {
    ppuStack_40 = (undefined1 **)0xa13758;
    iStack_48 = 0x7d9215;
    iVar5 = FUN_006d5670();
    if (iVar5 == 0) goto LAB_007d936c;
  }
  ppuStack_40 = &puStack_24;
  piStack_44 = (int *)0x7d922e;
  FUN_0055bca0();
  puStack_8 = (undefined1 *)0x0;
  piStack_44 = (int *)0x7d923b;
  piStack_18 = (int *)FUN_00470670();
  *(undefined1 *)((int)piStack_18 + 0x29) = 1;
  piStack_18[1] = (int)piStack_18;
  *piStack_18 = (int)piStack_18;
  piStack_18[2] = (int)piStack_18;
  uStack_14 = 0;
  piStack_44 = &iStack_1c;
  puStack_24 = (undefined1 *)&iStack_48;
  puStack_8 = (undefined1 *)CONCAT31(puStack_8._1_3_,1);
  iStack_48 = iStack_28;
  piVar3 = &iStack_48;
  if (iStack_28 != 0) {
    FUN_00401ad0();
    piVar3 = (int *)puStack_24;
  }
  puStack_24 = (undefined1 *)piVar3;
  FUN_007d9c60();
  puStack_24 = (undefined1 *)FUN_006dfd20(uStack_14);
  piVar3 = piStack_18;
  iVar5 = 0;
  piStack_44 = (int *)*piStack_18;
  if ((int *)*piStack_18 != piStack_18) {
    do {
      piVar6 = piStack_44;
      if (*(char *)((int)piStack_44 + 0x29) == '\0') {
        piVar6 = (int *)piStack_44[2];
        if (*(char *)((int)piVar6 + 0x29) == '\0') {
          cVar1 = *(char *)(*piVar6 + 0x29);
          piVar2 = (int *)*piVar6;
          while (cVar1 == '\0') {
            cVar1 = *(char *)(*piVar2 + 0x29);
            piVar6 = piVar2;
            piVar2 = (int *)*piVar2;
          }
        }
        else {
          cVar1 = *(char *)(piStack_44[1] + 0x29);
          piVar4 = (int *)piStack_44[1];
          piVar2 = piStack_44;
          while ((piVar6 = piVar4, cVar1 == '\0' && (piVar2 == (int *)piVar6[2]))) {
            cVar1 = *(char *)(piVar6[1] + 0x29);
            piVar4 = (int *)piVar6[1];
            piVar2 = piVar6;
          }
        }
      }
      piStack_44 = piStack_44 + 3;
      iStack_48 = 0x7d92ea;
      iStack_48 = FUN_00656cf0();
      FUN_006dfec0(puStack_24,iVar5);
      iVar5 = iVar5 + 1;
      piStack_44 = piVar6;
    } while (piVar6 != piVar3);
  }
  iStack_48 = *piStack_18;
  puStack_8 = (undefined1 *)((uint)puStack_8 & 0xffffff00);
  piStack_44 = piStack_18;
  FUN_004754e0(&uStack_20);
  __3_YAXPAX_Z(puStack_24);
  puStack_24 = (undefined1 *)0x0;
  uStack_20 = 0;
  uStack_14 = 0xffffffff;
  if ((unaff_ESI != (undefined4 *)0x0) && (iVar5 = FUN_00401ae0(), iVar5 == 1)) {
    (**(code **)*unaff_ESI)(1);
  }
  *unaff_FS_OFFSET = iStack_1c;
  return unaff_EBP;
}

