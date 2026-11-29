// Ghidra pseudocode; not original, buildable C++ source.

/* public: void __thiscall ARopePoint::execRopePointTick(struct FFrame &,void * const) */

void __thiscall ARopePoint::execRopePointTick(ARopePoint *this,FFrame *param_1,void *param_2)

{
  uint uStack_30;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x10e1  63  ?execRopePointTick@ARopePoint@@QAEXAAUFFrame@@QAX@Z */
  puStack_c = &LAB_100291b0;
  pvStack_10 = ExceptionList;
  uStack_30 = DAT_10034180 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_30;
  ExceptionList = &pvStack_10;
  uStack_18 = 0;
  uStack_8 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_18);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  ExceptionList = pvStack_10;
  return;
}

