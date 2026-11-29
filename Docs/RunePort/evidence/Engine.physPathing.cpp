// Ghidra pseudocode, not buildable original source.

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: void __thiscall AActor::physPathing(float) */

void __thiscall AActor::physPathing(AActor *this,float param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  UObject *pUVar4;
  float fVar5;
  int *piVar6;
  int *piVar7;
  int iVar8;
  UFunction *pUVar9;
  UClass *pUVar10;
  undefined4 uVar11;
  undefined4 *puVar12;
  int iVar13;
  UObject *pUVar14;
  AActor *pAVar15;
  code *pcVar16;
  float fVar17;
  float fVar18;
  uint uStack_2c0;
  undefined1 auStack_2b0 [48];
  undefined1 auStack_280 [12];
  undefined1 auStack_274 [12];
  undefined1 auStack_268 [12];
  undefined1 auStack_25c [12];
  undefined1 auStack_250 [12];
  undefined1 auStack_244 [12];
  undefined1 auStack_238 [12];
  undefined1 auStack_22c [12];
  undefined1 auStack_220 [12];
  undefined1 auStack_214 [12];
  undefined1 auStack_208 [12];
  undefined1 auStack_1fc [12];
  undefined1 auStack_1f0 [12];
  undefined1 auStack_1e4 [12];
  undefined1 auStack_1d8 [12];
  undefined1 auStack_1cc [12];
  undefined1 auStack_1c0 [12];
  int iStack_1b4;
  int iStack_1a8;
  int iStack_19c;
  int iStack_190;
  int iStack_184;
  int iStack_178;
  int iStack_168;
  int iStack_164;
  int iStack_160;
  UObject *pUStack_154;
  undefined4 uStack_150;
  undefined4 uStack_14c;
  undefined4 uStack_148;
  int iStack_144;
  UObject *pUStack_140;
  UObject *pUStack_13c;
  int iStack_138;
  UObject *pUStack_134;
  int iStack_130;
  int iStack_12c;
  UObject *pUStack_128;
  int iStack_124;
  int iStack_120;
  int iStack_11c;
  int iStack_118;
  float fStack_114;
  float fStack_110;
  float fStack_10c;
  float fStack_104;
  float fStack_100;
  float fStack_fc;
  UObject *pUStack_f8;
  float fStack_f4;
  UObject *pUStack_f0;
  float fStack_ec;
  float fStack_e8;
  float fStack_e4;
  UObject *pUStack_e0;
  float fStack_dc;
  UObject *pUStack_d8;
  AActor *pAStack_d4;
  UObject *pUStack_d0;
  float fStack_cc;
  UObject *pUStack_c8;
  float afStack_c4 [4];
  undefined4 uStack_b4;
  undefined4 uStack_b0;
  float fStack_ac;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  int iStack_94;
  int iStack_90;
  int iStack_8c;
  int iStack_88;
  int iStack_84;
  int iStack_80;
  undefined1 *puStack_7c;
  void *pvStack_78;
  undefined1 *puStack_74;
  undefined4 uStack_70;
  UObject *pUStack_6c;
  float fStack_68;
  UObject *pUStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  UObject *pUStack_14;
  float fStack_10;
  float fStack_c;
  UObject *pUStack_8;
  
                    /* 0x1785  2312  ?physPathing@AActor@@QAEXM@Z */
  puStack_74 = &LAB_1041d510;
  pvStack_78 = ExceptionList;
  uStack_2c0 = DAT_1049fd00 ^ (uint)&pUStack_6c;
  puStack_7c = (undefined1 *)&uStack_2c0;
  ExceptionList = &pvStack_78;
  uStack_70 = 0;
  pAStack_d4 = this;
LAB_103cfcb1:
  if (((*(float *)(this + 0x234) == 0.0) || ((*(uint *)(this + 0x208) & 0x1000) == 0)) ||
     (param_1 <= 0.0)) {
    ExceptionList = pvStack_78;
    return;
  }
  pUVar14 = *(UObject **)(this + 0x74);
  if ((pUVar14 == (UObject *)0x0) ||
     (iVar3 = UObject::IsA(pUVar14,&AInterpolationPoint::PrivateStaticClass), iVar3 == 0)) {
    pUVar14 = (UObject *)0x0;
  }
  fStack_48 = 1.0;
  if ((pUVar14 != (UObject *)0x0) && (*(int *)(pUVar14 + 0x434) != 0)) {
    fStack_48 = *(float *)(*(int *)(pUVar14 + 0x434) + 0x40c) * *(float *)(this + 0x230) +
                *(float *)(pUVar14 + 0x40c) * (1.0 - *(float *)(this + 0x230));
  }
  fStack_10 = *(float *)(*(int *)(pUVar14 + 0x434) + 0x410) * *(float *)(this + 0x230) +
              (1.0 - *(float *)(this + 0x230)) * *(float *)(pUVar14 + 0x410);
  *(float *)(*(int *)(this + 100) + 0x578) = fStack_10;
  for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
      pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
    if (pUVar10 == &APlayerPawn::PrivateStaticClass) goto LAB_103cfda2;
  }
  if (*(int *)(this + 0x38) != 0) {
    for (pUVar10 = *(UClass **)(*(int *)(this + 0x38) + 0x24); pUVar10 != (UClass *)0x0;
        pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
      if (pUVar10 == &APlayerPawn::PrivateStaticClass) goto LAB_103cfda2;
    }
  }
  goto LAB_103cff30;
