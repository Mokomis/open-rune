// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execRelease(struct FFrame &,void * const) */

void __thiscall AActor::execRelease(AActor *this,FFrame *param_1,void *param_2)

{
                    /* 0x2f2c  2236  ?execRelease@AActor@@QAEXAAUFFrame@@QAX@Z */
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  if (*(int *)(*(int *)(this + 0xc) + 0x24) == 0x180) {
    *(undefined4 *)(this + 0xac) = 0xbf800000;
  }
  return;
}

