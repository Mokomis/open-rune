// Focused Ghidra 12.1.4 recovery; analyst-defined function entry, not REA evidence.
// Original Engine.dll SHA-256: 41458bac7e717a57effbe45d9351664ab79d72d7b821c3103018d057b7c585d0
// Entry: 103a2070

void ParticleEmitterInit(int param_1)

{
  code *pcVar1;
  int iVar2;
  int iVar3;
  float10 fVar4;
  
  if (0.0 < *(float *)(param_1 + 0x24d0)) {
    *(uint *)(param_1 + 0x404) = *(uint *)(param_1 + 0x404) | 1;
    *(uint *)(param_1 + 0x464) = *(uint *)(param_1 + 0x464) & 0xfffffffe;
  }
  iVar2 = 0;
  iVar3 = param_1 + 0x470;
  if (*(char *)(param_1 + 0x408) != '\0') {
    do {
      pcVar1 = *(code **)((uint)*(byte *)(param_1 + 0x420) * 0x10 + 0x1049f718);
      if (pcVar1 != (code *)0x0) {
        if (0.0 < *(float *)(param_1 + 0x24d0)) {
          *(undefined4 *)(iVar3 + 0x7c) = 0;
        }
        else {
          (*pcVar1)(iVar3,param_1);
        }
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + 0x80;
    } while (iVar2 < (int)(uint)*(byte *)(param_1 + 0x408));
  }
  *(uint *)(param_1 + 0x404) = *(uint *)(param_1 + 0x404) | 1;
  *(uint *)(param_1 + 0x464) = *(uint *)(param_1 + 0x464) & 0xfffffffe;
  if (*(float *)(param_1 + 0x424) != 0.0) {
    fVar4 = (float10)_appFrand__YAMXZ();
    *(float *)(param_1 + 0x42c) =
         (float)(fVar4 * (float10)*(float *)(param_1 + 0x424) + (float10)*(float *)(param_1 + 0x424)
                );
  }
  return;
}

