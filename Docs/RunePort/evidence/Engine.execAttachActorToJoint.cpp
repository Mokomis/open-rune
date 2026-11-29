// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execAttachActorToJoint(struct FFrame &,void * const) */

void __thiscall AActor::execAttachActorToJoint(AActor *this,FFrame *param_1,void *param_2)

{
  FFrame *this_00;
  FOutputDevice *extraout_ECX;
  FOutputDevice *this_01;
  uint uStack_30;
  int iStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x2531  2119  ?execAttachActorToJoint@AActor@@QAEXAAUFFrame@@QAX@Z */
  this_00 = param_1;
  puStack_c = &LAB_1041dab0;
  pvStack_10 = ExceptionList;
  uStack_30 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_30;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  iStack_18 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&iStack_18);
  param_1 = (FFrame *)0x0;
  FFrame::Step(this_00,*(UObject **)(this_00 + 8),&param_1);
  *(int *)(this_00 + 0xc) = *(int *)(this_00 + 0xc) + 1;
  this_01 = extraout_ECX;
  if (((*(int *)(this + 0x268) == 0) ||
      (this_01 = (FOutputDevice *)param_1, *(int *)(*(int *)(this + 0x268) + 0x58) <= (int)param_1))
     || ((int)param_1 < 0)) {
    FOutputDevice::Logf(this_01,(wchar_t *)this_00);
  }
  else if (iStack_18 != 0) {
    *(int *)(this + (int)param_1 * 4 + 0x334) = iStack_18;
    *(uint *)(iStack_18 + 0x1b4) = *(uint *)(iStack_18 + 0x1b4) | 0x2000;
    *(AActor **)(iStack_18 + 0x1b8) = this;
    *(undefined1 *)(iStack_18 + 0x1bc) = param_1._0_1_;
    ExceptionList = pvStack_10;
    return;
  }
  ExceptionList = pvStack_10;
  return;
}

