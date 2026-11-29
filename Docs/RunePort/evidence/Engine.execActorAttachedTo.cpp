// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execActorAttachedTo(struct FFrame &,void * const) */

void __thiscall AActor::execActorAttachedTo(AActor *this,FFrame *param_1,void *param_2)

{
  FOutputDevice *extraout_ECX;
  FOutputDevice *this_00;
  uint uStack_30;
  FOutputDevice *pFStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x4df9  2114  ?execActorAttachedTo@AActor@@QAEXAAUFFrame@@QAX@Z */
  puStack_c = &LAB_1041db10;
  pvStack_10 = ExceptionList;
  uStack_30 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_30;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  pFStack_18 = (FOutputDevice *)0x0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&pFStack_18);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  this_00 = extraout_ECX;
  if (((*(int *)(this + 0x268) != 0) &&
      (this_00 = pFStack_18, (int)pFStack_18 < *(int *)(*(int *)(this + 0x268) + 0x58))) &&
     (-1 < (int)pFStack_18)) {
    *(undefined4 *)param_2 = *(undefined4 *)(this + (int)pFStack_18 * 4 + 0x334);
    ExceptionList = pvStack_10;
    return;
  }
  FOutputDevice::Logf(this_00,(wchar_t *)param_1);
  ExceptionList = pvStack_10;
  return;
}

