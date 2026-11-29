// Ghidra pseudocode, not buildable original source.

void FUN_103dde40(undefined4 *param_1,int param_2,int param_3)

{
  byte bVar1;
  int in_ECX;
  
  bVar1 = *(byte *)(param_2 + 0x300 + param_3);
  if ((bVar1 & 0x40) != 0) {
    *param_1 = *(undefined4 *)(in_ECX + 0x70);
    param_1[1] = *(undefined4 *)(in_ECX + 0x74);
    param_1[2] = *(undefined4 *)(in_ECX + 0x78);
    return;
  }
  if (((bVar1 & 0x82) == 0) && ((bVar1 & 4) != 0)) {
    *(undefined4 *)(in_ECX + 0x88) = *param_1;
    *(undefined4 *)(in_ECX + 0x8c) = param_1[1];
    *(undefined4 *)(in_ECX + 0x90) = param_1[2];
    *param_1 = *(undefined4 *)(in_ECX + 0x70);
    param_1[1] = *(undefined4 *)(in_ECX + 0x74);
    param_1[2] = *(undefined4 *)(in_ECX + 0x78);
  }
  return;
}

