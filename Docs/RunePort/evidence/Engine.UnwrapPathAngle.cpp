// Ghidra pseudocode, not buildable original source.

int FUN_103cfbd0(uint param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = ((int)(param_2 + (param_2 >> 0x1f & 0xffffU)) >> 0x10) * 0x10000 + (param_1 & 0xffff);
  param_2 = iVar1 - param_2;
  iVar2 = param_2;
  if (param_2 < 0) {
    iVar2 = -param_2;
  }
  if (0x8000 < iVar2) {
    iVar1 = iVar1 + ((param_2 < 1) - 1 & 0xfffe0000) + 0x10000;
  }
  return iVar1;
}

