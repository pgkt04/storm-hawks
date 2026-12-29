
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0043f440(undefined4 param_1,int *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *unaff_FS_OFFSET;
  int *piStack_44;
  undefined4 uStack_40;
  int *piStack_34;
  undefined1 *puStack_30;
  undefined1 auStack_2c [28];
  uint uStack_10;
  int iStack_c;
  undefined1 *puStack_8;
  int iStack_4;
  
  iStack_4 = 0xffffffff;
  puStack_8 = &LAB_00832d01;
  iStack_c = *unaff_FS_OFFSET;
  uStack_10 = _DAT_00a14188 ^ (uint)&piStack_34;
  uStack_40 = _DAT_00a14188 ^ (uint)(auStack_2c + -0x10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  piStack_44 = param_2;
  iVar1 = FUN_006dfe20();
  if (iVar1 == 2) {
    piStack_44 = (int *)0x43f490;
    __0__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
    piStack_44 = (int *)0x8a8744;
    iStack_4 = 0;
    uVar2 = FUN_006dfe60(param_2,0,auStack_2c);
    iVar1 = FUN_006583e0(uVar2);
    if (iVar1 == 0) {
      piStack_34 = (int *)0x0;
      piStack_44 = (int *)0x8abf54;
      iStack_4._0_1_ = 1;
      uVar2 = FUN_006dfe60(param_2,1,&piStack_34);
      iVar1 = FUN_00658330(uVar2);
      if (iVar1 == 0) {
        puStack_30 = (undefined1 *)&piStack_44;
        piStack_44 = piStack_34;
        if (piStack_34 != (int *)0x0) {
          *piStack_34 = *piStack_34 + 1;
        }
        FUN_0043f3b0(auStack_2c);
        _DAT_00a163b8 = _DAT_00a163b8 + 1;
        iStack_4 = (uint)iStack_4._1_3_ << 8;
        piStack_44 = (int *)0x43f53e;
        FUN_00531c80();
        iStack_4 = 0xffffffff;
        piStack_44 = (int *)0x43f550;
        __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
        goto LAB_0043f572;
      }
      iStack_4 = (uint)iStack_4._1_3_ << 8;
      piStack_44 = (int *)0x43f4ef;
      FUN_00531c80();
    }
    iStack_4 = 0xffffffff;
    piStack_44 = (int *)0x43f501;
    __1__basic_string_DU__char_traits_D_std__V__allocator_D_2__std__QAE_XZ();
  }
  else {
    piStack_44 = (int *)0x8abf10;
    FUN_00656d60("probe",2,2,"std::string");
  }
LAB_0043f572:
  *unaff_FS_OFFSET = iStack_c;
  FUN_00694b8e();
  return;
}

