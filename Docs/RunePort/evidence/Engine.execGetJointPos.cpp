// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execGetJointPos(struct FFrame &,void * const) */

void __thiscall AActor::execGetJointPos(AActor *this,FFrame *param_1,void *param_2)

{
  USkelModel *this_00;
  FOutputDevice *this_01;
  undefined4 *puVar1;
  uint uStack_3c;
  AActor aAStack_2c [20];
  int iStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x29b9  2182  ?execGetJointPos@AActor@@QAEXAAUFFrame@@QAX@Z */
  puStack_c = &LAB_1041d960;
  pvStack_10 = ExceptionList;
  uStack_3c = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_3c;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  iStack_18 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&iStack_18);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  this_00 = *(USkelModel **)(this + 0x268);
  if (this_00 == (USkelModel *)0x0) {
    *(undefined4 *)param_2 = *(undefined4 *)(this + 0xdc);
    *(undefined4 *)((int)param_2 + 4) = *(undefined4 *)(this + 0xe0);
    *(undefined4 *)((int)param_2 + 8) = *(undefined4 *)(this + 0xe4);
    ExceptionList = pvStack_10;
    return;
  }
  if ((iStack_18 < *(int *)(this_00 + 0x58)) && (-1 < iStack_18)) {
    puVar1 = (undefined4 *)USkelModel::GetJointPos(this_00,aAStack_2c,(int)this);
    *(undefined4 *)param_2 = *puVar1;
    *(undefined4 *)((int)param_2 + 4) = puVar1[1];
    *(undefined4 *)((int)param_2 + 8) = puVar1[2];
    ExceptionList = pvStack_10;
    return;
  }
  *(undefined4 *)param_2 = *(undefined4 *)(this + 0xdc);
  *(undefined4 *)((int)param_2 + 4) = *(undefined4 *)(this + 0xe0);
  this_01 = *(FOutputDevice **)(this + 0xe4);
  *(FOutputDevice **)((int)param_2 + 8) = this_01;
  FOutputDevice::Logf(this_01,(wchar_t *)param_1);
  ExceptionList = pvStack_10;
  return;
}

