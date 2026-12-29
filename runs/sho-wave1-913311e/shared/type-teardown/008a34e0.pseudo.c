
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_008a34e0(void)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 extraout_ECX;
  int *piVar7;
  int unaff_EDI;
  int *unaff_FS_OFFSET;
  undefined1 auStack_16 [2];
  undefined4 uStack_14;
  undefined4 uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  uint uStack_4;
  
  puStack_8 = &LAB_0088c376;
  iStack_c = *unaff_FS_OFFSET;
  uVar4 = _DAT_00a14188 ^ (uint)(auStack_16 + -0xe);
  *unaff_FS_OFFSET = (int)&iStack_c;
  piVar7 = (int *)*piRam00a70c80;
  uStack_4 = 1;
  if (piVar7 != piRam00a70c80) {
    do {
      iVar5 = (*(code *)**(undefined4 **)piVar7[10])((undefined4 *)piVar7[10],uVar4);
      if (iVar5 != 0) {
        uStack_14 = _DAT_00a70c40;
        uStack_10 = 5;
        uVar6 = FUN_008142b0();
        FUN_0061fac0(&uStack_14,
                     "SoundManager::~SoundManager: Failed to release project \'%s\': %s\n",
                     extraout_ECX,uVar6);
      }
      if (*(char *)((int)piVar7 + 0x2d) == '\0') {
        piVar2 = (int *)piVar7[2];
        if (*(char *)((int)piVar2 + 0x2d) == '\0') {
          cVar1 = *(char *)(*piVar2 + 0x2d);
          piVar7 = piVar2;
          piVar2 = (int *)*piVar2;
          while (cVar1 == '\0') {
            cVar1 = *(char *)(*piVar2 + 0x2d);
            piVar7 = piVar2;
            piVar2 = (int *)*piVar2;
          }
        }
        else {
          cVar1 = *(char *)(piVar7[1] + 0x2d);
          piVar3 = (int *)piVar7[1];
          piVar2 = piVar7;
          while ((piVar7 = piVar3, cVar1 == '\0' && (piVar2 == (int *)piVar7[2]))) {
            cVar1 = *(char *)(piVar7[1] + 0x2d);
            piVar3 = (int *)piVar7[1];
            piVar2 = piVar7;
          }
        }
      }
    } while (piVar7 != piRam00a70c80);
  }
  uStack_4 = uStack_4 & 0xffffff00;
  FUN_008130a0(&uStack_14,*piRam00a70c80,piRam00a70c80);
  __3_YAXPAX_Z(piRam00a70c80);
  piRam00a70c80 = (int *)0x0;
  uRam00a70c84 = 0;
  uStack_10 = 0xffffffff;
  FUN_00812fe0(auStack_16 + -10,*puRam00a70c74,puRam00a70c74);
  __3_YAXPAX_Z(puRam00a70c74);
  puRam00a70c74 = (undefined4 *)0x0;
  uRam00a70c78 = 0;
  *unaff_FS_OFFSET = unaff_EDI;
  return;
}

