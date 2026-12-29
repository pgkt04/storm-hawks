
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall
FUN_0045d700(int param_1,int *param_2,uint param_3,undefined4 param_4,undefined4 *param_5,
            int *param_6)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  char cVar5;
  ushort uVar6;
  undefined4 *puVar7;
  int iVar8;
  undefined4 *puVar9;
  uint uVar10;
  char *unaff_EBX;
  undefined4 **ppuVar11;
  int *unaff_FS_OFFSET;
  undefined4 **ppuStack_c0;
  uint uStack_bc;
  undefined4 *puStack_b8;
  undefined4 uStack_b4;
  undefined4 **ppuStack_a0;
  int *piStack_9c;
  undefined1 *puStack_98;
  int *piStack_94;
  undefined4 *puStack_90;
  uint uStack_8c;
  undefined1 uStack_1c;
  undefined1 uStack_14;
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_008354f0;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&ppuStack_a0;
  uStack_b4 = _DAT_00a14188 ^ (int)register0x00000010 - 0xb0U;
  *unaff_FS_OFFSET = (int)&iStack_c;
  puStack_b8 = (undefined4 *)0x70;
  piStack_94 = param_2;
  uStack_8c = param_3;
  piStack_9c = param_6;
  ppuStack_a0 = (undefined4 **)0x0;
  uStack_bc = 0x45d77b;
  puStack_90 = (undefined4 *)__2_YAPAXI_Z();
  uStack_4 = 1;
  if (puStack_90 == (undefined4 *)0x0) {
    puVar7 = (undefined4 *)0x0;
    ppuVar11 = ppuStack_a0;
  }
  else {
    puStack_b8 = param_5;
    uStack_bc = 0x45d79e;
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z();
    uStack_bc = param_4;
    puStack_8 = (undefined1 *)CONCAT31(puStack_8._1_3_,2);
    unaff_EBX = (char *)0x1;
    ppuStack_c0 = (undefined4 **)0x45d7b9;
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z();
    ppuStack_c0 = (undefined4 **)(*(int *)(param_1 + 0x69c) + 8);
    iStack_c = 3;
    puVar7 = (undefined4 *)FUN_00452910();
    ppuVar11 = (undefined4 **)(int *)0x3;
  }
  puStack_90 = puVar7;
  if (puVar7 != (undefined4 *)0x0) {
    puStack_b8 = (undefined4 *)0x45d7fd;
    FUN_00401ad0();
  }
  uStack_4 = 7;
  if (((uint)ppuVar11 & 2) != 0) {
    ppuVar11 = (undefined4 **)((uint)ppuVar11 & 0xfffffffd);
    puStack_b8 = (undefined4 *)0x45d81e;
    ppuStack_a0 = ppuVar11;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  uStack_4._0_1_ = 8;
  if (((uint)ppuVar11 & 1) != 0) {
    ppuVar11 = (undefined4 **)((uint)ppuVar11 & 0xfffffffe);
    puStack_b8 = (undefined4 *)0x45d83c;
    ppuStack_a0 = ppuVar11;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  uVar1 = *(undefined4 *)(param_1 + 0x6ac);
  uVar2 = *(undefined4 *)(param_1 + 0x6b0);
  uVar3 = *(undefined4 *)(param_1 + 0x6b4);
  puVar7[0x18] = *(undefined4 *)(param_1 + 0x6a8);
  iVar8 = unaff_FS_OFFSET[0xb];
  puVar7[0x19] = uVar1;
  puVar7[0x1a] = uVar2;
  iVar8 = *(int *)(iVar8 + __tls_index * 4);
  puVar7[0x1b] = uVar3;
  *(undefined1 *)(iVar8 + 0x3d) = 1;
  if (*(int *)(param_1 + 0x698) == 0) {
    puStack_b8 = (undefined4 *)0x45d8f7;
    FUN_00455860();
    puStack_b8 = (undefined4 *)0x45d902;
    puStack_b8 = (undefined4 *)
                 _c_str___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QBEPBDXZ();
    uVar4 = uStack_8c;
    uStack_bc = uStack_8c;
    ppuStack_c0 = (undefined4 **)0x8ae26c;
    FUN_00520c80();
    uStack_bc = 0x45d91f;
    puStack_b8 = puVar7 + 3;
    __4__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAEAAV01_ABV01__Z();
    uStack_bc = param_1 + 0xf0;
    ppuStack_c0 = (undefined4 **)0x45d92d;
    FUN_00452dd0();
    if ((short)param_5 == 0) {
      ppuStack_a0 = (undefined4 **)0x4e2d;
    }
    else {
      ppuStack_a0 = (undefined4 **)((uint)param_5 & 0xffff);
    }
    ppuStack_c0 = (undefined4 **)0x3a;
    iVar8 = strchr();
    ppuStack_c0 = (undefined4 **)0x45d966;
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    iStack_c = CONCAT31(iStack_c._1_3_,10);
    if (iVar8 != 0) {
      ppuStack_c0 = (undefined4 **)(iVar8 + 1);
      uVar10 = atoi();
      ppuStack_a0 = (undefined4 **)(uVar10 & 0xffff);
      ppuStack_c0 = (undefined4 **)(iVar8 - uVar4);
      _assign___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAEAAV12_PBDI_Z();
      piStack_94 = (int *)_c_str___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QBEPBDXZ
                                    ();
    }
    ppuStack_c0 = ppuStack_a0;
    uVar6 = htons();
    ppuStack_c0 = &puStack_90;
    puStack_90 = (undefined4 *)0x0;
    uStack_8c = (uint)uVar6;
    iVar8 = FUN_007bfb50();
    if ((iVar8 == 0) && (puStack_90 != (undefined4 *)0x0)) {
      if (((undefined4 **)unaff_EBX == (undefined4 **)0x0) || (*unaff_EBX == '\0')) {
        unaff_EBX = "loginapp.pubkey";
      }
      ppuStack_c0 = (undefined4 **)unaff_EBX;
      __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z();
      uStack_10 = CONCAT31(uStack_10._1_3_,0xc);
      cVar5 = FUN_00455a00();
      uStack_14 = 10;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      iVar8 = __2_YAPAXI_Z();
      if (cVar5 == '\0') {
        uStack_14 = 0xd;
        if (iVar8 == 0) {
          puVar7 = (undefined4 *)0x0;
        }
        else {
          puVar7 = (undefined4 *)FUN_0045d610(param_1);
        }
        *(undefined4 **)unaff_EBX = puVar7;
        if (puVar7 != (undefined4 *)0x0) {
          FUN_00401ad0();
        }
        uStack_14 = 8;
        __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        uStack_14 = 0;
        FUN_0041c0b0();
      }
      else {
        uStack_14 = 0xe;
        if (iVar8 == 0) {
          iVar8 = 0;
        }
        else {
          iVar8 = FUN_0045d610(param_1);
        }
        if (iVar8 != 0) {
          FUN_00401ad0();
        }
        uStack_14 = 0xf;
        FUN_00401ad0();
        FUN_0045be60(&puStack_98);
        *(int *)iVar8 = iVar8;
        if (iVar8 != 0) {
          FUN_00401ad0();
        }
        puStack_b8 = (undefined4 *)((uint)puStack_b8 | 4);
        uStack_1c = 10;
        FUN_0041c0b0();
        uStack_1c = 8;
        __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        uStack_1c = 0;
        FUN_0041c0b0();
      }
    }
    else {
      ppuStack_c0 = (undefined4 **)0x74;
      iVar8 = __2_YAPAXI_Z();
      iStack_c = CONCAT31(iStack_c._1_3_,0xb);
      if (iVar8 == 0) {
        iVar8 = 0;
      }
      else {
        ppuStack_c0 = (undefined4 **)0x3;
        ppuStack_a0 = &ppuStack_c0;
        iVar8 = FUN_0045d610();
      }
      *piStack_9c = iVar8;
      if (iVar8 != 0) {
        ppuStack_c0 = (undefined4 **)0x45db99;
        FUN_00401ad0();
      }
      iStack_c._0_1_ = 8;
      ppuStack_c0 = (undefined4 **)0x45dbb3;
      __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
      iStack_c = (uint)iStack_c._1_3_ << 8;
      ppuStack_c0 = (undefined4 **)0x45dbc2;
      iVar8 = FUN_00401ae0();
      if (iVar8 == 1) {
        puStack_b8 = (undefined4 *)0x1;
        uStack_bc = 0x45dbd1;
        (**(code **)*puVar7)();
      }
    }
  }
  else {
    puStack_b8 = (undefined4 *)0x74;
    uStack_bc = 0x45d886;
    piStack_9c = (int *)__2_YAPAXI_Z();
    uStack_4 = CONCAT31(uStack_4._1_3_,9);
    if (piStack_9c == (int *)0x0) {
      iVar8 = 0;
    }
    else {
      puStack_b8 = (undefined4 *)0x6;
      ppuStack_c0 = (undefined4 **)0x45d8ae;
      uStack_bc = param_1;
      puStack_98 = (undefined1 *)&puStack_b8;
      iVar8 = FUN_0045d610();
    }
    *piStack_94 = iVar8;
    if (iVar8 != 0) {
      puStack_b8 = (undefined4 *)0x45d8c3;
      FUN_00401ad0();
    }
    ppuStack_a0 = (undefined4 **)((uint)ppuVar11 | 4);
    uStack_4._0_1_ = 0;
    puStack_b8 = (undefined4 *)0x45d8d9;
    puVar9 = (undefined4 *)FUN_00401ae0();
    if (puVar9 == (undefined4 *)0x1) {
      uStack_bc = 0x45d8eb;
      puStack_b8 = puVar9;
      (**(code **)*puVar7)();
    }
  }
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

