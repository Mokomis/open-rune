// Focused Ghidra 12.1.4 recovery; analyst-defined function entry, not REA evidence.
// Original Engine.dll SHA-256: 41458bac7e717a57effbe45d9351664ab79d72d7b821c3103018d057b7c585d0
// Entry: 103a3730

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ParticleBeamUpdate(int param_1,float param_2)

{
  float fVar1;
  bool bVar2;
  uint uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 *puVar7;
  float *pfVar8;
  code *pcVar9;
  int iVar10;
  int iVar11;
  float10 fVar12;
  undefined1 *puVar13;
  undefined1 *puVar14;
  float fVar15;
  int iStack_184;
  undefined4 uStack_180;
  undefined4 uStack_17c;
  undefined4 uStack_178;
  undefined4 uStack_174;
  undefined4 uStack_170;
  undefined4 uStack_16c;
  undefined4 uStack_168;
  undefined4 uStack_164;
  undefined4 uStack_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
  undefined1 auStack_150 [12];
  undefined1 auStack_144 [12];
  undefined1 auStack_138 [12];
  undefined1 auStack_12c [12];
  undefined1 auStack_120 [12];
  undefined1 auStack_114 [12];
  undefined1 auStack_108 [12];
  undefined1 auStack_fc [12];
  undefined1 auStack_f0 [12];
  undefined1 auStack_e4 [12];
  undefined1 auStack_d8 [12];
  undefined1 auStack_cc [12];
  undefined1 auStack_c0 [12];
  undefined1 auStack_b4 [12];
  undefined1 auStack_a8 [12];
  undefined1 auStack_9c [12];
  undefined1 auStack_90 [12];
  undefined1 auStack_84 [12];
  undefined1 auStack_78 [12];
  undefined1 auStack_6c [12];
  undefined4 auStack_60 [12];
  undefined4 auStack_30 [12];
  
  iVar11 = 0;
  uVar3 = *(uint *)(param_1 + 0x280c) & 1;
  bVar2 = false;
  if ((uVar3 == 0) && (*(int *)(param_1 + 0x74) == 0)) {
    bVar2 = true;
    puVar4 = (undefined4 *)__GFVector__QBE_AV0_ABV0__Z(auStack_144,param_1 + 0x250c);
  }
  else {
    if (uVar3 == 0) {
      if ((*(int *)(param_1 + 0x2508) == 0) ||
         (iVar10 = *(int *)(param_1 + 0x74), *(int *)(iVar10 + 0x268) == 0)) {
        puVar14 = auStack_150;
        fVar15 = (float)(int)(*(byte *)(param_1 + 0x24fc) - 1);
        uVar6 = __HFVector__QBE_AV0_ABV0__Z(auStack_12c,param_1 + 0x2470);
        puVar13 = auStack_138;
      }
      else {
        puVar14 = auStack_12c;
        fVar15 = (float)(int)(*(byte *)(param_1 + 0x24fc) - 1);
        uVar6 = __HFVector__QBE_AV0_ABV0__Z(auStack_138,param_1 + 0x2470);
        puVar13 = auStack_144;
        func_0x103034fe(auStack_150,iVar10,*(undefined4 *)(param_1 + 0x2508),puVar13,uVar6,puVar14,
                        fVar15);
      }
    }
    else {
      puVar14 = auStack_144;
      fVar15 = (float)(int)(*(byte *)(param_1 + 0x24fc) - 1);
      uVar6 = __HFVector__QBE_AV0_ABV0__Z(auStack_138,param_1 + 0x2470);
      puVar13 = auStack_12c;
    }
    __GFVector__QBE_AV0_ABV0__Z(puVar13,uVar6);
    puVar4 = (undefined4 *)__KFVector__QBE_AV0_M_Z(puVar14,fVar15);
  }
  uStack_180 = *puVar4;
  uStack_17c = puVar4[1];
  uStack_178 = puVar4[2];
  puVar4 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(auStack_150,param_1 + 0x2470);
  uStack_15c = *puVar4;
  uStack_158 = puVar4[1];
  uStack_154 = puVar4[2];
  if (*(char *)(param_1 + 0x24fc) != '\0') {
    puVar4 = (undefined4 *)(param_1 + 0x250c);
    pfVar8 = (float *)(param_1 + 0x52c);
    do {
      if (!bVar2) {
        puVar5 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(auStack_150,puVar4 + 0x60);
        *puVar4 = *puVar5;
        puVar4[1] = puVar5[1];
        puVar4[2] = puVar5[2];
      }
      if ((0.0 < *(float *)(param_1 + 0x2504)) && (iVar11 < (int)(*(byte *)(param_1 + 0x24fc) - 1)))
      {
        uVar6 = __HFVector__QBE_AV0_ABV0__Z(auStack_12c,param_1 + 0x2470);
        __GFVector__QBE_AV0_ABV0__Z(auStack_138,uVar6);
        fVar12 = (float10)_Size_FVector__QBEMXZ();
        fVar15 = (float)(fVar12 * (float10)*(float *)(param_1 + 0x2504));
        uVar6 = __HFVector__QBE_AV0_ABV0__Z(auStack_144,param_1 + 0x2470);
        puVar14 = auStack_108;
        __HFVector__QBE_AV0_ABV0__Z(auStack_114,&uStack_180);
        __GFVector__QBE_AV0_ABV0__Z(puVar14,uVar6);
        fVar12 = (float10)_Size_FVector__QBEMXZ();
        fVar1 = (float)(fVar12 * (float10)*(float *)(param_1 + 0x2504));
        pfVar8[0x20] = fVar1;
        *pfVar8 = fVar1;
        pfVar8[-0x20] = fVar1;
        pfVar8[0x22] = fVar15;
        pfVar8[2] = fVar15;
        pfVar8[-0x1e] = fVar15;
      }
      iVar11 = iVar11 + 1;
      puVar4 = puVar4 + 3;
      pfVar8 = pfVar8 + 0x60;
      __YFVector__QAE_AV0_ABV0__Z(auStack_120,&uStack_180);
    } while (iVar11 < (int)(uint)*(byte *)(param_1 + 0x24fc));
  }
  uVar6 = _Rotation_FVector__QAE_AVFRotator__XZ(auStack_120);
  pcVar9 = _GMath__3VFGlobalMath__A_exref + 0x18;
  puVar4 = auStack_30;
  for (iVar11 = 0xc; iVar11 != 0; iVar11 = iVar11 + -1) {
    *puVar4 = *(undefined4 *)pcVar9;
    pcVar9 = pcVar9 + 4;
    puVar4 = puVar4 + 1;
  }
  puVar4 = (undefined4 *)___0FCoords__QAEAAV0_ABVFRotator___Z(uVar6);
  puVar5 = auStack_60;
  for (iVar11 = 0xc; iVar11 != 0; iVar11 = iVar11 + -1) {
    *puVar5 = *puVar4;
    puVar4 = puVar4 + 1;
    puVar5 = puVar5 + 1;
  }
  puVar14 = auStack_120;
  uVar6 = _DAT_10442cfc;
  __DFVector__QBE_AV0_M_Z(auStack_114,*(undefined4 *)(param_1 + 0x2500));
  puVar4 = (undefined4 *)__DFVector__QBE_AV0_M_Z(puVar14,uVar6);
  uStack_168 = *puVar4;
  uStack_164 = puVar4[1];
  uStack_160 = puVar4[2];
  puVar4 = (undefined4 *)
           __DFVector__QBE_AV0_M_Z(auStack_120,*(float *)(param_1 + 0x2500) / (float)_DAT_10442cf0);
  uStack_174 = *puVar4;
  uStack_170 = puVar4[1];
  uStack_16c = puVar4[2];
  iStack_184 = 0;
  if (*(byte *)(param_1 + 0x24fc) != 1 && -1 < (int)(*(byte *)(param_1 + 0x24fc) - 1)) {
    do {
      puVar5 = &uStack_174;
      iVar11 = param_1 + iStack_184 * 0xc;
      puVar14 = auStack_120;
      puVar4 = (undefined4 *)(iVar11 + 0x2518);
      __HFVector__QBE_AV0_ABV0__Z(auStack_114,&uStack_168);
      puVar5 = (undefined4 *)__GFVector__QBE_AV0_ABV0__Z(puVar14,puVar5);
      *(undefined4 *)(iStack_184 * 0x180 + 0x4b8 + param_1) = *puVar5;
      iVar10 = iStack_184 * 0x180 + param_1;
      *(undefined4 *)(iVar10 + 0x4bc) = puVar5[1];
      *(undefined4 *)(iVar10 + 0x4c0) = puVar5[2];
      puVar5 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(auStack_108,&uStack_174);
      *(undefined4 *)(iVar10 + 0x4c4) = *puVar5;
      *(undefined4 *)(iVar10 + 0x4c8) = puVar5[1];
      *(undefined4 *)(iVar10 + 0x4cc) = puVar5[2];
      puVar7 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(auStack_150,&uStack_174);
      *(undefined4 *)(iVar10 + 0x4d0) = *puVar7;
      *(undefined4 *)(iVar10 + 0x4d4) = puVar7[1];
      puVar5 = &uStack_174;
      puVar14 = auStack_12c;
      *(undefined4 *)(iVar10 + 0x4d8) = puVar7[2];
      __HFVector__QBE_AV0_ABV0__Z(auStack_138,&uStack_168);
      puVar5 = (undefined4 *)__GFVector__QBE_AV0_ABV0__Z(puVar14,puVar5);
      *(undefined4 *)(iVar10 + 0x4dc) = *puVar5;
      *(undefined4 *)(iVar10 + 0x4e0) = puVar5[1];
      *(undefined4 *)(iVar10 + 0x4e4) = puVar5[2];
      puVar7 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(auStack_144,&uStack_174);
      *(undefined4 *)(iVar10 + 0x538) = *puVar7;
      *(undefined4 *)(iVar10 + 0x53c) = puVar7[1];
      puVar5 = &uStack_174;
      *(undefined4 *)(iVar10 + 0x540) = puVar7[2];
      puVar14 = auStack_fc;
      __GFVector__QBE_AV0_ABV0__Z(auStack_78,&uStack_168);
      puVar7 = (undefined4 *)__GFVector__QBE_AV0_ABV0__Z(puVar14,puVar5);
      *(undefined4 *)(iVar10 + 0x544) = *puVar7;
      *(undefined4 *)(iVar10 + 0x548) = puVar7[1];
      puVar5 = &uStack_174;
      puVar14 = auStack_d8;
      *(undefined4 *)(iVar10 + 0x54c) = puVar7[2];
      __GFVector__QBE_AV0_ABV0__Z(auStack_90,&uStack_168);
      puVar5 = (undefined4 *)__GFVector__QBE_AV0_ABV0__Z(puVar14,puVar5);
      *(undefined4 *)(iVar10 + 0x550) = *puVar5;
      *(undefined4 *)(iVar10 + 0x554) = puVar5[1];
      *(undefined4 *)(iVar10 + 0x558) = puVar5[2];
      puVar7 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(auStack_c0,&uStack_174);
      *(undefined4 *)(iVar10 + 0x55c) = *puVar7;
      *(undefined4 *)(iVar10 + 0x560) = puVar7[1];
      puVar5 = &uStack_174;
      puVar14 = auStack_6c;
      *(undefined4 *)(iVar10 + 0x564) = puVar7[2];
      __GFVector__QBE_AV0_ABV0__Z(auStack_a8,&uStack_168);
      puVar7 = (undefined4 *)__GFVector__QBE_AV0_ABV0__Z(puVar14,puVar5);
      *(undefined4 *)(iVar10 + 0x5b8) = *puVar7;
      *(undefined4 *)(iVar10 + 0x5bc) = puVar7[1];
      puVar5 = &uStack_174;
      puVar14 = auStack_f0;
      *(undefined4 *)(iVar10 + 0x5c0) = puVar7[2];
      __HFVector__QBE_AV0_ABV0__Z(auStack_e4,&uStack_168);
      puVar7 = (undefined4 *)__GFVector__QBE_AV0_ABV0__Z(puVar14,puVar5);
      *(undefined4 *)(iVar10 + 0x5c4) = *puVar7;
      *(undefined4 *)(iVar10 + 0x5c8) = puVar7[1];
      puVar5 = &uStack_174;
      puVar14 = auStack_cc;
      *(undefined4 *)(iVar10 + 0x5cc) = puVar7[2];
      __HFVector__QBE_AV0_ABV0__Z(auStack_b4,&uStack_168);
      puVar7 = (undefined4 *)__GFVector__QBE_AV0_ABV0__Z(puVar14,puVar5);
      *(undefined4 *)(iVar10 + 0x5d0) = *puVar7;
      *(undefined4 *)(iVar10 + 0x5d4) = puVar7[1];
      puVar5 = &uStack_174;
      puVar14 = auStack_9c;
      *(undefined4 *)(iVar10 + 0x5d8) = puVar7[2];
      __GFVector__QBE_AV0_ABV0__Z(auStack_84,&uStack_168);
      puVar5 = (undefined4 *)__GFVector__QBE_AV0_ABV0__Z(puVar14,puVar5);
      *(undefined4 *)(iVar10 + 0x5dc) = *puVar5;
      *(undefined4 *)(iVar10 + 0x5e0) = puVar5[1];
      *(undefined4 *)(iVar10 + 0x5e4) = puVar5[2];
      *(undefined4 *)(iVar10 + 0x470) = *(undefined4 *)(iVar11 + 0x250c);
      *(undefined4 *)(iVar10 + 0x474) = *(undefined4 *)(iVar11 + 0x2510);
      *(undefined4 *)(iVar10 + 0x478) = *(undefined4 *)(iVar11 + 0x2514);
      *(undefined4 *)(iVar10 + 0x4f0) = *(undefined4 *)(iVar11 + 0x250c);
      *(undefined4 *)(iVar10 + 0x4f4) = *(undefined4 *)(iVar11 + 0x2510);
      *(undefined4 *)(iVar10 + 0x4f8) = *(undefined4 *)(iVar11 + 0x2514);
      *(undefined4 *)(iVar10 + 0x570) = *puVar4;
      *(undefined4 *)(iVar10 + 0x574) = *(undefined4 *)(iVar11 + 0x251c);
      *(undefined4 *)(iVar10 + 0x578) = *(undefined4 *)(iVar11 + 0x2520);
      if (((*(uint *)(param_1 + 0x281c) & 8) == 0) || (iStack_184 != 0)) {
        if (((*(uint *)(param_1 + 0x281c) & 0x10) != 0) &&
           (iStack_184 == *(byte *)(param_1 + 0x24fc) - 1)) {
          *(undefined4 *)(iVar10 + 0x4b8) = *puVar4;
          *(undefined4 *)(iVar10 + 0x4bc) = *(undefined4 *)(iVar11 + 0x251c);
          *(undefined4 *)(iVar10 + 0x4c0) = *(undefined4 *)(iVar11 + 0x2520);
          *(undefined4 *)(iVar10 + 0x4c4) = *puVar4;
          *(undefined4 *)(iVar10 + 0x4c8) = *(undefined4 *)(iVar11 + 0x251c);
          *(undefined4 *)(iVar10 + 0x4cc) = *(undefined4 *)(iVar11 + 0x2520);
          *(undefined4 *)(iVar10 + 0x538) = *puVar4;
          *(undefined4 *)(iVar10 + 0x53c) = *(undefined4 *)(iVar11 + 0x251c);
          *(undefined4 *)(iVar10 + 0x540) = *(undefined4 *)(iVar11 + 0x2520);
          *(undefined4 *)(iVar10 + 0x544) = *puVar4;
          *(undefined4 *)(iVar10 + 0x548) = *(undefined4 *)(iVar11 + 0x251c);
          *(undefined4 *)(iVar10 + 0x54c) = *(undefined4 *)(iVar11 + 0x2520);
          *(undefined4 *)(iVar10 + 0x5b8) = *puVar4;
          *(undefined4 *)(iVar10 + 0x5bc) = *(undefined4 *)(iVar11 + 0x251c);
          *(undefined4 *)(iVar10 + 0x5c0) = *(undefined4 *)(iVar11 + 0x2520);
          *(undefined4 *)(iVar10 + 0x5c4) = *puVar4;
          *(undefined4 *)(iVar10 + 0x5c8) = *(undefined4 *)(iVar11 + 0x251c);
          *(undefined4 *)(iVar10 + 0x5cc) = *(undefined4 *)(iVar11 + 0x2520);
        }
      }
      else {
        *(undefined4 *)(iVar10 + 0x4d0) = *(undefined4 *)(param_1 + 0x250c);
        *(undefined4 *)(iVar10 + 0x4d4) = *(undefined4 *)(param_1 + 0x2510);
        *(undefined4 *)(iVar10 + 0x4d8) = *(undefined4 *)(param_1 + 0x2514);
        *(undefined4 *)(iVar10 + 0x4dc) = *(undefined4 *)(param_1 + 0x250c);
        *(undefined4 *)(iVar10 + 0x4e0) = *(undefined4 *)(param_1 + 0x2510);
        *(undefined4 *)(iVar10 + 0x4e4) = *(undefined4 *)(param_1 + 0x2514);
        *(undefined4 *)(iVar10 + 0x550) = *(undefined4 *)(param_1 + 0x250c);
        *(undefined4 *)(iVar10 + 0x554) = *(undefined4 *)(param_1 + 0x2510);
        *(undefined4 *)(iVar10 + 0x558) = *(undefined4 *)(param_1 + 0x2514);
        *(undefined4 *)(iVar10 + 0x55c) = *(undefined4 *)(param_1 + 0x250c);
        *(undefined4 *)(iVar10 + 0x560) = *(undefined4 *)(param_1 + 0x2510);
        *(undefined4 *)(iVar10 + 0x564) = *(undefined4 *)(param_1 + 0x2514);
        *(undefined4 *)(iVar10 + 0x5d0) = *(undefined4 *)(param_1 + 0x250c);
        *(undefined4 *)(iVar10 + 0x5d4) = *(undefined4 *)(param_1 + 0x2510);
        *(undefined4 *)(iVar10 + 0x5d8) = *(undefined4 *)(param_1 + 0x2514);
        *(undefined4 *)(iVar10 + 0x5dc) = *(undefined4 *)(param_1 + 0x250c);
        *(undefined4 *)(iVar10 + 0x5e0) = *(undefined4 *)(param_1 + 0x2510);
        *(undefined4 *)(iVar10 + 0x5e4) = *(undefined4 *)(param_1 + 0x2514);
      }
      iStack_184 = iStack_184 + 1;
    } while (iStack_184 < (int)(*(byte *)(param_1 + 0x24fc) - 1));
  }
  iVar11 = 0;
  if (*(char *)(param_1 + 0x408) != '\0') {
    pfVar8 = (float *)(param_1 + 0x488);
    fVar15 = (float)_DAT_1042ce40;
    do {
      if (pfVar8[0x19] != 0.0) {
        fVar1 = *pfVar8 - param_2;
        *pfVar8 = fVar1;
        if (fVar1 < 0.0 != (fVar1 == 0.0)) {
          *pfVar8 = 0.0;
        }
        if ((*(byte *)(param_1 + 0x24bc) & 1) != 0) {
          fVar1 = (float)*(byte *)(param_1 + 0x24b8) / fVar15;
          fVar1 = (1.0 - *pfVar8 / *(float *)(param_1 + 0x24b4)) *
                  ((float)*(byte *)(param_1 + 0x24b9) / fVar15 - fVar1) + fVar1;
          pfVar8[5] = fVar1;
          pfVar8[6] = fVar1;
          pfVar8[7] = fVar1;
        }
      }
      iVar11 = iVar11 + 1;
      pfVar8 = pfVar8 + 0x20;
    } while (iVar11 < (int)(uint)*(byte *)(param_1 + 0x408));
  }
  return;
}

