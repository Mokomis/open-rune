// Focused Ghidra 12.1.4 recovery; analyst-defined function entry, not REA evidence.
// Original Engine.dll SHA-256: 41458bac7e717a57effbe45d9351664ab79d72d7b821c3103018d057b7c585d0
// Entry: 103a2f70

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ParticleBeamInit(int param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  float fVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  undefined1 *puVar7;
  undefined1 auStack_c [12];
  
  iVar6 = 0;
  fVar3 = (float)*(byte *)(param_1 + 0x24b8) / (float)_DAT_1042ce40;
  if (*(char *)(param_1 + 0x408) != '\0') {
    puVar7 = (undefined1 *)(param_1 + 0x4e8);
    do {
      *(undefined4 *)(puVar7 + 4) = 1;
      uVar1 = *(undefined1 *)(param_1 + 0x12d);
      *(float *)(puVar7 + -0x4c) = fVar3;
      *puVar7 = uVar1;
      *(float *)(puVar7 + -0x48) = fVar3;
      *(float *)(puVar7 + -0x44) = fVar3;
      *(undefined4 *)(puVar7 + -0x6c) = 0;
      *(undefined4 *)(puVar7 + -0x68) = 0;
      *(undefined4 *)(puVar7 + -100) = 0;
      puVar5 = (undefined4 *)__HFVector__QBE_AV0_ABV0__Z(auStack_c,param_1 + 0x2470);
      *(undefined4 *)(puVar7 + -0x78) = *puVar5;
      *(undefined4 *)(puVar7 + -0x74) = puVar5[1];
      uVar2 = puVar5[2];
      *(undefined4 *)(puVar7 + -0x5c) = 0x3f800000;
      *(undefined4 *)(puVar7 + -0x58) = 0x3f800000;
      *(undefined4 *)(puVar7 + -0x70) = uVar2;
      puVar7[1] = 0;
      *(undefined4 *)(puVar7 + -0x60) = *(undefined4 *)(param_1 + 0x24b4);
      iVar6 = iVar6 + 1;
      puVar7 = puVar7 + 0x80;
    } while (iVar6 < (int)(uint)*(byte *)(param_1 + 0x408));
  }
  uVar4 = _DAT_10442ce8;
  uVar2 = _DAT_10442ce4;
  iVar6 = 0;
  if (*(char *)(param_1 + 0x24fc) != '\0') {
    puVar5 = (undefined4 *)(param_1 + 0x52c);
    do {
      puVar5[-0x21] = 0;
      puVar5[-0x20] = 0;
      iVar6 = iVar6 + 1;
      puVar5[-0x1f] = uVar4;
      puVar5[-0x1e] = 0x3f800000;
      puVar5[-1] = uVar4;
      *puVar5 = 0;
      puVar5[1] = uVar2;
      puVar5[2] = 0x3f800000;
      puVar5[0x1f] = uVar2;
      puVar5[0x20] = 0;
      puVar5[0x21] = 0x3f800000;
      puVar5[0x22] = 0x3f800000;
      puVar5 = puVar5 + 0x60;
    } while (iVar6 < (int)(uint)*(byte *)(param_1 + 0x24fc));
  }
  *(uint *)(param_1 + 0x404) = *(uint *)(param_1 + 0x404) | 1;
  return;
}