LAB_103cfda2:
  for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
      pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
    pAVar15 = this;
    if (pUVar10 == &APlayerPawn::PrivateStaticClass) goto LAB_103cfdbe;
  }
  pAVar15 = *(AActor **)(this + 0x38);
LAB_103cfdbe:
  fStack_104 = *(float *)(*(int *)(pUVar14 + 0x434) + 0x41c) * *(float *)(this + 0x230) +
               (1.0 - *(float *)(this + 0x230)) * *(float *)(pUVar14 + 0x41c);
  *(float *)(pAVar15 + 0x8e4) = fStack_104;
  *(float *)(pAVar15 + 0x8b8) = fStack_104;
  *(float *)(pAVar15 + 0x8bc) = fStack_104;
  *(float *)(pAVar15 + 0x8c0) = fStack_104;
  fVar17 = *(float *)(this + 0x230);
  iVar3 = *(int *)(pUVar14 + 0x434);
  fStack_28 = *(float *)(iVar3 + 0x424) * fVar17;
  fVar5 = 1.0 - *(float *)(this + 0x230);
  fStack_3c = *(float *)(pUVar14 + 0x424) * fVar5;
  fStack_2c = fVar5 * *(float *)(pUVar14 + 0x428);
  fStack_ec = fVar5 * *(float *)(pUVar14 + 0x420) + fVar17 * *(float *)(iVar3 + 0x420);
  fStack_e8 = fStack_3c + fStack_28;
  fStack_e4 = fStack_2c + fVar17 * *(float *)(iVar3 + 0x428);
  *(float *)(pAVar15 + 0x8f0) = fStack_ec;
  *(float *)(pAVar15 + 0x8c4) = fStack_ec;
  *(float *)(pAVar15 + 0x8f4) = fStack_e8;
  *(float *)(pAVar15 + 0x8c8) = fStack_e8;
  *(float *)(pAVar15 + 0x8f8) = fStack_e4;
  *(float *)(pAVar15 + 0x8cc) = fStack_e4;
  fStack_100 = fStack_104;
  fStack_fc = fStack_104;
  fStack_30 = fStack_e8;
  fStack_24 = fStack_e4;
  fStack_10 = fStack_ec;
  pUVar4 = UClass::GetDefaultObject(*(UClass **)(pAVar15 + 0x24));
  *(float *)(pAVar15 + 0x550) =
       (*(float *)(*(int *)(pUVar14 + 0x434) + 0x414) * *(float *)(this + 0x230) +
       (1.0 - *(float *)(this + 0x230)) * *(float *)(pUVar14 + 0x414)) * *(float *)(pUVar4 + 0x550);
