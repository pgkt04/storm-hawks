
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_0043e5b0(int *param_1,int param_2,int param_3,int *param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int *piVar3;
  int unaff_EBX;
  uint *unaff_FS_OFFSET;
  undefined4 uStack_88;
  undefined1 auStack_68 [28];
  undefined1 auStack_4c [28];
  undefined1 auStack_30 [12];
  undefined1 uStack_24;
  undefined1 uStack_20;
  uint uStack_10;
  uint uStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_00832a97;
  uStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&uStack_88;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_68 + -0x30);
  *unaff_FS_OFFSET = (uint)&uStack_c;
  uStack_88 = param_3;
  uStack_4 = 0;
  if (((char)param_1[2] == '\0') && (*param_1 != 0)) {
    piVar3 = (int *)param_1[3];
    if (piVar3 != param_4) {
      param_1[3] = (int)param_4;
      if (param_4 != (int *)0x0) {
        *param_4 = *param_4 + 1;
      }
      if ((piVar3 != (int *)0x0) && (*piVar3 = *piVar3 + -1, *piVar3 == 0)) {
        (**(code **)(piVar3[1] + 0x18))(piVar3);
      }
    }
    FUN_0044a970();
    FUN_00449330();
    if (*(int *)(param_2 + 0x14) == 0) {
      *(undefined1 *)(param_1 + 2) = 1;
      uVar2 = __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      uStack_4 = CONCAT31(uStack_4._1_3_,1);
      __4__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAEAAV01_ABV01__Z(uVar2);
      puStack_8 = (undefined1 *)((uint)puStack_8 & 0xffffff00);
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      puStack_8 = (undefined1 *)0xffffffff;
      if ((param_4 != (int *)0x0) && (*param_4 = *param_4 + -1, *param_4 == 0)) {
        (**(code **)(param_4[1] + 0x18))(param_4);
      }
    }
    else {
      __4__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAEAAV01_ABV01__Z(param_2);
      __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      puStack_8._0_1_ = 2;
      __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      puStack_8._0_1_ = 3;
      __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      puStack_8 = (undefined1 *)CONCAT31(puStack_8._1_3_,4);
      uStack_88 = 0x3c;
      if (unaff_EBX != 0) {
        piVar3 = (int *)FUN_006df760(unaff_EBX,"username");
        if (piVar3 == (int *)0x0) {
          FUN_006e1160();
        }
        else {
          FUN_006583e0(piVar3,auStack_4c,&DAT_008a698f);
          *piVar3 = *piVar3 + -1;
          if (*piVar3 == 0) {
            (**(code **)(piVar3[1] + 0x18))(piVar3);
          }
        }
        piVar3 = (int *)FUN_006df760(unaff_EBX,"password");
        if (piVar3 == (int *)0x0) {
          FUN_006e1160();
        }
        else {
          FUN_006583e0(piVar3,auStack_30,&DAT_008a698f);
          *piVar3 = *piVar3 + -1;
          if (*piVar3 == 0) {
            (**(code **)(piVar3[1] + 0x18))(piVar3);
          }
        }
        piVar3 = (int *)FUN_006df760(unaff_EBX,"publicKeyPath");
        if (piVar3 == (int *)0x0) {
          FUN_006e1160();
        }
        else {
          FUN_006583e0(piVar3,auStack_68,&DAT_008a698f);
          *piVar3 = *piVar3 + -1;
          if (*piVar3 == 0) {
            (**(code **)(piVar3[1] + 0x18))(piVar3);
          }
        }
        piVar3 = (int *)FUN_006df760(unaff_EBX,"inactivityTimeout");
        if (piVar3 == (int *)0x0) {
          FUN_006e1160();
        }
        else {
          FUN_006574a0(piVar3,&uStack_88,&DAT_008a698f);
          *piVar3 = *piVar3 + -1;
          if (*piVar3 == 0) {
            (**(code **)(piVar3[1] + 0x18))(piVar3);
          }
        }
      }
      *(float *)(*param_1 + 0x6a4) = (float)uStack_88;
      uVar2 = _c_str___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QBEPBDXZ(0);
      uVar2 = _c_str___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QBEPBDXZ(uVar2);
      uVar2 = _c_str___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QBEPBDXZ(uVar2);
      uVar2 = _c_str___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QBEPBDXZ(uVar2);
      uVar2 = FUN_0045d700(auStack_68 + -0x24,uVar2);
      uStack_20 = 5;
      FUN_005cf0c0(uVar2);
      uStack_24 = 4;
      FUN_0041c0b0();
      *(undefined1 *)(param_1 + 2) = 1;
      param_1[4] = -1;
      uStack_24 = 3;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      uStack_24 = 2;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      uStack_24 = 0;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      puStack_8 = (undefined1 *)0xffffffff;
      if ((param_4 != (int *)0x0) && (*param_4 = *param_4 + -1, *param_4 == 0)) {
        (**(code **)(param_4[1] + 0x18))(param_4);
      }
    }
  }
  else {
    if (param_4 != (int *)0x0) {
      *param_4 = *param_4 + 1;
    }
    uVar2 = FUN_006ea200(&UNK_008ab898,0,0,uVar1);
    piVar3 = (int *)FUN_00657140(param_4,uVar2,"ConnectionControl::connect: ",1,1);
    if ((piVar3 != (int *)0x0) && (*piVar3 = *piVar3 + -1, *piVar3 == 0)) {
      (**(code **)(piVar3[1] + 0x18))(piVar3);
    }
    puStack_8 = (undefined1 *)0xffffffff;
    if ((param_4 != (int *)0x0) && (*param_4 = *param_4 + -1, *param_4 == 0)) {
      (**(code **)(param_4[1] + 0x18))(param_4);
    }
  }
  *unaff_FS_OFFSET = uStack_10;
  FUN_00694b8e();
  return;
}

