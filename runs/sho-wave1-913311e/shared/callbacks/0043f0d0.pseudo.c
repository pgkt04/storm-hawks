
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0043f0d0(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *unaff_FS_OFFSET;
  int ****ppppiStack_4c;
  int ***pppiStack_48;
  int **ppiStack_44;
  int ****ppppiStack_38;
  int ***pppiStack_34;
  undefined1 *puStack_30;
  int ***apppiStack_2c [7];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  puStack_8 = &LAB_00832c89;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&ppppiStack_38;
  ppiStack_44 = (int **)(_DAT_00a14188 ^ (uint)(apppiStack_2c + -5));
  *unaff_FS_OFFSET = (int)&iStack_c;
  pppiStack_48 = (int ***)param_2;
  ppppiStack_4c = (int ****)0x43f10a;
  iVar1 = FUN_006dfe20();
  if (iVar1 == 3) {
    pppiStack_48 = (int ***)0x43f120;
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    pppiStack_48 = (int ***)0x8a8744;
    ppppiStack_4c = apppiStack_2c;
    iStack_4 = 0;
    uVar2 = FUN_006dfe60(param_2,0);
    iVar1 = FUN_006583e0(uVar2);
    if (iVar1 == 0) {
      ppppiStack_38 = (int ****)0x0;
      pppiStack_48 = (int ***)0x8abf54;
      ppppiStack_4c = (int ****)&ppppiStack_38;
      iStack_4._0_1_ = 1;
      uVar2 = FUN_006dfe60(param_2,1);
      iVar1 = FUN_00658330(uVar2);
      if (iVar1 == 0) {
        if (ppppiStack_38 != (int ****)0x0) {
          pppiStack_34 = (int ***)0x0;
          pppiStack_48 = (int ***)0x8abf28;
          ppppiStack_4c = &pppiStack_34;
          iStack_4._0_1_ = 2;
          uVar2 = FUN_006dfe60(param_2,2);
          iVar1 = FUN_00658330(uVar2);
          if (iVar1 == 0) {
            pppiStack_48 = pppiStack_34;
            if (pppiStack_34 != (int ***)0x0) {
              *pppiStack_34 = (int **)((int)*pppiStack_34 + 1);
            }
            puStack_30 = (undefined1 *)&ppppiStack_4c;
            ppppiStack_4c = ppppiStack_38;
            if (ppppiStack_38 != (int ****)0x0) {
              *ppppiStack_38 = (int ***)((int)*ppppiStack_38 + 1);
            }
            FUN_0043f020(apppiStack_2c);
            _DAT_00a163b8 = _DAT_00a163b8 + 1;
            iStack_4._0_1_ = 1;
            pppiStack_48 = (int ***)0x43f268;
            FUN_00531c80();
            iStack_4 = (uint)iStack_4._1_3_ << 8;
            pppiStack_48 = (int ***)0x43f275;
            FUN_00531c80();
            iStack_4 = 0xffffffff;
            pppiStack_48 = (int ***)0x43f287;
            __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
          }
          else {
            iStack_4._0_1_ = 1;
            pppiStack_48 = (int ***)0x43f1f0;
            FUN_00531c80();
            iStack_4 = (uint)iStack_4._1_3_ << 8;
            pppiStack_48 = (int ***)0x43f1fd;
            FUN_00531c80();
            iStack_4 = 0xffffffff;
            pppiStack_48 = (int ***)0x43f20f;
            __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
          }
          goto LAB_0043f2ae;
        }
        pppiStack_48 = (int ***)&UNK_008abdd0;
        ppppiStack_4c = (int ****)0x8abf38;
        FUN_006e15d0(PTR_DAT_00a16b7c);
      }
      iStack_4 = (uint)iStack_4._1_3_ << 8;
      pppiStack_48 = (int ***)0x43f19e;
      FUN_00531c80();
    }
    iStack_4 = 0xffffffff;
    pppiStack_48 = (int ***)0x43f1b0;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
    pppiStack_48 = (int ***)0x8abf10;
    ppppiStack_4c = (int ****)0x8abf10;
    FUN_00656d60("connect",3,3,"std::string");
  }
LAB_0043f2ae:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

