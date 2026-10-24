// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall APawn::execNearestNavPoint(struct FFrame &,void * const) */

void __thiscall APawn::execNearestNavPoint(APawn *this,FFrame *param_1,void *param_2)

{
  int iVar1;
  ulong uVar2;
  ALevelInfo *pAVar3;
  FVector *this_00;
  int iVar4;
  float fVar5;
  float unaff_retaddr;
  FVector aFStack_c [12];
  
                    /* 0x4c5f  2213  ?execNearestNavPoint@APawn@@QAEXAAUFFrame@@QAX@Z */
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  iVar1 = *(int *)(this + 0x68);
  uVar2 = appCycles();
  *(int *)(iVar1 + 0x112c) = *(int *)(iVar1 + 0x112c) - uVar2;
  iVar4 = 0;
  pAVar3 = ULevel::GetLevelInfo(*(ULevel **)(this + 0x68));
  for (iVar1 = *(int *)(pAVar3 + 0x66c); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x518)) {
    this_00 = (FVector *)FVector::operator-((FVector *)(iVar1 + 0xdc),aFStack_c);
    fVar5 = FVector::SizeSquared(this_00);
    if (fVar5 < unaff_retaddr) {
      iVar4 = iVar1;
      unaff_retaddr = fVar5;
    }
  }
  iVar1 = *(int *)(this + 0x68);
  uVar2 = appCycles();
  *(int *)(iVar1 + 0x112c) = *(int *)(iVar1 + 0x112c) + (uVar2 - 0x22);
  *(int *)param_2 = iVar4;
  return;
}

