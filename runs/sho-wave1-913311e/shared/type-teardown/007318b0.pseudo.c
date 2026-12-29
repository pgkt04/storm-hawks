
undefined4 FUN_007318b0(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  uint uVar4;
  int iVar5;
  undefined4 uVar6;
  undefined *puStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  iVar1 = param_1;
  uStack_4 = 0;
  uStack_8 = 0;
  puStack_10 = &UNK_008d59a8;
  uStack_c = 0xffffffff;
  if (*(int *)(param_1 + 8) != 0) {
    piVar3 = (int *)FUN_00730340(param_1);
    if (piVar3 == (int *)0x0) {
      return 0xffffffff;
    }
    *piVar3 = *piVar3 + -1;
    if (*piVar3 == 0) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
  }
  uVar4 = GetVersion();
  uVar2 = param_3;
  uVar6 = param_2;
  if (uVar4 < 0x80000000) {
    iVar5 = FUN_006e7b90(param_2,param_3,&UNK_008db228,0xa26b68,&param_1,&puStack_10,&uStack_c);
    if (iVar5 == 0) {
      FUN_006e1160();
      goto LAB_0073194f;
    }
LAB_007319b5:
    iVar5 = FUN_0072fd50(0,fclose_exref);
    if ((iVar5 != 0) && (iVar5 = FUN_0072ff20(iVar1,uStack_8,puStack_10), iVar5 != 0)) {
      *(undefined4 *)(iVar1 + 0x2c) = 0;
      FUN_00730180(iVar1,uStack_c);
      uVar6 = uStack_4;
      goto LAB_00731a00;
    }
  }
  else {
LAB_0073194f:
    iVar5 = FUN_006e7b90(uVar6,uVar2,"et|si:file",0xa26b68,PTR_DAT_00a2bd68,&uStack_8,&puStack_10,
                         &uStack_c);
    if (iVar5 == 0) {
      return 0xffffffff;
    }
    iVar5 = FUN_006e7b90(uVar6,uVar2,&UNK_008db210,0xa26b68,&param_1,&puStack_10,&uStack_c);
    if (iVar5 != 0) goto LAB_007319b5;
  }
  uVar6 = 0xffffffff;
LAB_00731a00:
  free(uStack_8);
  return uVar6;
}

