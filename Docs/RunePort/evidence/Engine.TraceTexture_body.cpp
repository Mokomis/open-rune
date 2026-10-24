// Ghidra pseudocode, not buildable original source.

void FUN_103d6420(FFrame *param_1)

{
  int iVar1;
  UClass *pUVar2;
  int iVar3;
  undefined4 *puVar4;
  int in_ECX;
  int unaff_EBP;
  FVector *this;
  undefined4 uStack_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 local_70;
  undefined4 local_6c;
  int local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 local_3c [12];
  undefined1 local_30 [12];
  undefined4 *puStack_24;
  undefined4 *puStack_1c;
  FVector local_c [12];
  
  local_a0 = 0x103d6444;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),local_3c);
  local_a0 = 0x103d6455;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),local_30);
  local_70 = 0;
  *(undefined4 *)GPropAddr_exref = 0;
  local_a0 = 0x103d6474;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&local_70);
  *(undefined4 *)GPropAddr_exref = 0;
  local_a0 = 0x103d64a3;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),local_c);
  if (*(int *)GPropAddr_exref == 0) {
    this = local_c;
  }
  else {
    this = *(FVector **)GPropAddr_exref;
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  local_64 = 0;
  local_60 = 0;
  local_5c = 0;
  local_58 = 0;
  local_54 = 0;
  local_44 = 0xffffffff;
  local_50 = 0;
  local_40 = 0xffffffff;
  local_48 = 0x3f800000;
  uStack_a8 = 4;
  local_6c = 0;
  local_68 = 0;
  local_4c = 0;
  local_a4 = 0;
  local_a0 = 0;
  puVar5 = (undefined4 *)0x0;
  (**(code **)(**(int **)(in_ECX + 0x68) + 0xc0))(&local_6c,0,local_3c,local_30);
  uStack_a8 = 0;
  iVar1 = *(int *)(*(int *)(in_ECX + 0x68) + 0x98);
  local_a4 = 0;
  local_a0 = 0;
  *(undefined4 *)this = 0;
  *(undefined4 *)(this + 4) = 0;
  *(undefined4 *)(this + 8) = 0;
  *puVar5 = 0;
  if (unaff_EBP == 0) {
    *puStack_1c = 0;
    return;
  }
  pUVar2 = *(UClass **)(unaff_EBP + 0x24);
  if (pUVar2 == (UClass *)0x0) {
    *puStack_1c = 0;
    return;
  }
  while (pUVar2 != &ALevelInfo::PrivateStaticClass) {
    pUVar2 = *(UClass **)(pUVar2 + 0x28);
    if (pUVar2 == (UClass *)0x0) {
      *puStack_1c = 0;
      return;
    }
  }
  iVar3 = *(int *)(*(int *)(iVar1 + 0x58) + 0x1c + local_68 * 0x44) * 0x40 + *(int *)(iVar1 + 0x98);
  thunk_FUN_1034ca80(&uStack_a8,&local_54,&local_60,
                     *(int *)(iVar1 + 0x88) + *(int *)(iVar3 + 8) * 0xc,
                     *(int *)(iVar1 + 0x78) + *(int *)(iVar3 + 0xc) * 0xc);
  iVar3 = thunk_FUN_103d5860(iVar1,local_68,uStack_a8,local_a4,local_a0,0);
  if (iVar3 == -1) {
    *puStack_1c = 0;
    return;
  }
  puVar4 = (undefined4 *)(iVar3 * 0x40 + *(int *)(iVar1 + 0x98));
  uVar6 = *puVar4;
  *puVar5 = puVar4[1];
  if ((puVar4[1] & 0x200) != 0) {
    FVector::operator*((FVector *)(*(int *)(iVar1 + 0x78) + puVar4[4] * 0xc),(float)&local_48);
    FVector::operator+=(this,(FVector *)&local_40);
  }
  if ((puVar4[1] & 0x400) != 0) {
    FVector::operator*((FVector *)(*(int *)(iVar1 + 0x78) + puVar4[5] * 0xc),(float)local_3c);
    FVector::operator+=(this,(FVector *)&local_4c);
    *puStack_24 = local_a0;
    return;
  }
  *puStack_1c = uVar6;
  return;
}

