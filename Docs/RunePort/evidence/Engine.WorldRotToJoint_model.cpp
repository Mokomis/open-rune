// Ghidra pseudocode, not buildable original source.

/* public: class FRotator __thiscall USkelModel::WorldRotToJoint(class AActor *,class FRotator
   &,int) */

AActor * __thiscall
USkelModel::WorldRotToJoint(USkelModel *this,AActor *param_1,FRotator *param_2,int param_3)

{
  int iVar1;
  FCoords *pFVar2;
  int *piVar3;
  int iVar4;
  code *pcVar5;
  FCoords *pFVar6;
  int in_stack_00000010;
  uint uStack_e0;
  FCoords aFStack_d0 [48];
  FCoords aFStack_a0 [48];
  undefined1 *puStack_70;
  void *pvStack_6c;
  undefined1 *puStack_68;
  undefined4 uStack_64;
  FCoords aFStack_60 [64];
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_10;
  int iStack_c;
  int iStack_8;
  
                    /* 0x4593  1946
                       ?WorldRotToJoint@USkelModel@@QAE?AVFRotator@@PAVAActor@@AAV2@H@Z */
  puStack_68 = &LAB_1041e360;
  pvStack_6c = ExceptionList;
  uStack_e0 = DAT_1049fd00 ^ (uint)aFStack_60;
  puStack_70 = (undefined1 *)&uStack_e0;
  ExceptionList = &pvStack_6c;
  uStack_64 = 0;
  if (DAT_105d9446 == '\0') {
    DAT_105d9448 = LockDSkel(this,(AActor *)param_2,(FCacheItem **)&param_2);
    pcVar5 = GMath_exref + 0x18;
    pFVar2 = aFStack_60;
    for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
      *(undefined4 *)pFVar2 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pFVar2 = pFVar2 + 4;
    }
    pFVar2 = FCoords::operator*=(aFStack_60,(FRotator *)param_3);
    pFVar6 = aFStack_d0;
    for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
      *(undefined4 *)pFVar6 = *(undefined4 *)pFVar2;
      pFVar2 = pFVar2 + 4;
      pFVar6 = pFVar6 + 4;
    }
    piVar3 = (int *)FCoords::OrthoRotation
                              ((FCoords *)(in_stack_00000010 * 0xa0 + 0x18 + *(int *)DAT_105d9448));
    iStack_10 = *piVar3;
    iStack_c = piVar3[1];
    iStack_8 = piVar3[2];
    FCoords::operator/=(aFStack_d0,(FRotator *)&iStack_10);
    piVar3 = (int *)FCoords::OrthoRotation(aFStack_d0);
    iVar4 = piVar3[2];
    iVar1 = piVar3[1];
    *(int *)param_1 = *piVar3 - iStack_10;
    *(int *)(param_1 + 4) = iVar1 - iStack_c;
    *(int *)(param_1 + 8) = iVar4 - iStack_8;
    UnlockDSkel(this,(FCacheItem *)param_2);
  }
  else {
    pcVar5 = GMath_exref + 0x18;
    pFVar2 = aFStack_60;
    for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
      *(undefined4 *)pFVar2 = *(undefined4 *)pcVar5;
      pcVar5 = pcVar5 + 4;
      pFVar2 = pFVar2 + 4;
    }
    puStack_70 = (undefined1 *)&uStack_e0;
    pFVar2 = FCoords::operator*=(aFStack_60,(FRotator *)param_3);
    pFVar6 = aFStack_a0;
    for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
      *(undefined4 *)pFVar6 = *(undefined4 *)pFVar2;
      pFVar2 = pFVar2 + 4;
      pFVar6 = pFVar6 + 4;
    }
    FCoords::OrthoRotation((FCoords *)(in_stack_00000010 * 0xa0 + 0x18 + *(int *)DAT_105d9448));
    FCoords::operator/=(aFStack_a0,(FRotator *)&iStack_20);
    piVar3 = (int *)FCoords::OrthoRotation(aFStack_a0);
    iVar4 = piVar3[1];
    iVar1 = piVar3[2];
    *(int *)param_1 = *piVar3 - iStack_20;
    *(int *)(param_1 + 4) = iVar4 - iStack_1c;
    *(int *)(param_1 + 8) = iVar1 - iStack_18;
  }
  ExceptionList = pvStack_6c;
  return param_1;
}