LAB_103cff30:
  fStack_3c = *(float *)(this + 0x230);
  fStack_48 = *(float *)(this + 0x234) * fStack_48 * param_1 + *(float *)(this + 0x230);
  if (0.0 <= fStack_48) {
    fStack_28 = fStack_48;
    if (1.0 <= fStack_48) {
      fStack_28 = 1.0;
    }
  }
  else {
    fStack_28 = 0.0;
  }
  *(float *)(this + 0x230) = fStack_28;
  if ((pUVar14 == (UObject *)0x0) || (*(int *)(pUVar14 + 0x434) == 0)) goto LAB_103d0b5b;
  if ((*(byte *)(*(int *)(pUVar14 + 0x434) + 0x404) & 1) != 0) {
    fStack_3c = 1.0;
    fStack_48 = 1.01;
    *(undefined4 *)(this + 0x230) = 0x3f800000;
  }
  if ((*(int *)(pUVar14 + 0x430) == 0) ||
     (iVar3 = *(int *)(pUVar14 + 0x434), *(int *)(iVar3 + 0x434) == 0)) {
LAB_103d0966:
    iVar3 = *(int *)(pUVar14 + 0x434);
    fVar5 = 1.0 - *(float *)(this + 0x230);
    fVar17 = *(float *)(this + 0x230);
    fStack_34 = *(float *)(iVar3 + 0xe0) * fVar17;
    fStack_40 = *(float *)(iVar3 + 0xe4) * fVar17;
    fStack_44 = *(float *)(pUVar14 + 0xe4) * fVar5;
    pUStack_f8 = (UObject *)(fVar5 * *(float *)(pUVar14 + 0xdc) + fVar17 * *(float *)(iVar3 + 0xdc))
    ;
    fStack_f4 = *(float *)(pUVar14 + 0xe0) * fVar5 + fStack_34;
    pUStack_f0 = (UObject *)(fStack_44 + fStack_40);
    pUStack_6c = pUStack_f8;
    fStack_68 = fStack_f4;
    pUStack_64 = pUStack_f0;
    pUStack_14 = pUStack_f0;
    fStack_c = fStack_f4;
    pUStack_8 = pUStack_f8;
    pUStack_8 = (UObject *)FUN_1040ac80();
    pUStack_14 = (UObject *)FUN_1040ac80();
    iVar3 = FUN_1040ac80();
    fStack_c = (float)FUN_1040ac80();
    fStack_34 = (float)FUN_1040ac80();
    iVar8 = FUN_1040ac80();
    pUStack_154 = pUStack_8 + (int)fStack_c;
    iVar13 = (int)fStack_34 + (int)pUStack_14;
    iVar3 = iVar3 + iVar8;
  }
  else {
    fStack_114 = *(float *)(pUVar14 + 0xdc) - *(float *)(iVar3 + 0xdc);
    fStack_110 = *(float *)(pUVar14 + 0xe0) - *(float *)(iVar3 + 0xe0);
    fStack_10c = *(float *)(pUVar14 + 0xe4) - *(float *)(iVar3 + 0xe4);
    fStack_2c = fStack_110;
    fStack_24 = fStack_114;
    fStack_10 = fStack_10c;
    fStack_24 = FVector::Size((FVector *)&fStack_114);
    if (fStack_24 <= 16.0) goto LAB_103d0966;
    _vector_constructor_iterator_(afStack_c4 + 3,0xc,5,FRotator_exref);
    iVar3 = *(int *)(pUVar14 + 0x430);
    if (*(int *)(iVar3 + 0x430) == 0) {
      uStack_150 = 0;
      uStack_14c = 0;
      uStack_148 = 0;
      puVar12 = &uStack_150;
    }
    else {
      puVar12 = (undefined4 *)(*(int *)(iVar3 + 0x430) + 0xe8);
    }
    afStack_c4[3] = (float)*puVar12;
    uStack_b4 = puVar12[1];
    uStack_b0 = puVar12[2];
    fStack_ac = (float)*(undefined4 *)(iVar3 + 0xe8);
    uStack_a8 = *(undefined4 *)(iVar3 + 0xec);
    uStack_a4 = *(undefined4 *)(iVar3 + 0xf0);
    uStack_a0 = *(undefined4 *)(pUVar14 + 0xe8);
    iVar3 = *(int *)(pUVar14 + 0x434);
    uStack_9c = *(undefined4 *)(pUVar14 + 0xec);
    uStack_98 = *(undefined4 *)(pUVar14 + 0xf0);
    iStack_94 = *(int *)(iVar3 + 0xe8);
    iStack_90 = *(int *)(iVar3 + 0xec);
    iStack_8c = *(int *)(iVar3 + 0xf0);
    iVar3 = *(int *)(iVar3 + 0x434);
    iStack_88 = *(int *)(iVar3 + 0xe8);
    iStack_84 = *(int *)(iVar3 + 0xec);
    iStack_80 = *(int *)(iVar3 + 0xf0);
    fStack_28 = 1.4013e-45;
    while (fVar17 = fStack_28, (int)fStack_28 < 5) {
      fVar5 = (float)thunk_FUN_103cfbd0(afStack_c4[(int)fStack_28 * 3 + 3],
                                        afStack_c4[(int)fStack_28 * 3]);
      afStack_c4[(int)fVar17 * 3 + 3] = fVar5;
      fVar5 = (float)thunk_FUN_103cfbd0(afStack_c4[(int)fVar17 * 3 + 4],
                                        afStack_c4[(int)fVar17 * 3 + 1]);
      afStack_c4[(int)fVar17 * 3 + 4] = fVar5;
      fVar5 = (float)thunk_FUN_103cfbd0(afStack_c4[(int)fVar17 * 3 + 5],
                                        afStack_c4[(int)fVar17 * 3 + 2]);
      fStack_28 = (float)((int)fStack_28 + 1);
      afStack_c4[(int)fVar17 * 3 + 5] = fVar5;
    }
    fVar17 = *(float *)(this + 0x230);
    fStack_30 = fVar17 * fVar17;
    fStack_28 = fStack_30 * fVar17;
    if (((byte)pUVar14[0x42c] & 1) == 0) {
      iVar3 = *(int *)(pUVar14 + 0x434);
      iVar13 = *(int *)(iVar3 + 0x434);
      fStack_10 = 1.0 - fVar17;
      fStack_10 = fStack_10 * fStack_10 * fStack_10;
      fVar5 = (fStack_28 * 3.0 - fStack_30 * 6.0) + 4.0;
      fStack_30 = (fStack_30 * 3.0 - fStack_28 * 3.0) + fVar17 * 3.0 + 1.0;
      fStack_1c = *(float *)(iVar13 + 0xdc) * fStack_28;
      fStack_18 = *(float *)(iVar13 + 0xe0) * fStack_28;
      fStack_20 = fStack_28 * *(float *)(iVar13 + 0xe4);
      iVar13 = *(int *)(pUVar14 + 0x430);
      fStack_58 = fStack_30 * *(float *)(iVar3 + 0xdc);
      fStack_50 = *(float *)(iVar3 + 0xe0) * fStack_30;
      fStack_4c = fStack_30 * *(float *)(iVar3 + 0xe4);
      fStack_34 = *(float *)(pUVar14 + 0xe0) * fVar5;
      fStack_40 = *(float *)(pUVar14 + 0xe4) * fVar5;
      fStack_44 = fStack_10 * *(float *)(iVar13 + 0xe4);
      pUStack_e0 = (UObject *)
                   ((fStack_10 * *(float *)(iVar13 + 0xdc) + fVar5 * *(float *)(pUVar14 + 0xdc) +
                     fStack_58 + fStack_1c) * 0.16666667);
      fStack_dc = (*(float *)(iVar13 + 0xe0) * fStack_10 + fStack_34 + fStack_50 + fStack_18) *
                  0.16666667;
      pUStack_d8 = (UObject *)((fStack_44 + fStack_40 + fStack_4c + fStack_20) * 0.16666667);
      pUStack_6c = pUStack_e0;
      fStack_68 = fStack_dc;
      pUStack_64 = pUStack_d8;
      pUStack_14 = pUStack_d8;
      fStack_c = fStack_dc;
      pUStack_8 = pUStack_e0;
      piVar6 = (int *)thunk_FUN_103cd910(auStack_1fc,fVar5,&uStack_a0);
      piVar7 = (int *)thunk_FUN_103cd910(auStack_214,fStack_10,afStack_c4 + 6);
      pUStack_8 = (UObject *)(piVar6[2] + piVar7[2]);
      fStack_c = (float)(piVar6[1] + piVar7[1]);
      iStack_178 = *piVar7 + *piVar6;
      piVar6 = (int *)thunk_FUN_103cd910(auStack_22c,fStack_30,&iStack_94);
      pUVar4 = pUStack_8;
      iVar3 = piVar6[2];
      pUStack_8 = (UObject *)(piVar6[1] + (int)fStack_c);
      iStack_19c = *piVar6 + iStack_178;
      piVar6 = (int *)thunk_FUN_103cd910(auStack_244,fStack_28,&iStack_88);
      pUStack_140 = pUStack_8 + piVar6[1];
      iStack_144 = *piVar6 + iStack_19c;
      pUStack_13c = pUVar4 + piVar6[2] + iVar3;
      piVar6 = (int *)FRotator::operator*((FRotator *)&iStack_144,(float)auStack_25c);
      iVar3 = *piVar6;
      iVar13 = piVar6[1];
      pUStack_154 = (UObject *)piVar6[2];
    }
    else {
      iVar3 = *(int *)(pUVar14 + 0x430);
      iVar13 = *(int *)(pUVar14 + 0x434);
      iVar8 = *(int *)(iVar13 + 0x434);
      fStack_38 = *(float *)(iVar13 + 0xdc) * 3.0;
      fStack_24 = *(float *)(iVar13 + 0xe0) * 3.0;
      iVar1 = *(int *)(pUVar14 + 0x430);
      fStack_2c = *(float *)(iVar13 + 0xe4) * 3.0;
      fStack_54 = *(float *)(pUVar14 + 0xe0) * 3.0;
      fStack_5c = *(float *)(pUVar14 + 0xe4) * 3.0;
      fStack_60 = -*(float *)(iVar1 + 0xe4);
      iVar2 = *(int *)(*(int *)(pUVar14 + 0x434) + 0x434);
      fStack_1c = fStack_28 *
                  (((-*(float *)(iVar1 + 0xdc) + *(float *)(pUVar14 + 0xdc) * 3.0) - fStack_38) +
                  *(float *)(iVar2 + 0xdc));
      fStack_18 = (*(float *)(iVar2 + 0xe0) + ((-*(float *)(iVar1 + 0xe0) + fStack_54) - fStack_24))
                  * fStack_28;
      fStack_20 = fStack_28 * (*(float *)(iVar2 + 0xe4) + ((fStack_60 + fStack_5c) - fStack_2c));
      fStack_4c = fStack_1c +
                  (((*(float *)(iVar3 + 0xdc) * 2.0 - *(float *)(pUVar14 + 0xdc) * 5.0) +
                   *(float *)(iVar13 + 0xdc) * 4.0) - *(float *)(iVar8 + 0xdc)) * fStack_30;
      fStack_50 = fStack_18 +
                  (((*(float *)(iVar3 + 0xe0) * 2.0 - *(float *)(pUVar14 + 0xe0) * 5.0) +
                   *(float *)(iVar13 + 0xe0) * 4.0) - *(float *)(iVar8 + 0xe0)) * fStack_30;
      fStack_58 = fStack_20 +
                  fStack_30 *
                  (((*(float *)(iVar3 + 0xe4) * 2.0 - *(float *)(pUVar14 + 0xe4) * 5.0) +
                   *(float *)(iVar13 + 0xe4) * 4.0) - *(float *)(iVar8 + 0xe4));
      fStack_40 = fStack_4c + (-*(float *)(iVar3 + 0xdc) + *(float *)(iVar13 + 0xdc)) * fVar17;
      fStack_44 = fStack_50 + (*(float *)(iVar13 + 0xe0) + -*(float *)(iVar3 + 0xe0)) * fVar17;
      fStack_34 = fStack_58 + (*(float *)(iVar13 + 0xe4) + -*(float *)(iVar3 + 0xe4)) * fVar17;
      pUStack_d0 = (UObject *)((fStack_40 + *(float *)(pUVar14 + 0xdc) * 2.0) * 0.5);
      fStack_cc = (fStack_44 + *(float *)(pUVar14 + 0xe0) * 2.0) * 0.5;
      pUStack_c8 = (UObject *)((fStack_34 + *(float *)(pUVar14 + 0xe4) * 2.0) * 0.5);
      pUStack_6c = pUStack_d0;
      fStack_68 = fStack_cc;
      pUStack_64 = pUStack_c8;
      pUStack_14 = pUStack_d0;
      fStack_10 = fVar17;
      fStack_c = fStack_cc;
      pUStack_8 = pUStack_c8;
      piVar6 = (int *)thunk_FUN_103cd910(auStack_250,0xbf800000,afStack_c4 + 6);
      iStack_118 = piVar6[2] + iStack_8c;
      iStack_11c = piVar6[1] + iStack_90;
      iStack_120 = *piVar6 + iStack_94;
      piVar6 = (int *)thunk_FUN_103cd910(auStack_274,0x40a00000,&uStack_a0);
      piVar7 = (int *)thunk_FUN_103cd910(auStack_1d8,0x40000000,afStack_c4 + 6);
      iVar3 = piVar7[2];
      pUStack_8 = (UObject *)(piVar7[1] - piVar6[1]);
      iStack_184 = *piVar7 - *piVar6;
      iVar13 = piVar6[2];
      piVar6 = (int *)thunk_FUN_103cd910(auStack_238,0x40800000,&iStack_94);
      pUStack_134 = pUStack_8 + (piVar6[1] - iStack_84);
      iStack_138 = (*piVar6 + iStack_184) - iStack_88;
      iStack_130 = (piVar6[2] + (iVar3 - iVar13)) - iStack_80;
      pUVar4 = (UObject *)thunk_FUN_103cd910(auStack_1f0,0x40400000,&uStack_a0);
      pUStack_8 = pUVar4;
      piVar6 = (int *)thunk_FUN_103cd910(auStack_268,0xbf800000,afStack_c4 + 6);
      iVar3 = piVar6[2];
      iVar13 = *(int *)(pUVar4 + 8);
      iVar8 = piVar6[1];
      iVar1 = *(int *)(pUStack_8 + 4);
      iStack_190 = *piVar6 + *(int *)pUStack_8;
      piVar6 = (int *)thunk_FUN_103cd910(auStack_208,0x40400000,&iStack_94);
      iStack_160 = ((iVar3 + iVar13) - piVar6[2]) + iStack_80;
      iStack_168 = (iStack_190 - *piVar6) + iStack_88;
      iStack_164 = iStack_84 + ((iVar8 + iVar1) - piVar6[1]);
      fVar18 = fStack_30;
      piVar6 = (int *)FRotator::operator*((FRotator *)&iStack_138,(float)auStack_1c0);
      fVar5 = fStack_28;
      piVar7 = (int *)FRotator::operator*((FRotator *)&iStack_168,(float)auStack_220);
      pUStack_8 = (UObject *)(piVar7[1] + piVar6[1]);
      iVar3 = piVar7[2];
      iStack_1b4 = *piVar7 + *piVar6;
      iVar13 = piVar6[2];
      fVar17 = fStack_10;
      piVar6 = (int *)FRotator::operator*((FRotator *)&iStack_120,(float)auStack_280);
      pUVar4 = pUStack_8;
      iVar8 = piVar6[2];
      iVar1 = piVar6[1];
      iStack_1a8 = *piVar6 + iStack_1b4;
      piVar6 = (int *)thunk_FUN_103cd910(auStack_1cc,0x40000000,&uStack_a0,fVar17,fVar5,fVar18);
      iStack_124 = piVar6[2] + iVar8 + iVar3 + iVar13;
      pUStack_128 = pUVar4 + piVar6[1] + iVar1;
      iStack_12c = *piVar6 + iStack_1a8;
      piVar6 = (int *)thunk_FUN_103cd910(auStack_1e4,0x3f000000,&iStack_12c);
      iVar3 = *piVar6;
      iVar13 = piVar6[1];
      pUStack_154 = (UObject *)piVar6[2];
      this = pAStack_d4;
    }
  }
  afStack_c4[0] = (float)pUStack_6c - *(float *)(this + 0xdc);
  pUStack_8 = (UObject *)**(int **)(this + 0x68);
  afStack_c4[1] = fStack_68 - *(float *)(this + 0xe0);
  afStack_c4[2] = (float)pUStack_64 - *(float *)(this + 0xe4);
  pUStack_14 = (UObject *)afStack_c4[2];
  fStack_c = afStack_c4[1];
  (**(code **)(pUStack_8 + 0x88))
            (this,afStack_c4[0],afStack_c4[1],afStack_c4[2],iVar3,iVar13,pUStack_154,auStack_2b0,0,0
             ,0,0);
  for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
      pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
    if (pUVar10 == &APawn::PrivateStaticClass) {
      *(undefined4 *)(this + 0x4f8) = *(undefined4 *)(this + 0xe8);
      *(undefined4 *)(this + 0x4fc) = *(undefined4 *)(this + 0xec);
      *(undefined4 *)(this + 0x500) = *(undefined4 *)(this + 0xf0);
      break;
    }
  }
