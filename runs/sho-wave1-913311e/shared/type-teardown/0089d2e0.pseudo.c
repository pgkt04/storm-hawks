
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0089d2e0(void)

{
  uint uVar1;
  int *unaff_FS_OFFSET;
  undefined1 auStack_e [2];
  int iStack_c;
  undefined1 *puStack_8;
  undefined4 uStack_4;
  
  puStack_8 = &LAB_0083114b;
  iStack_c = *unaff_FS_OFFSET;
  uVar1 = _DAT_00a14188 ^ (uint)(auStack_e + -10);
  *unaff_FS_OFFSET = (int)&iStack_c;
  puRam00a544f8 = &UNK_008aa5fc;
  uStack_4 = 0;
  FUN_00462560(uVar1);
  uStack_4 = 0xffffffff;
  if (_DAT_00a54504 != 0) {
    FUN_006aa130(_DAT_00a54504,_DAT_00a54508,0xa54500,0xa544f8);
    __3_YAXPAX_Z(_DAT_00a54504);
  }
  _DAT_00a54504 = 0;
  _DAT_00a54508 = 0;
  uRam00a5450c = 0;
  *unaff_FS_OFFSET = iStack_c;
  return;
}

