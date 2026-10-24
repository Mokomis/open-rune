// Focused Ghidra 12.1.4 recovery; analyst-defined function entry, not REA evidence.
// Original Engine.dll SHA-256: 41458bac7e717a57effbe45d9351664ab79d72d7b821c3103018d057b7c585d0
// Entry: 103a2300

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ParticleEmitterSpawn(undefined4 *param_1,int param_2)

{
  float fVar1;
  float fVar2;
  char cVar3;
  float *pfVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  float *pfVar7;
  undefined4 uVar8;
  uint uVar9;
  int iVar10;
  code *pcVar11;
  float10 fVar12;
  float10 fVar13;
  float10 fVar14;
  float10 fVar15;
  undefined1 *puVar16;
  undefined1 *puVar17;
  float fStack_e8;
  float fStack_e4;
  float fStack_e0;
  float fStack_d0;
  float fStack_cc;
  float fStack_c8;
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  undefined1 auStack_b4 [12];
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_94;
  undefined1 auStack_90 [12];
  float afStack_84 [4];
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  undefined1 auStack_54 [12];
  undefined1 auStack_48 [12];
  undefined1 auStack_3c [12];
  undefined4 auStack_30 [12];
  
  pcVar11 = _GMath__3VFGlobalMath__A_exref + 0x18;
  puVar5 = auStack_30;
  for (iVar10 = 0xc; iVar10 != 0; iVar10 = iVar10 + -1) {
    *puVar5 = *(undefined4 *)pcVar11;
    pcVar11 = pcVar11 + 4;
    puVar5 = puVar5 + 1;
  }
  pfVar4 = (float *)___0FCoords__QAEAAV0_ABVFRotator___Z(param_2 + 0xe8);
  cVar3 = *(char *)(param_2 + 0x422);
  pfVar7 = afStack_84;
  for (iVar10 = 0xc; iVar10 != 0; iVar10 = iVar10 + -1) {
    *pfVar7 = *pfVar4;
    pfVar4 = pfVar4 + 1;
    pfVar7 = pfVar7 + 1;
  }
  if (cVar3 == '\0') {
    fVar12 = (float10)_appFrand__YAMXZ();
    fVar15 = (float10)_DAT_104355c0;
    fVar13 = (float10)_appFrand__YAMXZ();
    fStack_b8 = (float)((fVar13 - (float10)_DAT_104355c0) + (fVar13 - (float10)_DAT_104355c0));
    fVar13 = (float10)_appFrand__YAMXZ();
    fStack_d0 = *(float *)(param_2 + 0x247c) *
                (float)((fVar13 - (float10)_DAT_104355c0) + (fVar13 - (float10)_DAT_104355c0));
    fStack_cc = *(float *)(param_2 + 0x2480) * fStack_b8;
    fStack_c8 = *(float *)(param_2 + 0x2484) * (float)((fVar12 - fVar15) + (fVar12 - fVar15));
  }
  else if (cVar3 == '\x01') {
    fVar15 = (float10)_appFrand__YAMXZ();
    fStack_b8 = (float)((fVar15 - (float10)_DAT_104355c0) + (fVar15 - (float10)_DAT_104355c0));
    fStack_bc = *(float *)(param_2 + 0x2484);
    fStack_c4 = fStack_bc * fStack_60;
    fStack_c0 = fStack_5c * fStack_bc;
    fStack_bc = fStack_bc * fStack_58;
    fVar13 = (float10)_appFrand__YAMXZ();
    fVar15 = (float10)_DAT_104355c0;
    fVar14 = (float10)_appFrand__YAMXZ();
    fVar12 = (float10)_DAT_104355c0;
    fStack_a0 = *(float *)(param_2 + 0x247c);
    fStack_a8 = fStack_a0 * afStack_84[3];
    fStack_a4 = fStack_74 * fStack_a0;
    fStack_a0 = fStack_a0 * fStack_70;
    uVar6 = __DFVector__QBE_AV0_M_Z(&fStack_9c,fStack_b8);
    puVar17 = auStack_54;
    uVar8 = __DFVector__QBE_AV0_M_Z(auStack_48,(float)((fVar13 - fVar15) + (fVar13 - fVar15)));
    puVar16 = auStack_90;
    __DFVector__QBE_AV0_M_Z(auStack_b4,(float)((fVar14 - fVar12) + (fVar14 - fVar12)));
    __HFVector__QBE_AV0_ABV0__Z(puVar16,uVar8);
    pfVar4 = (float *)__HFVector__QBE_AV0_ABV0__Z(puVar17,uVar6);
    fStack_d0 = *pfVar4;
    fStack_cc = pfVar4[1];
    fStack_c8 = pfVar4[2];
  }
  else {
    fStack_d0 = *(float *)(param_2 + 0xdc);
    fStack_cc = *(float *)(param_2 + 0xe0);
    fStack_c8 = *(float *)(param_2 + 0xe4);
  }
  iVar10 = param_2 + 0x2470;
  puVar16 = auStack_b4;
  if ((*(byte *)(param_2 + 0x404) & 0x10) == 0) {
    pfVar4 = &fStack_d0;
    __HFVector__QBE_AV0_ABV0__Z(auStack_90,iVar10);
    puVar5 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(puVar16,pfVar4);
    *param_1 = *puVar5;
    param_1[1] = puVar5[1];
    param_1[2] = puVar5[2];
  }
  else {
    puVar5 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(puVar16,iVar10);
    *param_1 = *puVar5;
    param_1[1] = puVar5[1];
    param_1[2] = puVar5[2];
  }
  pfVar4 = &fStack_d0;
  puVar16 = auStack_b4;
  __HFVector__QBE_AV0_ABV0__Z(auStack_90,iVar10);
  puVar5 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(puVar16,pfVar4);
  *param_1 = *puVar5;
  param_1[1] = puVar5[1];
  param_1[2] = puVar5[2];
  if ((*(byte *)(param_2 + 0x464) & 1) != 0) {
    puVar5 = (undefined4 *)
             _TransformPointBy_FVector__QBE_AV1_ABVFCoords___Z(auStack_b4,param_2 + 0x434);
    *param_1 = *puVar5;
    param_1[1] = puVar5[1];
    param_1[2] = puVar5[2];
    uVar6 = __HFVector__QBE_AV0_ABV0__Z(auStack_b4,iVar10);
    pfVar4 = (float *)__GFVector__QBE_AV0_ABV0__Z(auStack_90,uVar6);
    fStack_d0 = *pfVar4;
    fStack_cc = pfVar4[1];
    fStack_c8 = pfVar4[2];
  }
  pfVar4 = (float *)(param_2 + 0x2488);
  if ((*(byte *)(param_2 + 0x128) & 2) == 0) {
    pfVar7 = (float *)__GFVector__QBE_AV0_ABV0__Z(auStack_b4,pfVar4);
    fStack_e8 = *pfVar7;
    fStack_e4 = pfVar7[1];
    fStack_e0 = pfVar7[2];
    fVar15 = (float10)_appFrand__YAMXZ();
    fStack_c4 = (float)(fVar15 * (float10)fStack_e8 + (float10)*pfVar4);
    fVar15 = (float10)_appFrand__YAMXZ();
    fStack_c0 = (float)(fVar15 * (float10)fStack_e4 + (float10)*(float *)(param_2 + 0x248c));
    fVar15 = (float10)_appFrand__YAMXZ();
    fVar1 = *(float *)(param_2 + 0x2490);
    param_1[3] = fStack_c4;
    param_1[4] = fStack_c0;
    fStack_bc = (float)(fVar15 * (float10)fStack_e0 + (float10)fVar1);
    param_1[5] = fStack_bc;
  }
  else {
    pfVar7 = (float *)__GFVector__QBE_AV0_ABV0__Z(auStack_b4,pfVar4);
    fStack_e8 = *pfVar7;
    fStack_e4 = pfVar7[1];
    fStack_e0 = pfVar7[2];
    fStack_a8 = fStack_e0 * fStack_60;
    fStack_a4 = fStack_5c * fStack_e0;
    fStack_a0 = fStack_e0 * fStack_58;
    fStack_c4 = fStack_e4 * fStack_6c;
    fStack_c0 = fStack_68 * fStack_e4;
    fStack_bc = fStack_e4 * fStack_64;
    fStack_9c = fStack_e8 * afStack_84[3];
    fStack_98 = fStack_74 * fStack_e8;
    fStack_94 = fStack_e8 * fStack_70;
    fVar15 = (float10)_appFrand__YAMXZ();
    uVar6 = __DFVector__QBE_AV0_M_Z(auStack_b4,(float)fVar15);
    puVar16 = auStack_90;
    fVar15 = (float10)_appFrand__YAMXZ(puVar16,uVar6);
    uVar8 = __DFVector__QBE_AV0_M_Z(auStack_48,(float)fVar15);
    puVar17 = auStack_54;
    fVar15 = (float10)_appFrand__YAMXZ(puVar17,uVar8);
    __DFVector__QBE_AV0_M_Z(auStack_3c,(float)fVar15);
    __HFVector__QBE_AV0_ABV0__Z(puVar17,uVar8);
    puVar5 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(puVar16,uVar6);
    param_1[3] = *puVar5;
    param_1[4] = puVar5[1];
    param_1[5] = puVar5[2];
  }
  if ((*(byte *)(param_2 + 0x24cc) & 4) != 0) {
    fVar15 = (float10)_appFrand__YAMXZ();
    param_1[3] = (float)(-(float10)fStack_d0 * (fVar15 * (float10)fStack_e8 + (float10)*pfVar4));
  }
  if ((*(byte *)(param_2 + 0x24cc) & 8) != 0) {
    fVar15 = (float10)_appFrand__YAMXZ();
    param_1[4] = (float)(-(float10)fStack_cc *
                        (fVar15 * (float10)fStack_e4 + (float10)*(float *)(param_2 + 0x248c)));
  }
  if ((*(byte *)(param_2 + 0x24cc) & 0x10) != 0) {
    fVar15 = (float10)_appFrand__YAMXZ();
    param_1[5] = (float)(-(float10)fStack_c8 *
                        (fVar15 * (float10)fStack_e0 + (float10)*(float *)(param_2 + 0x2490)));
  }
  fVar1 = *(float *)(param_2 + 0x24a4);
  fVar2 = *(float *)(param_2 + 0x24a0);
  fVar15 = (float10)_appFrand__YAMXZ();
  fVar1 = (float)(fVar15 * (float10)(fVar1 - fVar2) + (float10)*(float *)(param_2 + 0x24a0));
  param_1[7] = fVar1;
  param_1[8] = fVar1;
  param_1[9] = param_1[7];
  param_1[10] = param_1[8];
  fVar1 = (float)*(byte *)(param_2 + 0x24b8) / (float)_DAT_1042ce40;
  param_1[0xb] = fVar1;
  param_1[0xc] = fVar1;
  param_1[0xd] = fVar1;
  fVar1 = *(float *)(param_2 + 0x24b4);
  fVar2 = *(float *)(param_2 + 0x24b0);
  fVar15 = (float10)_appFrand__YAMXZ();
  param_1[6] = (float)(fVar15 * (float10)(fVar1 - fVar2) + (float10)*(float *)(param_2 + 0x24b0));
  if ((*(byte *)(param_2 + 0x41c) & 1) != 0) {
    uVar9 = _appRand__YAHXZ();
    uVar9 = uVar9 & 0x80000003;
    if ((int)uVar9 < 0) {
      uVar9 = (uVar9 - 1 | 0xfffffffc) + 1;
    }
    *(char *)((int)param_1 + 0x79) = (char)uVar9;
  }
  *(undefined1 *)((int)param_1 + 0x79) = 0;
  *(undefined1 *)(param_1 + 0x1e) = *(undefined1 *)(param_2 + 0x12d);
  param_1[0x1f] = 1;
  return;
}

