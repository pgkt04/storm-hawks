
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int __thiscall FUN_004aa630(int param_1,char *param_2)

{
  undefined1 uVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined *puVar7;
  int *unaff_FS_OFFSET;
  undefined1 uStack00000000;
  undefined1 auStack_42 [22];
  undefined1 auStack_2c [28];
  undefined4 uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  uStack_4 = 0xffffffff;
  puStack_8 = &LAB_0083e57d;
  iStack_c = *unaff_FS_OFFSET;
  uVar3 = _DAT_00a14188 ^ (uint)(auStack_42 + -0x12);
  *unaff_FS_OFFSET = (int)&iStack_c;
  if (*(int *)(param_1 + 8) != 0) {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z(param_2,uVar3);
    puStack_8 = (undefined1 *)0x0;
    iVar4 = FUN_006294e0(auStack_42 + -6);
    iStack_c = -1;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    if (iVar4 != 0) {
      if ((*(byte *)(iVar4 + 0x1c) & 4) == 0) {
        uVar5 = _c_str___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QBEPBDXZ();
        uVar5 = _c_str___basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QBEPBDXZ(uVar5);
        FUN_006e15d0(PTR_DAT_00a16b7c,"%s.%s is not an exposed method",uVar5);
      }
      else {
        iVar6 = __2_YAPAXI_Z(0x14);
        uStack_4 = 1;
        if (iVar6 != 0) {
          uVar1 = *(undefined1 *)(param_1 + 0x10);
          piVar2 = *(int **)(param_1 + 8);
          FUN_0068a970(0xa0efb0,0);
          *(int **)(iVar6 + 8) = piVar2;
          *(int *)(iVar6 + 0xc) = iVar4;
          *(undefined1 *)(iVar6 + 0x10) = uVar1;
          *piVar2 = *piVar2 + 1;
          goto LAB_004aa7a6;
        }
      }
      iVar6 = 0;
      goto LAB_004aa7a6;
    }
  }
  if ((*param_2 == '_') || (*(int *)(param_1 + 8) != 0)) {
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_PBD_Z(param_2,uVar3);
    puStack_8 = (undefined1 *)0x2;
    FUN_0055a070(&uStack00000000,auStack_2c);
    uStack_10 = 0xffffffff;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    if (puStack_8 == (undefined1 *)_DAT_00a57718) {
      iVar6 = FUN_0068b3a0(param_2);
    }
    else {
      iVar6 = (**(code **)((int)puStack_8 + 0x24))();
    }
  }
  else {
    puVar7 = &UNK_008b2b9c;
    if (*(char *)(param_1 + 0x10) != '\0') {
      puVar7 = &UNK_008b2b94;
    }
    FUN_006e15d0(PTR_DAT_00a16b7c,
                 "Entity.%s object cannot be used since its Entity is no longer on this client",
                 puVar7);
    iVar6 = 0;
  }
LAB_004aa7a6:
  *unaff_FS_OFFSET = iStack_c;
  return iVar6;
}

