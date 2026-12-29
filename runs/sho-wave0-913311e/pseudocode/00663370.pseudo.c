
void __thiscall FUN_00663370(int param_1,float *param_2)

{
  float *pfVar1;
  float fVar2;
  float *pfVar3;
  float unaff_ESI;
  float unaff_EDI;
  bool bVar4;
  float10 fVar5;
  float fStack_10;
  float afStack_c [3];
  
  if ((*(int **)(param_1 + 0x10) != (int *)0x0) && (*(int *)(param_1 + 0x14) != 0)) {
    (**(code **)(**(int **)(param_1 + 0x10) + 0x10))(param_2);
    (**(code **)(**(int **)(param_1 + 0x14) + 0x10))(afStack_c + -2);
    switch(*(undefined4 *)(param_1 + 0xc)) {
    case 0:
      *param_2 = *param_2 * unaff_ESI;
      param_2[1] = param_2[1] * unaff_EDI;
      param_2[2] = param_2[2] * fStack_10;
      param_2[3] = param_2[3] * afStack_c[0];
      return;
    case 1:
      *param_2 = *param_2 / unaff_ESI;
      param_2[1] = param_2[1] / unaff_EDI;
      param_2[2] = param_2[2] / fStack_10;
      param_2[3] = param_2[3] / afStack_c[0];
      return;
    case 2:
      *param_2 = *param_2 + unaff_ESI;
      param_2[1] = param_2[1] + unaff_EDI;
      param_2[2] = param_2[2] + fStack_10;
      param_2[3] = param_2[3] + afStack_c[0];
      return;
    case 3:
      *param_2 = *param_2 - unaff_ESI;
      param_2[1] = param_2[1] - unaff_EDI;
      param_2[2] = param_2[2] - fStack_10;
      param_2[3] = param_2[3] - afStack_c[0];
      return;
    case 4:
      fVar5 = (float10)FUN_006027a0(afStack_c + -3);
      *param_2 = (float)fVar5;
      param_2[1] = (float)fVar5;
      param_2[2] = (float)fVar5;
      param_2[3] = (float)fVar5;
      return;
    case 5:
      pfVar3 = afStack_c + -3;
      if (*param_2 <= unaff_ESI) {
        pfVar3 = param_2;
      }
      pfVar1 = param_2 + 1;
      *param_2 = *pfVar3;
      pfVar3 = afStack_c + -2;
      if (*pfVar1 <= unaff_EDI) {
        pfVar3 = pfVar1;
      }
      *pfVar1 = *pfVar3;
      pfVar3 = &fStack_10;
      if (param_2[2] <= fStack_10) {
        pfVar3 = param_2 + 2;
      }
      param_2[2] = *pfVar3;
      fVar2 = param_2[3];
      bVar4 = fVar2 < afStack_c[0];
      break;
    case 6:
      pfVar3 = afStack_c + -3;
      if (unaff_ESI < *param_2 || unaff_ESI == *param_2) {
        pfVar3 = param_2;
      }
      pfVar1 = param_2 + 1;
      *param_2 = *pfVar3;
      pfVar3 = afStack_c + -2;
      if (unaff_EDI < *pfVar1 || unaff_EDI == *pfVar1) {
        pfVar3 = pfVar1;
      }
      *pfVar1 = *pfVar3;
      pfVar3 = &fStack_10;
      if (fStack_10 < param_2[2] || fStack_10 == param_2[2]) {
        pfVar3 = param_2 + 2;
      }
      param_2[2] = *pfVar3;
      fVar2 = param_2[3];
      bVar4 = afStack_c[0] < param_2[3];
      break;
    default:
      goto LAB_006635a6;
    }
    pfVar3 = afStack_c;
    if (bVar4 || afStack_c[0] == fVar2) {
      pfVar3 = param_2 + 3;
    }
    param_2[3] = *pfVar3;
  }
LAB_006635a6:
  return;
}

