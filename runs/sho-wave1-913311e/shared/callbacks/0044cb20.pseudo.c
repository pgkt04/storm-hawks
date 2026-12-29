
undefined4 FUN_0044cb20(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  
  puVar2 = (undefined4 *)func_0x00420500();
  uVar4 = *puVar2;
  uVar1 = puVar2[1];
  uVar3 = FUN_006dfd20(2);
  uVar4 = FUN_00711280(uVar4);
  FUN_006dfec0(uVar3,0,uVar4);
  uVar4 = FUN_00711280(uVar1);
  FUN_006dfec0(uVar3,1,uVar4);
  return uVar3;
}

