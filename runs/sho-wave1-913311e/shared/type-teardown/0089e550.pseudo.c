
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089e550(void)

{
  char cVar1;
  int *piVar2;
  int *piVar3;
  uint uVar4;
  int *piVar5;
  uint *unaff_FS_OFFSET;
  undefined1 auStack_24 [4];
  uint uStack_10;
  uint uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0083f2a1;
  uStack_c = *unaff_FS_OFFSET;
  uVar4 = _DAT_00a14188 ^ (uint)(auStack_24 + 4);
  *unaff_FS_OFFSET = (uint)&uStack_c;
  _DAT_00a577e0 = &UNK_008b3ad4;
  piVar5 = (int *)*piRam00a57820;
  uStack_4 = 2;
  if (piVar5 != piRam00a57820) {
    do {
      if ((int *)piVar5[3] != (int *)0x0) {
        (**(code **)(*(int *)piVar5[3] + 0x10))(1);
      }
      if (*(char *)((int)piVar5 + 0x11) == '\0') {
        piVar2 = (int *)piVar5[2];
        if (*(char *)((int)piVar2 + 0x11) == '\0') {
          cVar1 = *(char *)(*piVar2 + 0x11);
          piVar5 = piVar2;
          piVar2 = (int *)*piVar2;
          while (cVar1 == '\0') {
            cVar1 = *(char *)(*piVar2 + 0x11);
            piVar5 = piVar2;
            piVar2 = (int *)*piVar2;
          }
        }
        else {
          cVar1 = *(char *)(piVar5[1] + 0x11);
          piVar3 = (int *)piVar5[1];
          piVar2 = piVar5;
          while ((piVar5 = piVar3, cVar1 == '\0' && (piVar2 == (int *)piVar5[2]))) {
            cVar1 = *(char *)(piVar5[1] + 0x11);
            piVar3 = (int *)piVar5[1];
            piVar2 = piVar5;
          }
        }
      }
    } while (piVar5 != piRam00a57820);
  }
  uStack_4 = CONCAT31(uStack_4._1_3_,1);
  FUN_004b0e40(&uStack_10,*piRam00a57820,piRam00a57820);
  __3_YAXPAX_Z(piRam00a57820);
  piRam00a57820 = (int *)0x0;
  uRam00a57824 = 0;
  uStack_10 = uStack_10 & 0xffffff00;
  if (iRam00a57808 != 0) {
    __3_YAXPAX_Z(iRam00a57808);
  }
  iRam00a57808 = 0;
  uRam00a5780c = 0;
  uRam00a57810 = 0;
  FUN_007dd450();
  __3_YAXPAX_Z(uRam00a577fc);
  uRam00a577fc = 0;
  uStack_10 = 0xffffffff;
  FUN_004b0d80(auStack_24 + 8,*puRam00a577ec,puRam00a577ec);
  __3_YAXPAX_Z(puRam00a577ec);
  puRam00a577ec = (undefined4 *)0x0;
  uRam00a577f0 = 0;
  *unaff_FS_OFFSET = uVar4;
  return;
}

