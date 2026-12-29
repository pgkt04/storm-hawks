
int FUN_006fb330(int param_1)

{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  
  puVar1 = *(undefined **)(param_1 + 8);
  if (puVar1 == &DAT_00a163b8) {
    FUN_006e0f80(PTR_DAT_00a18724,"weakly-referenced object no longer exists");
    return 0;
  }
  iVar2 = (**(code **)(*(int *)(puVar1 + 4) + 0x70))(puVar1);
  if (((iVar2 == 0) && (iVar3 = FUN_006e0fc0(), iVar3 != 0)) &&
     (iVar3 = FUN_006e1110(PTR_DAT_00a16d00), iVar3 != 0)) {
    FUN_006e1160();
  }
  return iVar2;
}

