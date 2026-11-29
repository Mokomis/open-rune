// Ghidra pseudocode, not buildable original source.

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: unsigned long __thiscall APawn::eventGrabEdge(float,class FVector) */

ulong __thiscall
APawn::eventGrabEdge
          (APawn *this,undefined4 param_1,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  int iVar1;
  UFunction *pUVar2;
  ulong unaff_ESI;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
                    /* 0x4d9f  2031  ?eventGrabEdge@APawn@@QAEKMVFVector@@@Z */
  uStack_14 = param_1;
  iVar1 = *(int *)this;
  uStack_10 = param_3;
  uStack_c = param_4;
  uStack_8 = param_5;
  uStack_4 = 0;
  pUVar2 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_GrabEdge,0,&uStack_14,0);
  (**(code **)(iVar1 + 0x10))(pUVar2);
  return unaff_ESI;
}

