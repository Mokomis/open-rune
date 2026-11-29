// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execWaitForRelease(struct FFrame &,void * const) */

void __thiscall AActor::execWaitForRelease(AActor *this,FFrame *param_1,void *param_2)

{
                    /* 0x4525  2281  ?execWaitForRelease@AActor@@QAEXAAUFFrame@@QAX@Z */
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  *(undefined4 *)(*(int *)(this + 0xc) + 0x24) = 0x180;
  *(undefined4 *)(this + 0xac) = 0x461c3c00;
  return;
}

