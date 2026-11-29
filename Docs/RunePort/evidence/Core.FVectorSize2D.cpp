// Ghidra pseudocode, not buildable original source.

/* public: float __thiscall FVector::Size2D(void)const  */

float __thiscall FVector::Size2D(FVector *this)

{
  double dVar1;
  
                    /* 0x1bd6  1238  ?Size2D@FVector@@QBEMXZ */
  dVar1 = appSqrt((double)(*(float *)this * *(float *)this +
                          *(float *)(this + 4) * *(float *)(this + 4)));
  return (float)dVar1;
}

