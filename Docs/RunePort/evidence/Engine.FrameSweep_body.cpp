// Ghidra pseudocode, not buildable original source.

void FUN_103d9d20(FFrame *param_1)

{
  AActor *pAVar1;
  USkelModel *pUVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int iVar8;
  int iVar9;
  uint uStack_a0;
  FCoords local_90 [12];
  FVector local_84 [12];
  undefined4 local_78 [3];
  undefined4 local_6c [3];
  FCoords local_60 [8];
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  FCacheItem *local_28;
  DynSkel *local_24;
  undefined4 *local_20;
  undefined4 local_1c;
  AActor *local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_1041db70;
  local_10 = ExceptionList;
  uStack_a0 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_a0;
  ExceptionList = &local_10;
  local_8 = 0;
  local_1c = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&local_1c);
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),local_84);
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),local_6c);
  if (*(int *)GPropAddr_exref == 0) {
    puVar7 = local_6c;
  }
  else {
    puVar7 = *(undefined4 **)GPropAddr_exref;
  }
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),local_78);
  if (*(int *)GPropAddr_exref == 0) {
    puVar6 = local_78;
  }
  else {
    puVar6 = *(undefined4 **)GPropAddr_exref;
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  pAVar1 = *(AActor **)(local_18 + 0x1b8);
  if ((pAVar1 != (AActor *)0x0) &&
     (pUVar2 = *(USkelModel **)(pAVar1 + 0x268), pUVar2 != (USkelModel *)0x0)) {
    local_20 = puVar6;
    if (*(int *)(pAVar1 + 0x27c) == 0) {
      USkelModel::GetSkeleton
                (pUVar2,pAVar1,GMath_exref + 0x18,*(undefined4 *)(pAVar1 + 0x50),local_1c,
                 *(undefined4 *)(pAVar1 + 0x50),local_1c);
    }
    else {
      uVar3 = *(undefined4 *)(*(int *)(pAVar1 + 0x27c) + 0x50);
      USkelModel::GetSkeleton(pUVar2,pAVar1,GMath_exref + 0x18,uVar3,local_1c,uVar3,local_1c);
    }
    local_54 = *puVar7;
    local_50 = puVar7[1];
    local_44 = puVar6[1];
    local_48 = *puVar6;
    local_4c = puVar7[2];
    local_40 = puVar6[2];
    local_24 = USkelModel::LockDSkel(*(USkelModel **)(pAVar1 + 0x268),pAVar1,&local_28);
    local_3c = 0;
    local_38 = 0;
    local_34 = 0;
    iVar9 = (uint)(byte)local_18[0x1bc] * 0xa0 + 0x18 + *(int *)local_24;
    puVar6 = (undefined4 *)FVector::TransformPointBy((FVector *)&local_3c,local_60);
    uVar3 = *puVar6;
    uVar4 = puVar6[1];
    local_58 = puVar6[2];
    iVar8 = (uint)(byte)local_18[0x1bc] * 0xa0 + 0x18 + *(int *)local_24;
    puVar6 = (undefined4 *)FVector::TransformPointBy(local_84,local_90);
    local_3c = *puVar6;
    local_38 = puVar6[1];
    local_34 = puVar6[2];
    USkelModel::UnlockDSkel(*(USkelModel **)(pAVar1 + 0x268),local_28);
    uVar5 = local_3c;
    AActor::eventFrameSwept
              (local_18,local_54,local_50,local_4c,local_48,local_44,local_40,uVar3,uVar4,local_58,
               local_3c,local_38,local_34,iVar8,iVar9);
    *puVar7 = uVar3;
    puVar7[1] = uVar4;
    puVar7[2] = local_58;
    *local_20 = uVar5;
    local_20[1] = local_38;
    local_20[2] = local_34;
  }
  ExceptionList = local_10;
  return;
}

