// Ghidra pseudocode, not buildable original source.

void FUN_103647c0(FFrame *param_1)

{
  int iVar1;
  float fVar2;
  int iVar3;
  float *pfVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  uint uStack_54;
  FCoords local_44 [12];
  float local_38;
  float local_34;
  float local_30;
  float local_24;
  float local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_10416ae0;
  local_10 = ExceptionList;
  uStack_54 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_54;
  ExceptionList = &local_10;
  local_8 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&local_38);
  local_18 = 0;
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&local_18);
  if (*(int *)GPropAddr_exref == 0) {
    puVar6 = &local_18;
  }
  else {
    puVar6 = *(undefined4 **)GPropAddr_exref;
  }
  local_1c = 0;
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&local_1c);
  fVar2 = local_20;
  if (*(int *)GPropAddr_exref == 0) {
    puVar7 = &local_1c;
  }
  else {
    puVar7 = *(undefined4 **)GPropAddr_exref;
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  if (*(int *)((int)local_20 + 0x8c) != 0) {
    iVar1 = *(int *)((int)local_20 + 0x8c);
    local_20 = *(float *)(iVar1 + 200);
    iVar3 = iVar1 + 0x34;
    local_24 = *(float *)(iVar1 + 0xcc);
    pfVar4 = (float *)FVector::TransformPointBy((FVector *)&local_38,local_44);
    local_30 = pfVar4[2];
    if (local_30 < 1.0 == (local_30 == 1.0)) {
      local_30 = 1.0 / local_30;
      local_38 = local_20 + local_30 * *(float *)(*(int *)((int)fVar2 + 0x8c) + 0xdc) * *pfVar4;
      local_34 = *(float *)(*(int *)((int)fVar2 + 0x8c) + 0xdc) * pfVar4[1] * local_30 + local_24;
      uVar5 = FUN_1040ac80(iVar3);
      *puVar6 = uVar5;
      uVar5 = FUN_1040ac80();
      *puVar7 = uVar5;
      ExceptionList = local_10;
      return;
    }
    *puVar6 = 0xfffffc18;
    *puVar7 = 0xfffffc18;
  }
  ExceptionList = local_10;
  return;
}

