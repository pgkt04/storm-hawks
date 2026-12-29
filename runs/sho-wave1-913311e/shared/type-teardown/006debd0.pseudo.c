
void FUN_006debd0(void)

{
  int iVar1;
  char *pcStack00000004;
  
  pcStack00000004 = "deallocating None";
  iVar1 = __iob_func("Fatal Python error: %s\n","deallocating None");
  fprintf(iVar1 + 0x40);
  OutputDebugStringA("Fatal Python error: ");
  OutputDebugStringA("deallocating None");
  OutputDebugStringA(&DAT_008a6de8);
                    /* WARNING: Could not recover jumptable at 0x006e8728. Too many branches */
                    /* WARNING: Subroutine does not return */
                    /* WARNING: Treating indirect jump as call */
  abort();
  return;
}

