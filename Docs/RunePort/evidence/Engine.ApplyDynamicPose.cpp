// Ghidra pseudocode, not buildable original source.

void FUN_103dfca0(int param_1,int *param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int *in_ECX;
  int iVar5;
  int iVar6;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_1041e180;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  local_8 = 0;
  for (iVar5 = 0; iVar5 < *(int *)(*(int *)(param_1 + 0x268) + 0x58); iVar5 = iVar5 + 1) {
    if ((*(byte *)(iVar5 + 0x300 + param_1) & 0xee) != 0) {
      iVar6 = iVar5 * 0x2c;
      thunk_FUN_103ddec0(*param_2 + iVar6,param_1,iVar5);
      thunk_FUN_103dde40(iVar6 + 0xc + *param_2,param_1,iVar5);
      thunk_FUN_103de0d0(iVar6 + 0x18 + *param_2,param_1,iVar5);
    }
    for (iVar6 = 0; iVar6 < 4; iVar6 = iVar6 + 1) {
      iVar3 = *(int *)(*(int *)(*(int *)(param_1 + 0x268) + 0x90) + 4 + (iVar5 * 0x23 + iVar6) * 4);
      if ((iVar3 != -1) && ((*(byte *)(iVar3 + 0x300 + param_1) & 0x82) != 0)) {
        FVector::Rotation((FVector *)(iVar3 * 0xa0 + 0x60 + *in_ECX));
        FVector::Rotation((FVector *)(iVar3 * 0xa0 + 0x48 + *in_ECX));
        iVar3 = local_30 - local_3c;
        if (0 < local_38) {
          iVar3 = -iVar3;
        }
        iVar2 = *param_2;
        iVar4 = iVar5 * 0x2c;
        piVar1 = (int *)(iVar4 + 0xc + iVar2);
        *piVar1 = *piVar1 + (local_28 - local_34);
        piVar1 = (int *)(iVar4 + 0x10 + iVar2);
        *piVar1 = *piVar1 + (local_2c - local_38);
        piVar1 = (int *)(iVar4 + 0x14 + iVar2);
        *piVar1 = *piVar1 + iVar3;
      }
    }
  }
  ExceptionList = local_10;
  return;
}

