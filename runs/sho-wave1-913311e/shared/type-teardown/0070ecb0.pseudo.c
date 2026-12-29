
int FUN_0070ecb0(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  bool bVar5;
  
  iVar1 = FUN_007075d0();
  if (iVar1 != 0) {
    FUN_006e0f80(PTR_DAT_00a175e0,"classes are read-only in restricted mode");
    return -1;
  }
  pcVar2 = (char *)FUN_006ecc50(param_2);
  if ((((*pcVar2 == '_') && (pcVar2[1] == '_')) &&
      (iVar1 = FUN_006ecc00(param_2), pcVar2[iVar1 + -1] == '_')) && (pcVar2[iVar1 + -2] == '_')) {
    iVar1 = 9;
    bVar5 = true;
    pcVar3 = pcVar2;
    pcVar4 = "__dict__";
    do {
      if (iVar1 == 0) break;
      iVar1 = iVar1 + -1;
      bVar5 = *pcVar3 == *pcVar4;
      pcVar3 = pcVar3 + 1;
      pcVar4 = pcVar4 + 1;
    } while (bVar5);
    if (bVar5) {
      pcVar3 = (char *)FUN_0070c410();
    }
    else {
      iVar1 = 10;
      bVar5 = true;
      pcVar3 = pcVar2;
      pcVar4 = "__bases__";
      do {
        if (iVar1 == 0) break;
        iVar1 = iVar1 + -1;
        bVar5 = *pcVar3 == *pcVar4;
        pcVar3 = pcVar3 + 1;
        pcVar4 = pcVar4 + 1;
      } while (bVar5);
      if (bVar5) {
        pcVar3 = (char *)FUN_0070ec00(param_1);
      }
      else {
        iVar1 = 9;
        bVar5 = true;
        pcVar3 = pcVar2;
        pcVar4 = "__name__";
        do {
          if (iVar1 == 0) break;
          iVar1 = iVar1 + -1;
          bVar5 = *pcVar3 == *pcVar4;
          pcVar3 = pcVar3 + 1;
          pcVar4 = pcVar4 + 1;
        } while (bVar5);
        if (!bVar5) {
          iVar1 = 0xc;
          bVar5 = true;
          pcVar3 = pcVar2;
          pcVar4 = "__getattr__";
          do {
            if (iVar1 == 0) break;
            iVar1 = iVar1 + -1;
            bVar5 = *pcVar3 == *pcVar4;
            pcVar3 = pcVar3 + 1;
            pcVar4 = pcVar4 + 1;
          } while (bVar5);
          if (!bVar5) {
            iVar1 = 0xc;
            bVar5 = true;
            pcVar3 = pcVar2;
            pcVar4 = "__setattr__";
            do {
              if (iVar1 == 0) break;
              iVar1 = iVar1 + -1;
              bVar5 = *pcVar3 == *pcVar4;
              pcVar3 = pcVar3 + 1;
              pcVar4 = pcVar4 + 1;
            } while (bVar5);
            if (!bVar5) {
              iVar1 = 0xc;
              bVar5 = true;
              pcVar3 = pcVar2;
              pcVar4 = "__delattr__";
              do {
                if (iVar1 == 0) break;
                iVar1 = iVar1 + -1;
                bVar5 = *pcVar3 == *pcVar4;
                pcVar3 = pcVar3 + 1;
                pcVar4 = pcVar4 + 1;
              } while (bVar5);
              if (!bVar5) goto LAB_0070edab;
            }
          }
          FUN_0070c340();
          goto LAB_0070edab;
        }
        pcVar3 = (char *)FUN_0070c470();
      }
    }
    if (pcVar3 != (char *)0x0) {
      if (*pcVar3 == '\0') {
        return 0;
      }
      FUN_006e0f80(PTR_DAT_00a16b7c,pcVar3);
      return -1;
    }
  }
LAB_0070edab:
  if (param_3 != 0) {
    iVar1 = FUN_006fbd90(*(undefined4 *)(param_1 + 0xc),param_2,param_3);
    return iVar1;
  }
  iVar1 = FUN_006fbe60(*(undefined4 *)(param_1 + 0xc),param_2);
  if (iVar1 < 0) {
    FUN_006e15d0(PTR_DAT_00a178f0,"class %.50s has no attribute \'%.400s\'",
                 *(int *)(param_1 + 0x10) + 0x14,pcVar2);
  }
  return iVar1;
}

