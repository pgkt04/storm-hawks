
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00694a20(undefined4 param_1,int *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int *unaff_FS_OFFSET;
  int *piStack_48;
  undefined4 uStack_44;
  int *piStack_34;
  undefined1 *puStack_30;
  undefined1 auStack_2c [28];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  puStack_8 = &LAB_008794a1;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&piStack_34;
  uStack_44 = _DAT_00a14188 ^ (uint)(auStack_2c + -0x14);
  *unaff_FS_OFFSET = (int)&iStack_c;
  piStack_48 = param_2;
  iVar1 = FUN_006dfe20();
  if (1 < iVar1 - 1U) {
    piStack_48 = (int *)0x8b2c50;
    FUN_00656d60("ResourceTable",1,2,"std::string");
    goto LAB_00694b6b;
  }
  piStack_48 = (int *)0x694a76;
  __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  piStack_48 = (int *)0x8a8744;
  iStack_4 = 0;
  uVar2 = FUN_006dfe60(param_2,0,auStack_2c);
  iVar3 = FUN_006583e0(uVar2);
  if (iVar3 == 0) {
    piStack_34 = (int *)0x0;
    iStack_4._0_1_ = 1;
    if (1 < iVar1) {
      piStack_48 = (int *)0x8a8ecc;
      uVar2 = FUN_006dfe60(param_2,1,&piStack_34);
      iVar1 = FUN_00658330(uVar2);
      if (iVar1 != 0) {
        iStack_4 = (uint)iStack_4._1_3_ << 8;
        piStack_48 = (int *)0x694ada;
        FUN_00531c80();
        goto LAB_00694ada;
      }
    }
    puStack_30 = (undefined1 *)&piStack_48;
    piStack_48 = piStack_34;
    if (piStack_34 != (int *)0x0) {
      *piStack_34 = *piStack_34 + 1;
    }
    FUN_006947d0(auStack_2c);
    iStack_4 = (uint)iStack_4._1_3_ << 8;
    if ((piStack_34 != (int *)0x0) && (*piStack_34 = *piStack_34 + -1, *piStack_34 == 0)) {
      piStack_48 = piStack_34;
      (**(code **)(piStack_34[1] + 0x18))();
    }
    piStack_34 = (int *)0x0;
    iStack_4 = 0xffffffff;
    piStack_48 = (int *)0x694b4c;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
LAB_00694ada:
    iStack_4 = 0xffffffff;
    piStack_48 = (int *)0x694aec;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
LAB_00694b6b:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

