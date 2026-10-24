// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execFrameSweep(struct FFrame &,void * const) */

void __thiscall AActor::execFrameSweep(AActor *this,FFrame *param_1,void *param_2)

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
  FCoords aFStack_90 [12];
  FVector aFStack_84 [12];
  undefined4 auStack_78 [3];
  undefined4 auStack_6c [3];
  FCoords aFStack_60 [8];
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  FCacheItem *pFStack_28;
  DynSkel *pDStack_24;
  undefined4 *puStack_20;
  undefined4 uStack_1c;
  AActor *pAStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x4d8b  2170  ?execFrameSweep@AActor@@QAEXAAUFFrame@@QAX@Z */
  puStack_c = &LAB_1041db70;
  pvStack_10 = ExceptionList;
  uStack_a0 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_a0;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  uStack_1c = 0;
  pAStack_18 = this;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_1c);
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),aFStack_84);
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),auStack_6c);
  if (*(int *)GPropAddr_exref == 0) {
    puVar7 = auStack_6c;
  }
  else {
    puVar7 = *(undefined4 **)GPropAddr_exref;
  }
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),auStack_78);
  if (*(int *)GPropAddr_exref == 0) {
    puVar6 = auStack_78;
  }
  else {
    puVar6 = *(undefined4 **)GPropAddr_exref;
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  pAVar1 = *(AActor **)(pAStack_18 + 0x1b8);
  if ((pAVar1 != (AActor *)0x0) &&
     (pUVar2 = *(USkelModel **)(pAVar1 + 0x268), pUVar2 != (USkelModel *)0x0)) {
    puStack_20 = puVar6;
    if (*(int *)(pAVar1 + 0x27c) == 0) {
      USkelModel::GetSkeleton
                (pUVar2,pAVar1,GMath_exref + 0x18,*(undefined4 *)(pAVar1 + 0x50),uStack_1c,
                 *(undefined4 *)(pAVar1 + 0x50),uStack_1c);
    }
    else {
      uVar3 = *(undefined4 *)(*(int *)(pAVar1 + 0x27c) + 0x50);
      USkelModel::GetSkeleton(pUVar2,pAVar1,GMath_exref + 0x18,uVar3,uStack_1c,uVar3,uStack_1c);
    }
    uStack_54 = *puVar7;
    uStack_50 = puVar7[1];
    uStack_44 = puVar6[1];
    uStack_48 = *puVar6;
    uStack_4c = puVar7[2];
    uStack_40 = puVar6[2];
    pDStack_24 = USkelModel::LockDSkel(*(USkelModel **)(pAVar1 + 0x268),pAVar1,&pFStack_28);
    uStack_3c = 0;
    uStack_38 = 0;
    uStack_34 = 0;
    iVar9 = (uint)(byte)pAStack_18[0x1bc] * 0xa0 + 0x18 + *(int *)pDStack_24;
    puVar6 = (undefined4 *)FVector::TransformPointBy((FVector *)&uStack_3c,aFStack_60);
    uVar3 = *puVar6;
    uVar4 = puVar6[1];
    uStack_58 = puVar6[2];
    iVar8 = (uint)(byte)pAStack_18[0x1bc] * 0xa0 + 0x18 + *(int *)pDStack_24;
    puVar6 = (undefined4 *)FVector::TransformPointBy(aFStack_84,aFStack_90);
    uStack_3c = *puVar6;
    uStack_38 = puVar6[1];
    uStack_34 = puVar6[2];
    USkelModel::UnlockDSkel(*(USkelModel **)(pAVar1 + 0x268),pFStack_28);
    uVar5 = uStack_3c;
    eventFrameSwept(pAStack_18,uStack_54,uStack_50,uStack_4c,uStack_48,uStack_44,uStack_40,uVar3,
                    uVar4,uStack_58,uStack_3c,uStack_38,uStack_34,iVar8,iVar9);
    *puVar7 = uVar3;
    puVar7[1] = uVar4;
    puVar7[2] = uStack_58;
    *puStack_20 = uVar5;
    puStack_20[1] = uStack_38;
    puStack_20[2] = uStack_34;
  }
  ExceptionList = pvStack_10;
  return;
}

