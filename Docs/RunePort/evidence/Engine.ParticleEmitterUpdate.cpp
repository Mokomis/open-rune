// Focused Ghidra 12.1.4 recovery; analyst-defined function entry, not REA evidence.
// Original Engine.dll SHA-256: 41458bac7e717a57effbe45d9351664ab79d72d7b821c3103018d057b7c585d0
// Entry: 103a32b0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ParticleEmitterUpdate(int param_1,float param_2,code *param_3)

{
  undefined4 uVar1;
  uint uVar2;
  float *pfVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float *pfVar7;
  int iStack_a0;
  float fStack_98;
  float fStack_94;
  undefined1 auStack_78 [12];
  undefined1 auStack_6c [12];
  undefined1 auStack_60 [12];
  undefined1 auStack_54 [12];
  undefined1 auStack_48 [12];
  undefined1 auStack_3c [12];
  undefined1 auStack_30 [12];
  undefined1 auStack_24 [12];
  undefined1 auStack_18 [12];
  undefined1 auStack_c [12];
  
  fStack_98 = 0.0;
  fStack_94 = 0.0;
  if ((*(byte *)(param_1 + 0x24bc) & 1) != 0) {
    fStack_98 = (float)*(byte *)(param_1 + 0x24b8) / (float)_DAT_1042ce40;
    fStack_94 = (float)*(byte *)(param_1 + 0x24b9) / (float)_DAT_1042ce40;
  }
  pfVar7 = (float *)(param_1 + 0x470);
  iStack_a0 = 0;
  if (*(char *)(param_1 + 0x408) != '\0') {
    do {
      if (pfVar7[0x1f] != 0.0) {
        fVar5 = 1.0 - pfVar7[6] / *(float *)(param_1 + 0x24b4);
        if ((*(byte *)(param_1 + 0x24bc) & 1) != 0) {
          fVar6 = (fStack_94 - fStack_98) * fVar5 + fStack_98;
          pfVar7[0xb] = fVar6;
          pfVar7[0xc] = fVar6;
          pfVar7[0xd] = fVar6;
        }
        if (*(float *)(param_1 + 0x24a8) != 0.0) {
          pfVar7[7] = pfVar7[9] + fVar5 * (*(float *)(param_1 + 0x24a8) * pfVar7[9] - pfVar7[9]);
        }
        if (*(float *)(param_1 + 0x24ac) != 0.0) {
          pfVar7[8] = pfVar7[10] + (*(float *)(param_1 + 0x24ac) * pfVar7[10] - pfVar7[10]) * fVar5;
        }
        uVar1 = __DFVector__QBE_AV0_M_Z(auStack_60,param_2);
        __YFVector__QAE_AV0_ABV0__Z(auStack_78,uVar1);
        uVar2 = *(uint *)(param_1 + 0x24bc) >> 1 & 1;
        if ((uVar2 != 0) || ((*(byte *)(param_1 + 0x24c4) & 1) != 0)) {
          if (uVar2 != 0) {
            uVar1 = __DFVector__QBE_AV0_M_Z(auStack_30,*(undefined4 *)(param_1 + 0x24c0));
            __YFVector__QAE_AV0_ABV0__Z(auStack_48,uVar1);
          }
          if ((*(byte *)(param_1 + 0x24c4) & 1) != 0) {
            uVar1 = __DFVector__QBE_AV0_M_Z(auStack_18,*(undefined4 *)(param_1 + 0x24c8));
            __YFVector__QAE_AV0_ABV0__Z(auStack_6c,uVar1);
          }
          uVar1 = __DFVector__QBE_AV0_M_Z(auStack_54,param_2);
          __YFVector__QAE_AV0_ABV0__Z(auStack_3c,uVar1);
        }
        if (0.0 < pfVar7[6]) {
          fVar5 = pfVar7[6] - param_2;
          pfVar7[6] = fVar5;
          if (fVar5 < 0.0 != (fVar5 == 0.0)) {
            if ((*(byte *)(param_1 + 0x24cc) & 2) == 0) {
              (*param_3)(pfVar7,param_1);
            }
            else {
              pfVar7[0x1f] = 0.0;
            }
          }
        }
        if ((*(byte *)(param_1 + 0x24cc) & 0x20) != 0) {
          if ((*(byte *)(param_1 + 0x404) & 0x10) == 0) {
            uVar1 = __HFVector__QBE_AV0_ABV0__Z(auStack_24,param_1 + 0x2470);
            pfVar3 = (float *)__GFVector__QBE_AV0_ABV0__Z(auStack_c,uVar1);
            fVar5 = *pfVar3;
            fVar6 = pfVar3[1];
            fVar4 = pfVar3[2];
          }
          else {
            fVar5 = *pfVar7;
            fVar6 = pfVar7[1];
            fVar4 = pfVar7[2];
          }
          if (fVar4 < 0.0) {
            fVar4 = -fVar4;
          }
          if ((*(float *)(param_1 + 500) < fVar4) ||
             (*(float *)(param_1 + 0x1f0) * *(float *)(param_1 + 0x1f0) <
              fVar5 * fVar5 + fVar6 * fVar6)) {
            if ((*(byte *)(param_1 + 0x24cc) & 2) == 0) {
              (*param_3)(pfVar7,param_1);
            }
            else {
              pfVar7[0x1f] = 0.0;
            }
          }
        }
        if (((*(uint *)(param_1 + 0x24cc) & 1) != 0) &&
           ((*(byte *)(*(int *)(param_1 + 0x94) + 0x48c) & 2) == 0)) {
          if ((*(uint *)(param_1 + 0x24cc) & 2) == 0) {
            (*param_3)(pfVar7,param_1);
          }
          else {
            pfVar7[0x1f] = 0.0;
          }
        }
      }
      iStack_a0 = iStack_a0 + 1;
      pfVar7 = pfVar7 + 0x20;
    } while (iStack_a0 < (int)(uint)*(byte *)(param_1 + 0x408));
  }
  return;
}

