
int FUN_007559a0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iStack_c;
  int iStack_8;
  uint uStack_4;
  
  iStack_8 = 0;
  iStack_c = 0;
  uStack_4 = 1;
  iVar1 = FUN_006e5c00("xrange()",param_3);
  if (iVar1 == 0) {
    return 0;
  }
  iVar1 = FUN_006dfe20(param_2);
  if (iVar1 < 2) {
    iVar1 = FUN_006e7c80(param_2,"l;xrange() requires 1-3 int arguments",&iStack_c);
    if (iVar1 == 0) {
      return 0;
    }
  }
  else {
    iVar1 = FUN_006e7c80(param_2,"ll|l;xrange() requires 1-3 int arguments",&iStack_8,&iStack_c,
                         &uStack_4);
    if (iVar1 == 0) {
      return 0;
    }
  }
  if (uStack_4 == 0) {
    FUN_006e0f80(PTR_DAT_00a17e2c,"xrange() arg 3 must not be zero");
    return 0;
  }
  if ((int)uStack_4 < 1) {
    iVar1 = 0;
    if (iStack_8 <= iStack_c) goto LAB_00755a78;
    uVar3 = -uStack_4;
    iVar2 = iStack_c;
    iVar4 = iStack_8;
  }
  else {
    iVar1 = 0;
    uVar3 = uStack_4;
    iVar2 = iStack_8;
    iVar4 = iStack_c;
    if (iStack_c <= iStack_8) goto LAB_00755a78;
  }
  iVar1 = ((iVar4 - iVar2) - 1U) / uVar3 + 1;
LAB_00755a78:
  if (iVar1 < 0) {
    FUN_006e0f80(PTR_DAT_00a18598,"xrange() result has too many items");
  }
  else {
    iVar2 = FUN_006ddd80(0xa35290);
    if (iVar2 != 0) {
      *(int *)(iVar2 + 0x10) = iVar1;
      *(int *)(iVar2 + 8) = iStack_8;
      *(uint *)(iVar2 + 0xc) = uStack_4;
      return iVar2;
    }
  }
  return 0;
}

