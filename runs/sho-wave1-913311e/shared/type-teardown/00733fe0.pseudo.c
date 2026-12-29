
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00733fe0(int *param_1,int *param_2,int param_3)

{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  bool bVar5;
  int iVar6;
  int *piVar7;
  
  iVar6 = FUN_006deb20(&param_1,&param_2);
  if (iVar6 < 0) {
    return (int *)0x0;
  }
  if (iVar6 < 1) {
    if (((param_1[1] == 0xa27190) || (iVar6 = FUN_006d5670(param_1[1],0xa27190), iVar6 != 0)) &&
       ((param_2[1] == 0xa27190 || (iVar6 = FUN_006d5670(param_2[1],0xa27190), iVar6 != 0)))) {
      dVar1 = *(double *)(param_1 + 2);
      dVar2 = *(double *)(param_1 + 4);
      dVar3 = *(double *)(param_2 + 2);
      dVar4 = *(double *)(param_2 + 4);
      *param_1 = *param_1 + -1;
      if (*param_1 == 0) {
        (**(code **)(param_1[1] + 0x18))(param_1);
      }
      *param_2 = *param_2 + -1;
      if (*param_2 == 0) {
        (**(code **)(param_2[1] + 0x18))(param_2);
      }
      if ((param_3 != 2) && (param_3 != 3)) {
        FUN_006e0f80(PTR_DAT_00a16b7c,"no ordering relation is defined for complex numbers");
        return (int *)0x0;
      }
      if ((dVar1 == dVar3) && (dVar2 == dVar4)) {
        bVar5 = true;
      }
      else {
        bVar5 = false;
      }
      piVar7 = (int *)&DAT_00a191e4;
      if (bVar5 != (param_3 == 2)) {
        piVar7 = (int *)&DAT_00a191d8;
      }
      *piVar7 = *piVar7 + 1;
      return piVar7;
    }
    *param_1 = *param_1 + -1;
    if (*param_1 == 0) {
      (**(code **)(param_1[1] + 0x18))(param_1);
    }
    *param_2 = *param_2 + -1;
    if (*param_2 == 0) {
      (**(code **)(param_2[1] + 0x18))(param_2);
    }
  }
  _DAT_00a16480 = _DAT_00a16480 + 1;
  return (int *)&DAT_00a16480;
}

