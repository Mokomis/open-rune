// Ghidra pseudocode, not buildable original source.

/* public: int __thiscall APawn::Reachable(class FVector,float,class AActor *) */

int __thiscall
APawn::Reachable(APawn *this,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5,undefined4 param_6)

{
  APawn AVar1;
  int iVar2;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x2d4c  1635  ?Reachable@APawn@@QAEHVFVector@@MPAVAActor@@@Z */
  puStack_c = &LAB_1041c7a0;
  pvStack_10 = ExceptionList;
  uStack_8 = 0;
  if ((*(byte *)(*(int *)(this + 0x94) + 0x48c) & 2) == 0) {
    AVar1 = this[0x30];
    if ((AVar1 != (APawn)0x1) && (AVar1 != (APawn)0x3)) {
      if (AVar1 == (APawn)0x4) {
        ExceptionList = &pvStack_10;
        iVar2 = flyReachable(this,param_2,param_3,param_4,param_5,0,param_6);
        ExceptionList = pvStack_10;
        return iVar2;
      }
      return 0;
    }
    ExceptionList = &pvStack_10;
    iVar2 = walkReachable(this,param_2,param_3,param_4,param_5,0,param_6);
    if (iVar2 == 0) {
      iVar2 = jumpReachable(this,param_2,param_3,param_4,param_5,0,param_6);
      ExceptionList = pvStack_10;
      return iVar2;
    }
  }
  else {
    ExceptionList = &pvStack_10;
    iVar2 = swimReachable(this,param_2,param_3,param_4,param_5,0,param_6);
  }
  ExceptionList = pvStack_10;
  return iVar2;
}

