
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_006f9d60(int param_1)

{
  int *piVar1;
  int iVar2;
  char *pcVar3;
  int *piVar4;
  undefined1 auStack_104 [256];
  uint uStack_4;
  
  uStack_4 = _DAT_00a14188 ^ (uint)auStack_104;
  if (*(undefined **)(param_1 + 8) == &DAT_00a163b8) {
    FUN_00724fe0(auStack_104,0x100,"<weakref at %p; dead>",param_1);
    goto LAB_006f9e26;
  }
  piVar4 = (int *)0x0;
  piVar1 = (int *)FUN_006df760(*(undefined **)(param_1 + 8),"__name__");
  if (piVar1 == (int *)0x0) {
    FUN_006e1160();
LAB_006f9dea:
    pcVar3 = "<weakref at %p; to \'%.50s\' at %p>";
  }
  else {
    if ((piVar1[1] != 0xa1b450) && (iVar2 = FUN_006d5670(piVar1[1],0xa1b450), iVar2 == 0))
    goto LAB_006f9dea;
    piVar4 = piVar1 + 5;
    pcVar3 = "<weakref at %p; to \'%.50s\' at %p (%s)>";
    if (piVar4 == (int *)0x0) goto LAB_006f9dea;
  }
  FUN_00724fe0(auStack_104,0x100,pcVar3,param_1,
               *(undefined4 *)(*(int *)(*(int *)(param_1 + 8) + 4) + 0xc),*(int *)(param_1 + 8),
               piVar4);
  if ((piVar1 != (int *)0x0) && (*piVar1 = *piVar1 + -1, *piVar1 == 0)) {
    (**(code **)(piVar1[1] + 0x18))(piVar1);
  }
LAB_006f9e26:
  FUN_006ecac0(auStack_104);
  FUN_00694b8e();
  return;
}

