// Ghidra pseudocode, not buildable original source.

/* public: class FVector __thiscall USkelModel::WorldToJoint(class AActor *,class FVector &,int) */

AActor * __thiscall
USkelModel::WorldToJoint(USkelModel *this,AActor *param_1,FVector *param_2,int param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  int in_stack_00000010;
  uint uStack_68;
  FCoords aFStack_28 [20];
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x1938  1948  ?WorldToJoint@USkelModel@@QAE?AVFVector@@PAVAActor@@AAV2@H@Z */
  puStack_c = &LAB_1041e300;
  pvStack_10 = ExceptionList;
  uStack_68 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_68;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  if (DAT_105d9446 == '\0') {
    DAT_105d9448 = LockDSkel(this,(AActor *)param_2,(FCacheItem **)&param_2);
    FCoords::Inverse((FCoords *)(in_stack_00000010 * 0xa0 + 0x18 + *(int *)DAT_105d9448));
    puVar3 = (undefined4 *)FVector::TransformVectorBy((FVector *)param_3,aFStack_28);
    uVar1 = puVar3[1];
    uVar2 = puVar3[2];
    *(undefined4 *)param_1 = *puVar3;
    *(undefined4 *)(param_1 + 4) = uVar1;
    *(undefined4 *)(param_1 + 8) = uVar2;
    UnlockDSkel(this,(FCacheItem *)param_2);
  }
  else {
    puStack_14 = (undefined1 *)&uStack_68;
    FCoords::Inverse((FCoords *)(in_stack_00000010 * 0xa0 + 0x18 + *(int *)DAT_105d9448));
    puVar3 = (undefined4 *)FVector::TransformVectorBy((FVector *)param_3,aFStack_28);
    uVar1 = puVar3[1];
    *(undefined4 *)param_1 = *puVar3;
    uVar2 = puVar3[2];
    *(undefined4 *)(param_1 + 4) = uVar1;
    *(undefined4 *)(param_1 + 8) = uVar2;
  }
  ExceptionList = pvStack_10;
  return param_1;
}

