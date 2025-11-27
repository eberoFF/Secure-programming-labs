
/* WARNING: Function: __x86.get_pc_thunk.bx replaced with injection: get_pc_thunk_bx */

undefined4 main(int param_1,int param_2)

{
  int iVar1;
  long lVar2;
  long lVar3;
  undefined4 uVar4;
  
  if (param_1 == 3) {
    iVar1 = validate(param_2);
    if (iVar1 == 0) {
      puts("\nChecking values");
      lVar2 = strtol(*(char **)(param_2 + 8),(char **)0x0,10);
      lVar3 = strtol(*(char **)(param_2 + 4),(char **)0x0,10);
      uVar4 = 0;
      if (lVar3 == lVar2) {
        puts("Valid access.");
        fngrt();
      }
      else {
        fnr();
      }
    }
    else {
      fnr();
      uVar4 = 0;
    }
  }
  else {
    puts("Usage : client <chiffre0> <chiffre1>");
    uVar4 = 1;
  }
  return uVar4;
}

