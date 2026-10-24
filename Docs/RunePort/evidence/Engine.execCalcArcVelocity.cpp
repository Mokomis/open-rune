// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execCalcArcVelocity(struct FFrame &,void * const) */

void __thiscall AActor::execCalcArcVelocity(AActor *this,FFrame *param_1,void *param_2)

{
  float fVar1;
  float fVar2;
  undefined4 *puVar3;
  FCoords *pFVar4;
  float *pfVar5;
  int iVar6;
  code *pcVar7;
  float10 fVar8;
  double dVar9;
  uint uStack_ec;
  FCoords aFStack_dc [48];
  undefined4 auStack_ac [4];
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined1 *puStack_7c;
  void *pvStack_78;
  undefined1 *puStack_74;
  undefined4 uStack_70;
  undefined1 auStack_6c [8];
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  int iStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  int iStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  
                    /* 0x15b9  2125  ?execCalcArcVelocity@AActor@@QAEXAAUFFrame@@QAX@Z */
  puStack_74 = &LAB_1041d800;
  pvStack_78 = ExceptionList;
  uStack_ec = DAT_1049fd00 ^ (uint)auStack_6c;
  puStack_7c = (undefined1 *)&uStack_ec;
  ExceptionList = &pvStack_78;
  uStack_70 = 0;
  iStack_24 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&iStack_24);
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&fStack_58);
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&fStack_64);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  fStack_20 = FVector::Size((FVector *)(*(int *)(this + 0x94) + 0x408));
  fVar1 = (float)iStack_24 * 3.1415927 * 3.0517578e-05;
  fStack_3c = fStack_64 - fStack_58;
  fStack_38 = fStack_60 - fStack_54;
  fStack_34 = fStack_5c - fStack_50;
  fStack_1c = fStack_38;
  fStack_18 = fStack_3c;
  fStack_14 = fStack_38;
  fStack_10 = fStack_34;
  fStack_c = fStack_3c;
  fStack_8 = fStack_34;
  puVar3 = (undefined4 *)FVector::Rotation((FVector *)&fStack_3c);
  iStack_4c = *puVar3;
  fStack_1c = fStack_34;
  uStack_48 = puVar3[1];
  uStack_44 = puVar3[2];
  fStack_34 = 0.0;
  fStack_c = FVector::Size((FVector *)&fStack_3c);
  fStack_8 = fStack_c * fStack_c;
  fStack_20 = fStack_8 * fStack_20;
  dVar9 = appCos((double)fVar1);
  fVar8 = (float10)dVar9 * (float10)dVar9;
  fStack_8 = (float)(fVar8 + fVar8);
  dVar9 = appTan((double)fVar1);
  fVar1 = (float)dVar9 * fStack_c - fStack_1c;
  fVar2 = fStack_20 / (fStack_8 * fVar1);
  if (((fVar2 < 0.0) || (fStack_8 == 0.0)) || (fVar1 == 0.0)) {
    param_1 = (FFrame *)0x0;
  }
  else {
    dVar9 = appSqrt((double)fVar2);
    param_1 = (FFrame *)(float)dVar9;
  }
  iStack_4c = iStack_24;
  pcVar7 = GMath_exref + 0x18;
  pFVar4 = aFStack_dc;
  for (iVar6 = 0xc; iVar6 != 0; iVar6 = iVar6 + -1) {
    *(undefined4 *)pFVar4 = *(undefined4 *)pcVar7;
    pcVar7 = pcVar7 + 4;
    pFVar4 = pFVar4 + 4;
  }
  pFVar4 = FCoords::operator/=(aFStack_dc,(FRotator *)&iStack_4c);
  puVar3 = auStack_ac;
  for (iVar6 = 0xc; iVar6 != 0; iVar6 = iVar6 + -1) {
    *puVar3 = *(undefined4 *)pFVar4;
    pFVar4 = pFVar4 + 4;
    puVar3 = puVar3 + 1;
  }
  uStack_30 = auStack_ac[3];
  uStack_2c = uStack_9c;
  uStack_28 = uStack_98;
  pfVar5 = (float *)FVector::SafeNormal((FVector *)&uStack_30);
  fVar1 = pfVar5[1];
  fVar2 = pfVar5[2];
  *(float *)param_2 = (float)param_1 * *pfVar5;
  *(float *)((int)param_2 + 4) = fVar1 * (float)param_1;
  *(float *)((int)param_2 + 8) = (float)param_1 * fVar2;
  ExceptionList = pvStack_78;
  return;
}

