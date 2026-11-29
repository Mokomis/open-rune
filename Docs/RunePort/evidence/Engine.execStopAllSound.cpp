// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execStopAllSound(struct FFrame &,void * const) */

void __thiscall AActor::execStopAllSound(AActor *this,FFrame *param_1,void *param_2)

{
  int *piVar1;
  
                    /* 0x4e58  2256  ?execStopAllSound@AActor@@QAEXAAUFFrame@@QAX@Z */
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  piVar1 = *(int **)(*(int *)(*(int *)(this + 0x68) + 0x40) + 0x4c);
  if (piVar1 != (int *)0x0) {
    (**(code **)(*piVar1 + 0x90))();
  }
  return;
}

