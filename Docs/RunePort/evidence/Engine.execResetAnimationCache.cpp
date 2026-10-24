// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execResetAnimationCache(struct FFrame &,void * const) */

void __thiscall AActor::execResetAnimationCache(AActor *this,FFrame *param_1,void *param_2)

{
  uint uStack_30;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x11a9  2239  ?execResetAnimationCache@AActor@@QAEXAAUFFrame@@QAX@Z */
  puStack_c = &LAB_1041db40;
  pvStack_10 = ExceptionList;
  uStack_30 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_30;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  uStack_18 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_18);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  if (*(USkelModel **)(this + 0x268) == (USkelModel *)0x0) {
    FOutputDevice::Logf((FOutputDevice *)0x0,(wchar_t *)param_1);
    ExceptionList = pvStack_10;
    return;
  }
  USkelModel::UpdateSkeletonToAbsoluteFrame(*(USkelModel **)(this + 0x268),uStack_18,0,this);
  ExceptionList = pvStack_10;
  return;
}

