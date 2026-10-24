// Ghidra pseudocode, not buildable original source.

void FUN_103b1930(int param_1,int *param_2)

{
  int iVar1;
  ulong uVar2;
  ALevelInfo *pAVar3;
  FVector *this;
  int in_ECX;
  int iVar4;
  int *piVar5;
  float fVar6;
  float unaff_retaddr;
  FVector local_c [12];
  
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  piVar5 = (int *)(*(int *)(in_ECX + 0x68) + 0x112c);
  uVar2 = appCycles();
  *piVar5 = *piVar5 - uVar2;
  iVar4 = 0;
  pAVar3 = ULevel::GetLevelInfo(*(ULevel **)(in_ECX + 0x68));
  for (iVar1 = *(int *)(pAVar3 + 0x66c); iVar1 != 0; iVar1 = *(int *)(iVar1 + 0x518)) {
    this = (FVector *)FVector::operator-((FVector *)(iVar1 + 0xdc),local_c);
    fVar6 = FVector::SizeSquared(this);
    if (fVar6 < unaff_retaddr) {
      iVar4 = iVar1;
      unaff_retaddr = fVar6;
    }
  }
  piVar5 = (int *)(*(int *)(in_ECX + 0x68) + 0x112c);
  uVar2 = appCycles();
  *piVar5 = *piVar5 + (uVar2 - 0x22);
  *param_2 = iVar4;
  return;
}

