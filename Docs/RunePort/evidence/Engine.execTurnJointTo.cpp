// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execTurnJointTo(struct FFrame &,void * const) */

void __thiscall AActor::execTurnJointTo(AActor *this,FFrame *param_1,void *param_2)

{
  USkelModel *this_00;
  uint uStack_3c;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  int iStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x2ec3  2271  ?execTurnJointTo@AActor@@QAEXAAUFFrame@@QAX@Z */
  puStack_c = &LAB_1041da20;
  pvStack_10 = ExceptionList;
  uStack_3c = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_3c;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  iStack_18 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&iStack_18);
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_2c);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  this_00 = *(USkelModel **)(this + 0x268);
  if (((this_00 != (USkelModel *)0x0) && (iStack_18 < *(int *)(this_00 + 0x58))) && (-1 < iStack_18)
     ) {
    USkelModel::TurnJointTo(this_00,iStack_18,uStack_2c,uStack_28,uStack_24,this);
    ExceptionList = pvStack_10;
    return;
  }
  FOutputDevice::Logf((FOutputDevice *)this_00,(wchar_t *)param_1);
  ExceptionList = pvStack_10;
  return;
}

