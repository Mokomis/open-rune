// Ghidra pseudocode, not buildable original source.

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: void __thiscall AActor::physFalling(float,int) */

void __thiscall AActor::physFalling(AActor *this,float param_1,int param_2)

{
  byte bVar1;
  bool bVar2;
  float fVar3;
  FVector **ppFVar4;
  APawn *pAVar5;
  UFunction *pUVar6;
  float *pfVar7;
  undefined4 *puVar8;
  UClass *pUVar9;
  int iVar10;
  float10 fVar11;
  float fVar12;
  FVector *pFVar13;
  float fVar14;
  FVector *pFVar15;
  FVector *pFStack_1f4;
  undefined1 auStack_1e4 [12];
  FVector aFStack_1d8 [12];
  undefined1 auStack_1cc [12];
  undefined1 auStack_1c0 [12];
  undefined1 auStack_1b4 [16];
  undefined4 uStack_1a4;
  int iStack_1a0;
  undefined4 uStack_19c;
  undefined4 uStack_198;
  undefined4 uStack_194;
  undefined4 uStack_190;
  undefined4 uStack_18c;
  undefined4 uStack_188;
  undefined4 uStack_184;
  undefined4 uStack_180;
  undefined4 uStack_17c;
  undefined4 uStack_178;
  float fStack_174;
  float fStack_170;
  float fStack_16c;
  FVector aFStack_168 [12];
  float fStack_15c;
  float fStack_158;
  float fStack_154;
  float fStack_150;
  float fStack_14c;
  float fStack_148;
  float fStack_144;
  float fStack_140;
  float fStack_13c;
  float fStack_134;
  float fStack_130;
  float fStack_12c;
  float fStack_128;
  float fStack_124;
  float fStack_120;
  float fStack_11c;
  float fStack_118;
  float fStack_114;
  float fStack_110;
  float fStack_10c;
  float fStack_108;
  float fStack_104;
  float fStack_100;
  float fStack_fc;
  float fStack_f8;
  float fStack_f4;
  float fStack_f0;
  float fStack_ec;
  float fStack_e8;
  float fStack_e4;
  float fStack_e0;
  float fStack_dc;
  float fStack_d8;
  float fStack_d4;
  float fStack_d0;
  float fStack_cc;
  float fStack_c8;
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  undefined4 uStack_94;
  int iStack_90;
  undefined4 uStack_8c;
  undefined4 uStack_88;
  undefined4 uStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  undefined4 uStack_74;
  float fStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined1 *puStack_64;
  void *pvStack_60;
  undefined1 *puStack_5c;
  undefined4 uStack_58;
  float fStack_54;
  float fStack_50;
  undefined4 uStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  APawn *pAStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  undefined8 uStack_14;
  float fStack_c;
  float fStack_8;
  
                    /* 0x248c  2309  ?physFalling@AActor@@QAEXMH@Z */
  puStack_5c = &LAB_1041cb90;
  pvStack_60 = ExceptionList;
  pFStack_1f4 = (FVector *)(DAT_1049fd00 ^ (uint)&fStack_54);
  puStack_64 = (undefined1 *)&pFStack_1f4;
  ExceptionList = &pvStack_60;
  pUVar9 = *(UClass **)(this + 0x24);
  uStack_58 = 0;
  for (; pUVar9 != (UClass *)0x0; pUVar9 = *(UClass **)(pUVar9 + 0x28)) {
    if (pUVar9 == &APawn::PrivateStaticClass) {
      bVar1 = 1;
      goto LAB_103c0fd9;
    }
  }
  bVar1 = 0;
LAB_103c0fd9:
  pAVar5 = (APawn *)(-(uint)bVar1 & (uint)this);
  pAStack_38 = pAVar5;
  if (this[0x9c] != (AActor)0x0) {
    fStack_e0 = *(float *)(this + 0x118);
    fStack_dc = *(float *)(this + 0x11c);
    fStack_98 = 0.0;
    fStack_d8 = *(float *)(this + 0x120);
    pFVar13 = (FVector *)(this + 0x118);
    ppFVar4 = &pFStack_1f4;
    if (pAVar5 != (APawn *)0x0) {
      fStack_24 = *(float *)(pAVar5 + 0x48c);
      ppFVar4 = &pFStack_1f4;
      if (0.15 < fStack_24) {
        pFVar15 = aFStack_168;
        pfVar7 = (float *)FVector::SafeNormal(pFVar13);
        uStack_17c = 0xffffffff;
        uStack_178 = 0xffffffff;
        uStack_1a4 = 0;
        iStack_1a0 = 0;
        uStack_184 = 0;
        fStack_48 = param_1 * (*(float *)(this + 0x10c) +
                              *(float *)(pAVar5 + 0x480) * fStack_24 * *pfVar7);
        fStack_28 = param_1 * (*(float *)(this + 0x110) +
                              *(float *)(pAVar5 + 0x480) * fStack_24 * pfVar7[1]);
        uStack_19c = 0;
        uStack_198 = 0;
        uStack_194 = 0;
        uStack_190 = 0;
        uStack_18c = 0;
        uStack_188 = 0;
        uStack_180 = 0x3f800000;
        fStack_44 = *(float *)(this + 0x1f0);
        fStack_40 = *(float *)(this + 0x1f0);
        fStack_3c = *(float *)(this + 500);
        fStack_c8 = fStack_48 + *(float *)(this + 0xdc);
        fStack_c4 = *(float *)(this + 0xe0) + fStack_28;
        fStack_c0 = *(float *)(this + 0xe4) + 0.0;
        fStack_20 = fStack_c4;
        fStack_1c = fStack_c0;
        fStack_18 = fStack_c8;
        (**(code **)(**(int **)(this + 0x68) + 0xc0))
                  (&uStack_1a4,this,&fStack_c8,this + 0xdc,6,fStack_44,fStack_40,fStack_3c,0,pFVar15
                  );
        ppFVar4 = (FVector **)puStack_64;
        if (iStack_1a0 != 0) {
          fStack_24 = 0.05;
        }
      }
      puStack_64 = (undefined1 *)ppFVar4;
      fStack_bc = *(float *)(this + 0x10c);
      fStack_28 = *(float *)(pAStack_38 + 0x480) * fStack_24;
      fStack_b8 = *(float *)(this + 0x110);
      fStack_b4 = 0.0;
      *(undefined4 *)(this + 0x120) = 0;
      fVar12 = FVector::Size2D((FVector *)&fStack_bc);
      fVar14 = fStack_98;
      if (10.0 <= fVar12) {
        if ((*(float *)(pAStack_38 + 0x474) < fVar12 != (*(float *)(pAStack_38 + 0x474) == fVar12))
           && (fVar14 = fVar12, fStack_24 < 0.05 != (fStack_24 == 0.05))) {
          fStack_28 = 1.0;
          fVar14 = fStack_98;
        }
      }
      else {
        fStack_28 = (10.0 - fVar12) / param_1 + fStack_28;
      }
      fStack_98 = fVar14;
      fStack_18 = *(float *)(this + 0x120) * *(float *)(this + 0x120) +
                  *(float *)pFVar13 * *(float *)pFVar13 +
                  *(float *)(this + 0x11c) * *(float *)(this + 0x11c);
      ppFVar4 = (FVector **)puStack_64;
      if (fStack_28 * fStack_28 < fStack_18) {
        pFStack_1f4 = aFStack_168;
        puVar8 = (undefined4 *)FVector::SafeNormal(pFVar13);
        *(undefined4 *)pFVar13 = *puVar8;
        *(undefined4 *)(this + 0x11c) = puVar8[1];
        *(undefined4 *)(this + 0x120) = puVar8[2];
        fStack_44 = fStack_28 * *(float *)pFVar13;
        fStack_40 = *(float *)(this + 0x11c) * fStack_28;
        fStack_3c = fStack_28 * *(float *)(this + 0x120);
        *(float *)pFVar13 = fStack_44;
        *(float *)(this + 0x11c) = fStack_40;
        *(float *)(this + 0x120) = fStack_3c;
        ppFVar4 = (FVector **)puStack_64;
        fStack_20 = fStack_40;
        fStack_1c = fStack_3c;
        fStack_18 = fStack_44;
      }
    }
    puStack_64 = (undefined1 *)ppFVar4;
    fStack_24 = param_1;
    fStack_48 = 0.0;
    uStack_94 = 0;
    uStack_8c = 0;
    iStack_90 = 0;
    uStack_88 = 0;
    uStack_74 = 0;
    uStack_84 = 0;
    uStack_6c = 0xffffffff;
    fStack_80 = 0.0;
    uStack_68 = 0xffffffff;
    fStack_7c = 0.0;
    fStack_28 = 0.0;
    fStack_78 = 0.0;
    fStack_70 = 1.0;
    do {
      if ((fStack_24 <= 0.0) || (7 < param_2)) {
        *(float *)(this + 0x118) = fStack_e0;
        *(float *)(this + 0x11c) = fStack_dc;
        *(float *)(this + 0x120) = fStack_d8;
        ExceptionList = pvStack_60;
        return;
      }
      param_2 = param_2 + 1;
      if (fStack_24 <= 0.1) {
        param_1 = fStack_24;
      }
      else {
        param_1 = fStack_24 * 0.5;
        if (0.1 <= param_1) {
          param_1 = 0.1;
        }
      }
      iVar10 = *(int *)(this + 0x94);
      fStack_24 = fStack_24 - param_1;
      *(uint *)(this + 0x208) = *(uint *)(this + 0x208) & 0xffffdfff;
      fVar14 = *(float *)(this + 0x10c);
      *(undefined4 *)(this + 0xf4) = *(undefined4 *)(this + 0xdc);
      *(undefined4 *)(this + 0xf8) = *(undefined4 *)(this + 0xe0);
      fStack_30 = *(float *)(this + 0x110);
      *(undefined4 *)(this + 0xfc) = *(undefined4 *)(this + 0xe4);
      fStack_2c = *(float *)(this + 0x114);
      if ((*(byte *)(iVar10 + 0x48c) & 2) == 0) {
        for (pUVar9 = *(UClass **)(this + 0x24); pUVar9 != (UClass *)0x0;
            pUVar9 = *(UClass **)(pUVar9 + 0x28)) {
          if (pUVar9 == &ADecoration::PrivateStaticClass) {
            if (((byte)this[0x408] & 8) != 0) {
              iVar10 = *(int *)(this + 0x94);
              fStack_128 = (*(float *)(iVar10 + 0x408) * 0.5 + *(float *)(this + 0x118)) * 0.5 *
                           param_1 + fVar14;
              fStack_124 = fStack_30 +
                           (*(float *)(this + 0x11c) + *(float *)(iVar10 + 0x40c) * 0.5) * 0.5 *
                           param_1;
              fStack_120 = fStack_2c +
                           (*(float *)(this + 0x120) + *(float *)(iVar10 + 0x410) * 0.5) * 0.5 *
                           param_1;
              *(float *)(this + 0x10c) = fStack_128;
              *(float *)(this + 0x110) = fStack_124;
              *(float *)(this + 0x114) = fStack_120;
              fStack_20 = fStack_124;
              fStack_1c = fStack_120;
              fStack_18 = fStack_128;
              goto LAB_103c188a;
            }
            break;
          }
        }
        for (pUVar9 = *(UClass **)(this + 0x24); pUVar9 != (UClass *)0x0;
            pUVar9 = *(UClass **)(pUVar9 + 0x28)) {
          if (pUVar9 == &APlayerPawn::PrivateStaticClass) {
            if (((*(byte *)(*(int *)(this + 0x424) + 0x48c) & 2) != 0) && (fStack_2c < 0.0)) {
              iVar10 = *(int *)(this + 0x94);
              fStack_1c = 1.0 - *(float *)(*(int *)(this + 0x424) + 0x424) * param_1;
              fStack_18 = fStack_1c * fVar14;
              fStack_20 = fStack_30 * fStack_1c;
              fStack_1c = fStack_2c * fStack_1c;
              fStack_ec = fStack_18 +
                          (*(float *)(this + 0x118) + *(float *)(iVar10 + 0x408)) * 0.5 * param_1;
              fStack_e8 = fStack_20 +
                          (*(float *)(iVar10 + 0x40c) + *(float *)(this + 0x11c)) * 0.5 * param_1;
              fVar12 = fStack_1c +
                       (*(float *)(iVar10 + 0x410) + *(float *)(this + 0x120)) * 0.5 * param_1;
              *(float *)(this + 0x10c) = fStack_ec;
              fStack_e4 = fVar12;
              fStack_c = fStack_ec;
              fStack_8 = fStack_e8;
              goto LAB_103c187c;
            }
            break;
          }
        }
        iVar10 = *(int *)(this + 0x94);
        fStack_104 = (*(float *)(this + 0x118) + *(float *)(iVar10 + 0x408)) * 0.5 * param_1 +
                     fVar14;
        fStack_100 = fStack_30 +
                     (*(float *)(iVar10 + 0x40c) + *(float *)(this + 0x11c)) * 0.5 * param_1;
        fStack_fc = (*(float *)(iVar10 + 0x410) + *(float *)(this + 0x120)) * 0.5 * param_1 +
                    fStack_2c;
        *(float *)(this + 0x10c) = fStack_104;
        *(float *)(this + 0x110) = fStack_100;
        *(float *)(this + 0x114) = fStack_fc;
        fStack_c = fStack_fc;
        fStack_8 = fStack_100;
      }
      else {
        fVar12 = *(float *)(this + 0x210);
        if (fVar12 <= 1.0) {
          fVar12 = 1.0;
        }
        fVar12 = 1.0 - *(float *)(this + 0x214) / fVar12;
        fStack_18 = (*(float *)(this + 0x118) + fVar12 * *(float *)(iVar10 + 0x408)) * 0.5 * param_1
        ;
        fStack_20 = (*(float *)(this + 0x11c) + *(float *)(iVar10 + 0x40c) * fVar12) * 0.5 * param_1
        ;
        fStack_1c = (*(float *)(this + 0x120) + fVar12 * *(float *)(iVar10 + 0x410)) * 0.5 * param_1
        ;
        fVar12 = 1.0 - (*(float *)(iVar10 + 0x424) + *(float *)(iVar10 + 0x424)) * param_1;
        fStack_150 = fVar12 * fVar14 + fStack_18;
        fStack_14c = fStack_30 * fVar12 + fStack_20;
        fVar12 = fStack_2c * fVar12 + fStack_1c;
        *(float *)(this + 0x10c) = fStack_150;
        fStack_148 = fVar12;
        fStack_c = fVar12;
        fStack_8 = fStack_14c;
LAB_103c187c:
        *(float *)(this + 0x110) = fStack_8;
        *(float *)(this + 0x114) = fVar12;
      }
      uStack_14 = (double)((ulonglong)uStack_14 & 0xffffffff);
LAB_103c188a:
      fStack_34 = fVar14;
      if (fStack_28 == 0.0) {
        if (0.0 < fStack_2c == 0.0 < *(float *)(this + 0x114)) {
          fStack_28 = 0.0;
        }
        else {
          fStack_1c = fStack_2c;
          if (NAN(fStack_2c) || 0.0 < fStack_2c == (fStack_2c == 0.0)) {
            fStack_1c = -fStack_2c;
          }
          if (fStack_1c <= 5.0) {
            fStack_28 = 0.0;
          }
          else {
            fStack_1c = *(float *)(this + 0x114);
            uStack_14 = (double)CONCAT44(fStack_1c,(undefined4)uStack_14);
            if (fStack_1c < 0.0) {
              fStack_1c = -fStack_1c;
            }
            if (fStack_1c <= 5.0) {
              fStack_28 = 0.0;
            }
            else {
              fStack_28 = 1.4013e-45;
              fStack_18 = fStack_2c;
              if (fStack_2c < 0.0) {
                fStack_18 = -fStack_2c;
              }
              fStack_20 = *(float *)(this + 0x114);
              if (fStack_20 < 0.0) {
                fStack_20 = -fStack_20;
              }
              fVar12 = fStack_18 / (fStack_20 + fStack_18);
              fVar3 = fVar12 * param_1;
              uStack_14 = (double)fVar3;
              fStack_1c = fStack_18;
              if ((0.015 < fVar3) && (fVar12 = param_1 * (1.0 - fVar12), 0.015 < fVar12)) {
                fStack_24 = fVar12 + fStack_24;
                if ((*(byte *)(iVar10 + 0x48c) & 2) == 0) {
                  for (pUVar9 = *(UClass **)(this + 0x24); pUVar9 != (UClass *)0x0;
                      pUVar9 = *(UClass **)(pUVar9 + 0x28)) {
                    if (pUVar9 == &ADecoration::PrivateStaticClass) {
                      if (((byte)this[0x408] & 8) != 0) {
                        pfVar7 = (float *)thunk_FUN_1030ad10(auStack_1cc,0x3f000000,
                                                             *(int *)(this + 0x94) + 0x408);
                        fStack_134 = fVar3 * (*(float *)(this + 0x118) + *pfVar7) * 0.5 + fStack_34;
                        uStack_14 = (double)CONCAT44(fStack_134,(undefined4)uStack_14);
                        fStack_130 = (pfVar7[1] + *(float *)(this + 0x11c)) * 0.5 * fVar3 +
                                     fStack_30;
                        fStack_12c = (pfVar7[2] + *(float *)(this + 0x120)) * 0.5 * fVar3 +
                                     fStack_2c;
                        *(float *)(this + 0x10c) = fStack_134;
                        *(float *)(this + 0x110) = fStack_130;
                        fStack_c = fStack_12c;
                        fStack_8 = fStack_130;
                        goto LAB_103c1ac9;
                      }
                      break;
                    }
                  }
                  for (pUVar9 = *(UClass **)(this + 0x24); pUVar9 != (UClass *)0x0;
                      pUVar9 = *(UClass **)(pUVar9 + 0x28)) {
                    if (pUVar9 == &APlayerPawn::PrivateStaticClass) {
                      if (((*(byte *)(*(int *)(this + 0x424) + 0x48c) & 2) != 0) &&
                         (fStack_2c < 0.0)) {
                        iVar10 = *(int *)(this + 0x94);
                        fStack_18 = fVar3 * (*(float *)(iVar10 + 0x408) + *(float *)(this + 0x118))
                                            * 0.5;
                        fStack_20 = (*(float *)(iVar10 + 0x40c) + *(float *)(this + 0x11c)) * 0.5 *
                                    fVar3;
                        fStack_1c = (*(float *)(iVar10 + 0x410) + *(float *)(this + 0x120)) * 0.5 *
                                    fVar3;
                        fVar12 = 1.0 - *(float *)(*(int *)(this + 0x424) + 0x424) * fVar3;
                        fStack_11c = fVar12 * fVar14 + fStack_18;
                        uStack_14 = (double)CONCAT44(fStack_11c,(undefined4)uStack_14);
                        fStack_118 = fVar12 * fStack_30 + fStack_20;
                        fStack_114 = fVar12 * fStack_2c + fStack_1c;
                        *(float *)(this + 0x10c) = fStack_11c;
                        *(float *)(this + 0x110) = fStack_118;
                        fStack_c = fStack_114;
                        fStack_8 = fStack_118;
                        goto LAB_103c1ac9;
                      }
                      break;
                    }
                  }
                  iVar10 = *(int *)(this + 0x94);
                  fStack_144 = fVar14 + fVar3 * (*(float *)(iVar10 + 0x408) +
                                                *(float *)(this + 0x118)) * 0.5;
                  uStack_14 = (double)CONCAT44(fStack_144,(undefined4)uStack_14);
                  fStack_140 = (*(float *)(iVar10 + 0x40c) + *(float *)(this + 0x11c)) * 0.5 * fVar3
                               + fStack_30;
                  fStack_13c = fStack_2c +
                               (*(float *)(iVar10 + 0x410) + *(float *)(this + 0x120)) * 0.5 * fVar3
                  ;
                  *(float *)(this + 0x10c) = fStack_144;
                  *(float *)(this + 0x110) = fStack_140;
                  fStack_c = fStack_13c;
                  fStack_8 = fStack_140;
                }
                else {
                  uStack_14 = (double)*(float *)(this + 0x214);
                  fVar11 = (float10)thunk_FUN_10348f30(0x3f800000,*(undefined4 *)(this + 0x210));
                  fVar12 = (float)((float10)1 - (float10)uStack_14 / fVar11);
                  fVar11 = (float10)fVar3;
                  fStack_18 = (float)(fVar11 * (float10)((*(float *)(this + 0x118) +
                                                         fVar12 * *(float *)(iVar10 + 0x408)) * 0.5)
                                     );
                  fStack_20 = (float)((float10)((*(float *)(this + 0x11c) +
                                                *(float *)(iVar10 + 0x40c) * fVar12) * 0.5) * fVar11
                                     );
                  fStack_1c = (float)((float10)((*(float *)(this + 0x120) +
                                                fVar12 * *(float *)(iVar10 + 0x410)) * 0.5) * fVar11
                                     );
                  fVar12 = (float)((float10)1 -
                                  ((float10)*(float *)(iVar10 + 0x424) +
                                  (float10)*(float *)(iVar10 + 0x424)) * fVar11);
                  fStack_f8 = fVar12 * fStack_34 + fStack_18;
                  uStack_14 = (double)CONCAT44(fStack_f8,(undefined4)uStack_14);
                  fStack_f4 = fStack_30 * fVar12 + fStack_20;
                  fStack_f0 = fVar12 * fStack_2c + fStack_1c;
                  *(float *)(this + 0x10c) = fStack_f8;
                  *(float *)(this + 0x110) = fStack_f4;
                  fStack_c = fStack_f0;
                  fStack_8 = fStack_f4;
                }
LAB_103c1ac9:
                *(float *)(this + 0x114) = fStack_c;
                param_1 = fVar3;
              }
            }
          }
        }
      }
      else {
        fStack_28 = 0.0;
      }
      if (fStack_98 != 0.0) {
        fStack_54 = *(float *)(this + 0x10c);
        fStack_50 = *(float *)(this + 0x110);
        uStack_4c = 0;
        fVar12 = fStack_50 * fStack_50 + fStack_54 * fStack_54 + 0.0;
        uStack_14 = (double)CONCAT44(fVar12,(undefined4)uStack_14);
        if (fStack_98 * fStack_98 < fVar12) {
          pfVar7 = (float *)FVector::SafeNormal((FVector *)&fStack_54);
          fStack_54 = *pfVar7;
          fStack_50 = pfVar7[1];
          fStack_110 = fStack_98 * fStack_54;
          uStack_14 = (double)CONCAT44(fStack_110,(undefined4)uStack_14);
          fStack_10c = fStack_50 * fStack_98;
          fStack_108 = fStack_98 * pfVar7[2];
          uStack_4c = *(undefined4 *)(this + 0x114);
          *(float *)(this + 0x10c) = fStack_110;
          *(float *)(this + 0x110) = fStack_10c;
          *(undefined4 *)(this + 0x114) = uStack_4c;
        }
      }
      fStack_a4 = 0.0;
      fStack_a0 = 0.0;
      fStack_9c = 0.0;
      if ((*(uint *)(this + 0x28) & 0x2000000) == 0) {
LAB_103c1fca:
        iVar10 = *(int *)(this + 0x94);
        fStack_a4 = *(float *)(iVar10 + 0x414);
        fStack_a0 = *(float *)(iVar10 + 0x418);
        fStack_9c = *(float *)(iVar10 + 0x41c);
      }
      else {
        for (pUVar9 = *(UClass **)(this + 0x24); pUVar9 != (UClass *)0x0;
            pUVar9 = *(UClass **)(pUVar9 + 0x28)) {
          if (pUVar9 == &APlayerPawn::PrivateStaticClass) goto LAB_103c1fca;
        }
        iVar10 = *(int *)(this + 0x94);
        if (40000.0 < *(float *)(iVar10 + 0x41c) * *(float *)(iVar10 + 0x41c) +
                      *(float *)(iVar10 + 0x414) * *(float *)(iVar10 + 0x414) +
                      *(float *)(iVar10 + 0x418) * *(float *)(iVar10 + 0x418)) goto LAB_103c1fca;
      }
      fStack_d4 = (*(float *)(this + 0x10c) + fStack_a4) * param_1;
      uStack_14 = (double)CONCAT44(fStack_d4,(undefined4)uStack_14);
      fStack_d0 = (*(float *)(this + 0x110) + fStack_a0) * param_1;
      fStack_cc = param_1 * (*(float *)(this + 0x114) + fStack_9c);
      fStack_c = fStack_cc;
      fStack_8 = fStack_d0;
      if (((pAStack_38 != (APawn *)0x0) && (((byte)pAStack_38[0x40c] & 2) != 0)) &&
         (iVar10 = thunk_FUN_103b9640(pAStack_38,0x40000000), iVar10 != 0)) {
        ExceptionList = pvStack_60;
        return;
      }
      (**(code **)(**(int **)(this + 0x68) + 0x88))
                (this,fStack_d4,fStack_d0,fStack_cc,*(undefined4 *)(this + 0xe8),
                 *(undefined4 *)(this + 0xec),*(undefined4 *)(this + 0xf0),&uStack_94,0,0,0,0);
      if ((*(uint *)(this + 0x28) & 0x100) != 0) {
        ExceptionList = pvStack_60;
        return;
      }
      if ((pAStack_38 != (APawn *)0x0) && (this[0x30] == (AActor)0x3)) {
        fStack_24 = fStack_24 + param_1 * (1.0 - fStack_70);
        APawn::startSwimming(pAStack_38,fVar14,fStack_30,fStack_2c,param_1,fStack_24,param_2);
        ExceptionList = pvStack_60;
        return;
      }
      if (fStack_70 < 1.0) {
        for (pUVar9 = *(UClass **)(iStack_90 + 0x24); pUVar9 != (UClass *)0x0;
            pUVar9 = *(UClass **)(pUVar9 + 0x28)) {
          if (pUVar9 == &APlayerPawn::PrivateStaticClass) {
            pUVar9 = *(UClass **)(this + 0x24);
            goto LAB_103c2142;
          }
        }
LAB_103c2169:
        if ((*(uint *)(this + 0x208) & 0x200) == 0) {
          if (0.7 < fStack_78) {
            fVar14 = fStack_24 + param_1 * (1.0 - fStack_70);
            fStack_24 = fVar14;
            if ((((*(uint *)(this + 0x208) & 0x2000) == 0) && (0.1 < fStack_70)) &&
               (0.003 < fStack_70 * param_1)) {
              fStack_e0 = *(float *)(this + 0xdc) - *(float *)(this + 0xf4);
              fStack_dc = *(float *)(this + 0xe0) - *(float *)(this + 0xf8);
              uStack_14 = (double)CONCAT44(fStack_dc,(undefined4)uStack_14);
              fStack_d8 = *(float *)(this + 0xe4) - *(float *)(this + 0xfc);
              fStack_8 = fStack_d8;
              puVar8 = (undefined4 *)FVector::operator/((FVector *)&fStack_e0,(float)auStack_1b4);
              *(undefined4 *)(this + 0x10c) = *puVar8;
              *(undefined4 *)(this + 0x110) = puVar8[1];
              *(undefined4 *)(this + 0x114) = puVar8[2];
              fVar14 = fStack_24;
            }
            goto LAB_103c22b6;
          }
          processHitWall(this,fStack_80,fStack_7c,fStack_78,iStack_90);
          fStack_44 = fStack_80;
          fStack_40 = fStack_7c;
          fStack_3c = fStack_78;
          fVar14 = fStack_cc * fStack_78 + fStack_80 * fStack_d4 + fStack_d0 * fStack_7c;
          fStack_18 = fStack_d0 - fVar14 * fStack_7c;
          fStack_a8 = 1.0 - fStack_70;
          fStack_b0 = fStack_a8 * (fStack_d4 - fVar14 * fStack_80);
          fStack_ac = fStack_18 * fStack_a8;
          fStack_a8 = fStack_a8 * (fStack_cc - fStack_78 * fVar14);
          fVar14 = fStack_cc * fStack_a8 + fStack_d0 * fStack_ac + fStack_b0 * fStack_d4;
          uStack_14 = (double)CONCAT44(fVar14,(undefined4)uStack_14);
          if ((0.0 <= fVar14) &&
             (fStack_c = fStack_a8, fStack_8 = fStack_ac,
             (**(code **)(**(int **)(this + 0x68) + 0x88))
                       (this,fStack_b0,fStack_ac,fStack_a8,*(undefined4 *)(this + 0xe8),
                        *(undefined4 *)(this + 0xec),*(undefined4 *)(this + 0xf0),&uStack_94,0,0,0,0
                       ), fStack_70 < 1.0)) {
            if (fStack_78 <= 0.7) {
              processHitWall(this,fStack_80,fStack_7c,fStack_78,iStack_90);
              pFVar13 = aFStack_168;
              FVector::SafeNormal((FVector *)&fStack_d4);
              TwoWallAdjust(this,aFStack_168,(FVector *)&fStack_b0,(FVector *)&fStack_80,
                            (FVector *)&fStack_44,fStack_70);
              if (((fStack_3c <= 0.0) || (fStack_78 <= 0.0)) || (fStack_a8 != 0.0)) {
LAB_103c24f2:
                bVar2 = false;
              }
              else {
                fVar14 = fStack_3c * fStack_78 + fStack_40 * fStack_7c + fStack_44 * fStack_80;
                uStack_14 = (double)CONCAT44(fVar14,(undefined4)uStack_14);
                if (0.0 <= fVar14) goto LAB_103c24f2;
                bVar2 = true;
              }
              (**(code **)(**(int **)(this + 0x68) + 0x88))
                        (this,fStack_b0,fStack_ac,fStack_a8,*(undefined4 *)(this + 0xe8),
                         *(undefined4 *)(this + 0xec),*(undefined4 *)(this + 0xf0),&uStack_94,0,0,0,
                         0,pFVar13);
              if ((!bVar2) && (fStack_78 <= 0.7)) goto LAB_103c255f;
            }
            fVar14 = 0.0;
LAB_103c22b6:
            processLanded(this,fStack_80,fStack_7c,fStack_78,iStack_90,fVar14,param_2);
            ExceptionList = pvStack_60;
            return;
          }
LAB_103c255f:
          fStack_18 = fStack_2c;
          fStack_15c = *(float *)(this + 0xdc) - *(float *)(this + 0xf4);
          uStack_14 = (double)CONCAT44(fStack_15c,(undefined4)uStack_14);
          fStack_158 = *(float *)(this + 0xe0) - *(float *)(this + 0xf8);
          fStack_154 = *(float *)(this + 0xe4) - *(float *)(this + 0xfc);
          fStack_c = fStack_154;
          fStack_8 = fStack_158;
          pfVar7 = (float *)FVector::operator/((FVector *)&fStack_15c,(float)auStack_1c0);
          fStack_34 = *pfVar7;
          fStack_30 = pfVar7[1];
          fStack_2c = fStack_18;
        }
        else {
          eventHitWall(this,fStack_80,fStack_7c,fStack_78,iStack_90);
          if (this[0x30] == (AActor)0x0) {
            ExceptionList = pvStack_60;
            return;
          }
          if ((int)fStack_48 < 2) {
            fStack_24 = (1.0 - fStack_70) * param_1 + fStack_24;
          }
          fStack_48 = (float)((int)fStack_48 + 1);
        }
      }
      if ((*(uint *)(this + 0x208) & 0x2200) == 0) {
        fStack_174 = *(float *)(this + 0xdc) - *(float *)(this + 0xf4);
        uStack_14 = (double)CONCAT44(fStack_174,(undefined4)uStack_14);
        fStack_170 = *(float *)(this + 0xe0) - *(float *)(this + 0xf8);
        fStack_16c = *(float *)(this + 0xe4) - *(float *)(this + 0xfc);
        fStack_c = fStack_16c;
        fStack_8 = fStack_170;
        pfVar7 = (float *)FVector::operator/((FVector *)&fStack_174,(float)auStack_1e4);
        fStack_c8 = *pfVar7 - fStack_a4;
        pFVar13 = (FVector *)(this + 0x10c);
        fStack_c4 = pfVar7[1] - fStack_a0;
        fStack_c0 = pfVar7[2] - fStack_9c;
        *(float *)pFVar13 = fStack_c8;
        *(float *)(this + 0x110) = fStack_c4;
        *(float *)(this + 0x114) = fStack_c0;
        if ((*(float *)(this + 0x114) < fStack_2c) ||
           (fStack_8 = fStack_c0, fVar14 = fStack_c4, 0.0 < fStack_2c != (fStack_2c == 0.0))) {
          fStack_bc = *(float *)pFVar13 * 2.0 - fStack_34;
          fStack_b8 = *(float *)(this + 0x110) * 2.0 - fStack_30;
          fStack_b4 = *(float *)(this + 0x114) * 2.0 - fStack_2c;
          *(float *)pFVar13 = fStack_bc;
          *(float *)(this + 0x110) = fStack_b8;
          *(float *)(this + 0x114) = fStack_b4;
          fStack_8 = fStack_b4;
          fVar14 = fStack_b8;
        }
        uStack_14 = (double)CONCAT44(fVar14,(undefined4)uStack_14);
        if (*(float *)(*(int *)(this + 0x94) + 0x428) * *(float *)(*(int *)(this + 0x94) + 0x428) <
            *(float *)(this + 0x114) * *(float *)(this + 0x114) +
            *(float *)pFVar13 * *(float *)pFVar13 +
            *(float *)(this + 0x110) * *(float *)(this + 0x110)) {
          pFStack_1f4 = aFStack_1d8;
          puVar8 = (undefined4 *)FVector::SafeNormal(pFVar13);
          *(undefined4 *)pFVar13 = *puVar8;
          *(undefined4 *)(this + 0x110) = puVar8[1];
          *(undefined4 *)(this + 0x114) = puVar8[2];
          fVar14 = *(float *)(*(int *)(this + 0x94) + 0x428);
          *(float *)pFVar13 = fVar14 * *(float *)pFVar13;
          *(float *)(this + 0x110) = *(float *)(this + 0x110) * fVar14;
          *(float *)(this + 0x114) = fVar14 * *(float *)(this + 0x114);
        }
      }
    } while( true );
  }
  puStack_64 = (undefined1 *)&pFStack_1f4;
  if (this[0x31] == (AActor)0x4) {
    for (pUVar9 = *(UClass **)(this + 0x24); pUVar9 != (UClass *)0x0;
        pUVar9 = *(UClass **)(pUVar9 + 0x28)) {
      if (pUVar9 == &AInventory::PrivateStaticClass) goto LAB_103c1036;
    }
    for (pUVar9 = *(UClass **)(this + 0x24); pUVar9 != (UClass *)0x0;
        pUVar9 = *(UClass **)(pUVar9 + 0x28)) {
      if (pUVar9 == &ADecoration::PrivateStaticClass) goto LAB_103c1036;
    }
    for (pUVar9 = *(UClass **)(this + 0x24); puStack_64 = (undefined1 *)&pFStack_1f4,
        pUVar9 != (UClass *)0x0; pUVar9 = *(UClass **)(pUVar9 + 0x28)) {
      if (pUVar9 == &APawn::PrivateStaticClass) goto LAB_103c1036;
    }
  }
LAB_103c1055:
  pFStack_1f4 = (FVector *)0x0;
  pUVar6 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_FellOutOfWorld);
  (**(code **)(*(int *)this + 0x10))(pUVar6,0,0);
  ExceptionList = pvStack_60;
  return;
LAB_103c2142:
  if (pUVar9 == (UClass *)0x0) goto LAB_103c2169;
  if (pUVar9 == &ADecoration::PrivateStaticClass) {
    *(uint *)(this + 0x410) =
         *(int *)(this + 0x410) - 1U & ((int)(*(int *)(this + 0x410) - 1U) < 1) - 1;
    goto LAB_103c2169;
  }
  pUVar9 = *(UClass **)(pUVar9 + 0x28);
  goto LAB_103c2142;
LAB_103c1036:
  puStack_64 = (undefined1 *)&pFStack_1f4;
  UObject::GetName((UObject *)this);
  FOutputDevice::Logf(*(FOutputDevice **)GLog_exref,(wchar_t *)*(FOutputDevice **)GLog_exref);
  goto LAB_103c1055;
}

