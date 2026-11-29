// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execPollSleep(struct FFrame &,void * const) */

void __thiscall AActor::execPollSleep(AActor *this,FFrame *param_1,void *param_2)

{
  float fVar1;
  float fVar2;
  
                    /* 0x5957  2229  ?execPollSleep@AActor@@QAEXAAUFFrame@@QAX@Z */
  fVar1 = *(float *)param_2;
  fVar2 = *(float *)(this + 0xac) - fVar1;
  *(float *)(this + 0xac) = fVar2;
  if (fVar2 < fVar1 * 0.5) {
    *(undefined4 *)(*(int *)(this + 0xc) + 0x24) = 0;
  }
  return;
}

