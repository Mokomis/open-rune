// Focused Ghidra 12.1.4 recovery; analyst-defined function entry, not REA evidence.
// Original Engine.dll SHA-256: 41458bac7e717a57effbe45d9351664ab79d72d7b821c3103018d057b7c585d0
// Entry: 103a2150

void ParticleEmitterTick(int param_1,float param_2)

{
  code *pcVar1;
  float fVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  
  if (*(float *)(param_1 + 0x24d0) <= 0.0) {
    if (*(float *)(param_1 + 0x424) != 0.0) {
      fVar2 = *(float *)(param_1 + 0x42c) - param_2;
      *(float *)(param_1 + 0x42c) = fVar2;
      if (fVar2 < 0.0 != (fVar2 == 0.0)) {
        (**(code **)((uint)*(byte *)(param_1 + 0x420) * 0x10 + 0x1049f710))(param_1);
      }
    }
    if ((*(byte *)(param_1 + 0x404) & 4) != 0) {
      iVar4 = 0;
      if (*(char *)(param_1 + 0x408) != '\0') {
        piVar3 = (int *)(param_1 + 0x4ec);
        do {
          if (*piVar3 != 0) {
            return;
          }
          iVar4 = iVar4 + 1;
          piVar3 = piVar3 + 0x20;
        } while (iVar4 < (int)(uint)*(byte *)(param_1 + 0x408));
      }
      if (*(int *)_GIsEditor__3HA_exref == 0) {
        (**(code **)(**(int **)(param_1 + 0x68) + 0x94))(param_1,0);
      }
    }
    if (0.0 < *(float *)(param_1 + 0x428)) {
      param_2 = *(float *)(param_1 + 0x428) - param_2;
      *(float *)(param_1 + 0x428) = param_2;
      if (param_2 < 0.0 != (param_2 == 0.0)) {
        (**(code **)(**(int **)(param_1 + 0x68) + 0x94))(param_1,0);
        return;
      }
    }
  }
  else {
    param_2 = *(float *)(param_1 + 0x24d0) - param_2;
    *(float *)(param_1 + 0x24d0) = param_2;
    if (param_2 < 0.0 != (param_2 == 0.0)) {
      iVar5 = 0;
      iVar4 = param_1 + 0x470;
      if (*(char *)(param_1 + 0x408) != '\0') {
        do {
          pcVar1 = *(code **)((uint)*(byte *)(param_1 + 0x420) * 0x10 + 0x1049f718);
          if (pcVar1 != (code *)0x0) {
            (*pcVar1)(iVar4,param_1);
          }
          iVar5 = iVar5 + 1;
          iVar4 = iVar4 + 0x80;
        } while (iVar5 < (int)(uint)*(byte *)(param_1 + 0x408));
      }
      return;
    }
  }
  return;
}

