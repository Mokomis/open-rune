// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execSleep(struct FFrame &,void * const) */

void __thiscall AActor::execSleep(AActor *this,FFrame *param_1,void *param_2)

{
  undefined4 uStack_4;
  
                    /* 0x3a21  2254  ?execSleep@AActor@@QAEXAAUFFrame@@QAX@Z */
  uStack_4 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_4);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  *(undefined4 *)(*(int *)(this + 0xc) + 0x24) = 0x180;
  *(undefined4 *)(this + 0xac) = uStack_4;
  return;
}

