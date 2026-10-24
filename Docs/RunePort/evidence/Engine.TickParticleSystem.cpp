// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AParticleSystem::TickParticleSystem(float) */

void __thiscall AParticleSystem::TickParticleSystem(AParticleSystem *this,float param_1)

{
  float fVar1;
  ALevelInfo *pAVar2;
  int iVar3;
  uint uVar4;
  wchar_t *pwVar5;
  
                    /* 0x2b94  1907  ?TickParticleSystem@AParticleSystem@@QAEXM@Z */
  fVar1 = *(float *)(this + 0x46c);
  uVar4 = (uint)(byte)this[0x420];
  *(float *)(this + 0x46c) = fVar1 + param_1;
  *(float *)(this + 0x468) = fVar1 + param_1;
  if (this[0x408] != (AParticleSystem)0x0) {
    if (0x40 < (byte)this[0x408]) {
      this[0x408] = (AParticleSystem)0x40;
    }
    if ((((byte)this[0x404] & 1) == 0) && ((code *)(&PTR_LAB_1049f710)[uVar4 * 4] != (code *)0x0)) {
      if (((byte)this[0x281c] & 1) == 0) {
        (*(code *)(&PTR_LAB_1049f710)[uVar4 * 4])(this);
      }
      else {
        eventSystemInit(this);
      }
    }
    pwVar5 = L"";
    pAVar2 = ULevel::GetLevelInfo(*(ULevel **)(this + 0x68));
    iVar3 = FString::operator==((FString *)(pAVar2 + 0x5e4),pwVar5);
    if (iVar3 != 0) {
      if (((byte)this[0x281c] & 2) == 0) {
        if ((code *)(&PTR_LAB_1049f714)[uVar4 * 4] != (code *)0x0) {
          (*(code *)(&PTR_LAB_1049f714)[uVar4 * 4])(this,param_1);
        }
      }
      else {
        eventSystemTick(this,param_1);
      }
      if (((byte)this[0x281c] & 4) != 0) {
        eventParticleTick(this,param_1);
        return;
      }
      if ((code *)(&PTR_LAB_1049f71c)[uVar4 * 4] != (code *)0x0) {
        (*(code *)(&PTR_LAB_1049f71c)[uVar4 * 4])(this,param_1,(&PTR_LAB_1049f718)[uVar4 * 4]);
      }
    }
  }
  return;
}

