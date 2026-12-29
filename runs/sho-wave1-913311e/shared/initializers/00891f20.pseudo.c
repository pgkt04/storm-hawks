
undefined4 FUN_00891f20(void)

{
  int *piVar1;
  undefined4 *puStack_4;
  
  puStack_4 = (undefined4 *)0xa574ac;
  FUN_00422a90(&puStack_4,"Comms/Latency Velocity",&DAT_00a0ed20,2,
               "The speed at which the latency changes in seconds per second");
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  FUN_00422a90(&puStack_4,"Comms/Minimum Latency",&DAT_00a0ed24,2,
               "The minimum ideal latency in seconds");
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  FUN_00422a90(&puStack_4,"Comms/Ideal Latency Frames",&DAT_00a0ed28,2,
               "The ideal latency in update frequency (0.0-4.0)");
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  FUN_00422a90(&puStack_4,"Comms/Latency Speed Curve Power_",&DAT_00a0ed2c,2,
               "The power used to scale the latency velocity |latency - idealLatency|^power");
  if (puStack_4 != (undefined4 *)0x0) {
    piVar1 = puStack_4 + 1;
    *piVar1 = *piVar1 + -1;
    if (*piVar1 == 0) {
      (**(code **)*puStack_4)(1);
    }
  }
  return 0xa574ac;
}

