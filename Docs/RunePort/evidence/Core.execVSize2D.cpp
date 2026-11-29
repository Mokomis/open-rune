// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall UObject::execVSize2D(struct FFrame &,void * const) */

void __thiscall UObject::execVSize2D(UObject *this,FFrame *param_1,void *param_2)

{
  byte bVar1;
  float unaff_ESI;
  double dVar2;
  float *unaff_retaddr;
  undefined1 auStack_c [12];
  
                    /* 0x33d7  1678  ?execVSize2D@UObject@@QAEXAAUFFrame@@QAX@Z */
  bVar1 = **(byte **)(param_1 + 0xc);
  *(byte **)(param_1 + 0xc) = *(byte **)(param_1 + 0xc) + 1;
  (*(code *)(&GNatives)[bVar1])(param_1);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  dVar2 = appSqrt((double)((float)auStack_c * (float)auStack_c + unaff_ESI * unaff_ESI));
  *unaff_retaddr = (float)dVar2;
  return;
}

