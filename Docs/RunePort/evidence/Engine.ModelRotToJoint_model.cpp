// Ghidra pseudocode, not buildable original source.

/* public: class FRotator __thiscall USkelModel::ModelRotToJoint(class AActor *,class FRotator
   &,int) */

void __thiscall
USkelModel::ModelRotToJoint(USkelModel *this,AActor *param_1,FRotator *param_2,int param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  FRotator *pFVar3;
  FCoords *pFVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  FOutputDevice *this_00;
  code *pcVar8;
  FCoords *pFVar9;
  int in_stack_00000010;
  uint uStack_1a4;
  FCoords aFStack_194 [48];
  FCoords aFStack_164 [48];
  FCoords aFStack_134 [48];
  FCoords aFStack_104 [48];
  FCoords aFStack_d4 [48];
  FCoords aFStack_a4 [48];
  undefined1 *puStack_74;
  void *pvStack_70;
  undefined1 *puStack_6c;
  undefined4 uStack_68;
  undefined1 auStack_64 [12];
  FCoords aFStack_58 [64];
  USkelModel *pUStack_18;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  
                    /* 0x232e  1444
                       ?ModelRotToJoint@USkelModel@@QAE?AVFRotator@@PAVAActor@@AAV2@H@Z */
  pFVar3 = param_2;
  puStack_6c = &LAB_1041e390;
  pvStack_70 = ExceptionList;
  uStack_1a4 = DAT_1049fd00 ^ (uint)auStack_64;
  puStack_74 = (undefined1 *)&uStack_1a4;
  ExceptionList = &pvStack_70;
  uStack_68 = 0;
  pUStack_18 = this;
  if (DAT_105d9446 == '\0') {
    DAT_105d9448 = LockDSkel(this,(AActor *)param_2,(FCacheItem **)&param_2);
    UnlockDSkel(pUStack_18,(FCacheItem *)param_2);
    *(undefined4 *)param_1 = 0;
    *(undefined4 *)(param_1 + 4) = 0;
    *(undefined4 *)(param_1 + 8) = 0;
  }
  else {
    iVar7 = *(int *)(param_2 + 0x268);
    pcVar8 = GMath_exref + 0x18;
    pFVar4 = aFStack_164;
    puStack_74 = (undefined1 *)&uStack_1a4;
    for (iVar6 = 0xc; iVar6 != 0; iVar6 = iVar6 + -1) {
      *(undefined4 *)pFVar4 = *(undefined4 *)pcVar8;
      pcVar8 = pcVar8 + 4;
      pFVar4 = pFVar4 + 4;
    }
    pFVar4 = FCoords::operator/=(aFStack_164,(FRotator *)(iVar7 + 0x78));
    pFVar9 = aFStack_104;
    for (iVar7 = 0xc; iVar7 != 0; iVar7 = iVar7 + -1) {
      *(undefined4 *)pFVar9 = *(undefined4 *)pFVar4;
      pFVar4 = pFVar4 + 4;
      pFVar9 = pFVar9 + 4;
    }
    pFVar4 = FCoords::operator/=(aFStack_104,pFVar3 + 0xe8);
    pFVar9 = aFStack_a4;
    for (iVar7 = 0xc; iVar7 != 0; iVar7 = iVar7 + -1) {
      *(undefined4 *)pFVar9 = *(undefined4 *)pFVar4;
      pFVar4 = pFVar4 + 4;
      pFVar9 = pFVar9 + 4;
    }
    FCoords::Inverse(aFStack_a4);
    puVar5 = (undefined4 *)(in_stack_00000010 * 0xa0 + 0x18 + *(int *)DAT_105d9448);
    pFVar4 = aFStack_d4;
    for (iVar7 = 0xc; iVar7 != 0; iVar7 = iVar7 + -1) {
      *(undefined4 *)pFVar4 = *puVar5;
      puVar5 = puVar5 + 1;
      pFVar4 = pFVar4 + 4;
    }
    FCoords::Inverse(aFStack_d4);
    iVar7 = param_3;
    FOutputDevice::Logf(this_00,*(wchar_t **)GLog_exref);
    pcVar8 = GMath_exref + 0x18;
    pFVar4 = aFStack_58;
    for (iVar6 = 0xc; iVar6 != 0; iVar6 = iVar6 + -1) {
      *(undefined4 *)pFVar4 = *(undefined4 *)pcVar8;
      pcVar8 = pcVar8 + 4;
      pFVar4 = pFVar4 + 4;
    }
    FCoords::operator*=(aFStack_58,(FRotator *)iVar7);
    FCoords::OrthoRotation(aFStack_58);
    FCoords::OrthoRotation(aFStack_58);
    FCoords::OrthoRotation(aFStack_58);
    FOutputDevice::Logf((FOutputDevice *)GLog_exref,*(wchar_t **)GLog_exref);
    FCoords::operator*=(aFStack_58,aFStack_134);
    param_2 = (FRotator *)FCoords::OrthoRotation(aFStack_58);
    FCoords::OrthoRotation(aFStack_58);
    FCoords::OrthoRotation(aFStack_58);
    FOutputDevice::Logf((FOutputDevice *)param_2,*(wchar_t **)GLog_exref);
    FCoords::operator*=(aFStack_58,aFStack_194);
    puVar5 = (undefined4 *)FCoords::OrthoRotation(aFStack_58);
    uVar1 = *puVar5;
    uVar2 = puVar5[1];
    uStack_8 = puVar5[2];
    uStack_10 = uVar1;
    uStack_c = uVar2;
    FOutputDevice::Logf((FOutputDevice *)GLog_exref,*(wchar_t **)GLog_exref);
    *(undefined4 *)param_1 = uVar1;
    *(undefined4 *)(param_1 + 4) = uVar2;
    *(undefined4 *)(param_1 + 8) = uStack_8;
  }
  ExceptionList = pvStack_70;
  return;
}