LAB_103d0b5b:
  if ((*(float *)(this + 0x234) <= 0.0) || (fStack_48 <= 1.0)) {
    if ((0.0 <= *(float *)(this + 0x234)) || (0.0 <= fStack_48)) {
      param_1 = 0.0;
    }
    else {
      *(undefined4 *)(this + 0x230) = 0x3f800000;
      param_1 = ((0.0 - fStack_48) / (fStack_3c - fStack_48)) * param_1;
      pcVar16 = FindFunctionChecked_exref;
      if (*(int *)(this + 0x74) != 0) {
        if (pUVar14 != (UObject *)0x0) {
          while( true ) {
            pUVar14 = *(UObject **)(pUVar14 + 0x430);
            *(UObject **)(this + 0x74) = pUVar14;
            if (pUVar14 == (UObject *)0x0) break;
            pUVar10 = *(UClass **)(pUVar14 + 0x24);
            while( true ) {
              if (pUVar10 == (UClass *)0x0) goto LAB_103d0cad;
              if (pUVar10 == &AInterpolationPoint::PrivateStaticClass) break;
              pUVar10 = *(UClass **)(pUVar10 + 0x28);
            }
            if ((pUVar14 == (UObject *)0x0) || (((byte)pUVar14[0x418] & 2) == 0)) break;
          }
        }
LAB_103d0cad:
        pcVar16 = FindFunctionChecked_exref;
        pUVar14 = *(UObject **)(this + 0x74);
        if (pUVar14 != (UObject *)0x0) {
          pUStack_8 = (UObject *)this;
          pUVar9 = UObject::FindFunctionChecked(pUVar14,_ENGINE_InterpolateEnd,0);
          (**(code **)(*(int *)pUVar14 + 0x10))(pUVar9,&pUStack_8,0);
          pUStack_8 = *(UObject **)(this + 0x74);
          pUVar9 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_InterpolateEnd,0);
          (**(code **)(*(int *)this + 0x10))(pUVar9,&pUStack_8,0);
        }
      }
      pUStack_8 = (UObject *)0x0;
      uVar11 = (*pcVar16)(_ENGINE_InterpolateEnd,0);
      (**(code **)(*(int *)this + 0x10))(uVar11,&pUStack_8,0);
    }
  }
  else {
    *(undefined4 *)(this + 0x230) = 0;
    param_1 = param_1 * ((fStack_48 - 1.0) / (fStack_48 - fStack_3c));
    if (*(int *)(this + 0x74) != 0) {
      if (pUVar14 != (UObject *)0x0) {
        while( true ) {
          pUVar14 = *(UObject **)(pUVar14 + 0x434);
          *(UObject **)(this + 0x74) = pUVar14;
          if (pUVar14 == (UObject *)0x0) break;
          pUVar10 = *(UClass **)(pUVar14 + 0x24);
          while( true ) {
            if (pUVar10 == (UClass *)0x0) goto LAB_103d0bd9;
            if (pUVar10 == &AInterpolationPoint::PrivateStaticClass) break;
            pUVar10 = *(UClass **)(pUVar10 + 0x28);
          }
          if ((pUVar14 == (UObject *)0x0) || (((byte)pUVar14[0x418] & 2) == 0)) break;
        }
      }
LAB_103d0bd9:
      pUVar14 = *(UObject **)(this + 0x74);
      if (pUVar14 != (UObject *)0x0) {
        pUStack_8 = (UObject *)this;
        pUVar9 = UObject::FindFunctionChecked(pUVar14,_ENGINE_InterpolateEnd,0);
        (**(code **)(*(int *)pUVar14 + 0x10))(pUVar9,&pUStack_8,0);
        pUStack_8 = *(UObject **)(this + 0x74);
        pUVar9 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_InterpolateEnd,0);
        (**(code **)(*(int *)this + 0x10))(pUVar9,&pUStack_8,0);
      }
    }
  }
  goto LAB_103cfcb1;
}

