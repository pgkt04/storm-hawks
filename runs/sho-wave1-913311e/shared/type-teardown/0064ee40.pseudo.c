
void FUN_0064ee40(int param_1)

{
  ushort uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  char *pcVar4;
  undefined1 auStack_1c [12];
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined2 uStack_8;
  ushort uStack_6;
  
  if (param_1 == 0) {
    param_1 = 0;
  }
  else {
    param_1 = param_1 + -4;
  }
  if (param_1 == 0) {
    param_1 = 0;
  }
  else {
    param_1 = param_1 + 4;
  }
  puVar2 = (undefined4 *)FUN_0064eb50(auStack_1c,param_1);
  uStack_10 = *puVar2;
  uStack_c = puVar2[1];
  uStack_8 = (undefined2)puVar2[2];
  uStack_6 = (ushort)((uint)puVar2[2] >> 0x10);
  uVar1 = uStack_6 >> 0xd;
  if (uVar1 == 0) {
    pcVar4 = "Cell";
  }
  else if (uVar1 == 1) {
    pcVar4 = "Base";
  }
  else if (uVar1 == 2) {
    pcVar4 = "Client";
  }
  else if (uVar1 == 3) {
    pcVar4 = "BaseViaCell";
  }
  else if (uVar1 == 4) {
    pcVar4 = "ClientViaCell";
  }
  else if (uVar1 == 5) {
    pcVar4 = "CellViaBase";
  }
  else {
    pcVar4 = "ClientViaBase";
    if (uVar1 != 6) {
      pcVar4 = "???";
    }
  }
  uVar3 = FUN_007c5110();
  FUN_006f2070("%s mailbox id: %ld type: %d addr: %s",pcVar4,uStack_10,uStack_6 & 0x1fff,uVar3);
  return;
}

