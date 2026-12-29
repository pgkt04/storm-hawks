
undefined4 FUN_006ea820(uint param_1,undefined4 param_2,uint param_3)

{
  undefined4 *puVar1;
  byte bVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  undefined *puVar9;
  
  iVar8 = param_1;
  if (*(int *)(param_1 + 4) != 0xa1b450) {
    piVar3 = (int *)FUN_006ddf70(param_1);
    if (piVar3 == (int *)0x0) {
      return 0xffffffff;
    }
    uVar4 = FUN_006ea820(piVar3,param_2,param_3);
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
    return uVar4;
  }
  if ((param_3 & 1) != 0) {
    iVar7 = *(int *)(param_1 + 8);
    iVar8 = param_1 + 0x14;
    if (0x7fffffff < iVar7) {
      iVar5 = (iVar7 + 0x80000000U) / 0x7fffc000 + 1;
      iVar7 = iVar7 + iVar5 * -0x7fffc000;
      do {
        fwrite(iVar8,1,0x7fffc000,param_2);
        iVar8 = iVar8 + 0x7fffc000;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    fwrite(iVar8,1,iVar7,param_2);
    return 0;
  }
  puVar1 = (undefined4 *)(param_1 + 8);
  iVar7 = param_1 + 0x14;
  param_1 = 0x27;
  iVar5 = memchr(iVar7,0x27,*puVar1);
  if ((iVar5 != 0) && (iVar7 = memchr(iVar7,0x22,*(undefined4 *)(iVar8 + 8)), iVar7 == 0)) {
    param_1 = 0x22;
  }
  fputc(param_1,param_2);
  iVar7 = 0;
  if (0 < *(int *)(iVar8 + 8)) {
    do {
      bVar2 = *(byte *)(iVar7 + 0x14 + iVar8);
      uVar6 = (uint)(char)bVar2;
      if ((uVar6 == param_1) || (bVar2 == 0x5c)) {
        puVar9 = &UNK_008d4898;
LAB_006ea9ac:
        fprintf(param_2,puVar9,uVar6);
      }
      else if (bVar2 == 9) {
        fprintf(param_2,&UNK_008d48ac);
      }
      else if (bVar2 == 10) {
        fprintf(param_2,&UNK_008d48a8);
      }
      else if (bVar2 == 0xd) {
        fprintf(param_2,&UNK_008d48a4);
      }
      else {
        if (0x5e < (byte)(bVar2 - 0x20)) {
          uVar6 = (uint)bVar2;
          puVar9 = &UNK_008d489c;
          goto LAB_006ea9ac;
        }
        fputc(uVar6,param_2);
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < *(int *)(iVar8 + 8));
  }
  fputc(param_1,param_2);
  return 0;
}

