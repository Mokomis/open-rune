// Ghidra pseudocode, not buildable original source.

/* public: virtual void __thiscall UALAudioSubsystem::StopAllSound(void) */

void __thiscall UALAudioSubsystem::StopAllSound(UALAudioSubsystem *this)

{
  int iVar1;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
                    /* 0x4470  28  ?StopAllSound@UALAudioSubsystem@@UAEXXZ */
  puStack_c = &LAB_10005bb0;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  local_8 = 0;
  for (iVar1 = 0; iVar1 < *(int *)(this + 0x58); iVar1 = iVar1 + 1) {
    StopSound(this,iVar1);
  }
  ExceptionList = local_10;
  return;
}

