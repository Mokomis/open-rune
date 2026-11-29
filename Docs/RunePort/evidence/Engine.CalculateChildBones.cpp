// Ghidra pseudocode, not buildable original source.

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* private: void __thiscall USkelModel::CalculateChildBones(int,class FCoords) */

void __thiscall USkelModel::CalculateChildBones(USkelModel *this,int param_1)

{
  int *piVar1;
  FScale *pFVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *puVar7;
  FRotator *pFVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  int unaff_ESI;
  int iVar12;
  FCoords *pFVar13;
  undefined4 auStack_68 [10];
  undefined4 uStack_40;
  undefined4 uStack_18;
  FCoords aFStack_14 [12];
  int iStack_8;
  FCoords aFStack_4 [4];
  
                    /* 0x420a  898  ?CalculateChildBones@USkelModel@@AAEXHVFCoords@@@Z */
  iVar12 = param_1 * 0x2c;
  puVar11 = (undefined4 *)(param_1 * 0xa0 + *DAT_105d9448);
  FVector::operator-=((FVector *)&stack0x00000008,(FVector *)&uStack_18);
  iVar9 = *(int *)(*(int *)(this + 0x90) + param_1 * 0x8c);
  if (iVar9 == -1) {
    iVar9 = *(int *)(DAT_105d9440 + 0xec);
    iVar3 = *(int *)(iVar12 + 0x10 + DAT_105d96c8);
    iVar10 = *(int *)(DAT_105d9440 + 0xf0);
    iVar4 = *(int *)(iVar12 + 0x14 + DAT_105d96c8);
    iVar5 = *(int *)(this + 0x7c);
    iVar6 = *(int *)(this + 0x80);
    puVar11[3] = *(int *)(this + 0x78) +
                 *(int *)(DAT_105d9440 + 0xe8) + *(int *)(iVar12 + 0xc + DAT_105d96c8);
    puVar11[4] = iVar5 + iVar9 + iVar3;
    puVar11[5] = iVar6 + iVar10 + iVar4;
  }
  else {
    iVar3 = *(int *)(iVar12 + 0x14 + DAT_105d96c8);
    piVar1 = (int *)(iVar9 * 0xa0 + 0xc + *DAT_105d9448);
    iVar9 = *(int *)(iVar12 + 0x10 + DAT_105d96c8);
    iVar10 = piVar1[1];
    iVar4 = piVar1[2];
    puVar11[3] = *(int *)(iVar12 + 0xc + DAT_105d96c8) + *piVar1;
    puVar11[4] = iVar9 + iVar10;
    puVar11[5] = iVar3 + iVar4;
  }
  puVar7 = (undefined4 *)FRotator::Reduce((FRotator *)(puVar11 + 3));
  puVar11[3] = *puVar7;
  puVar11[4] = puVar7[1];
  uStack_18 = 0;
  puVar11[5] = puVar7[2];
  uStack_40 = 0x103decc3;
  puVar7 = (undefined4 *)FVector::TransformPointBy((FVector *)&stack0xffffffe0,aFStack_14);
  *puVar11 = *puVar7;
  puVar11[1] = puVar7[1];
  puVar11[2] = puVar7[2];
  if (((puVar11[0x25] == DAT_105d944c) && (puVar11[0x26] == DAT_105d9450)) &&
     (puVar11[0x27] == DAT_105d9454)) {
    pFVar8 = (FRotator *)(iVar12 + 0xc + DAT_105d96c8);
    if (((*(int *)(iVar12 + 0xc + DAT_105d96c8) == DAT_105d944c) &&
        (*(int *)(pFVar8 + 4) == DAT_105d9450)) && (*(int *)(pFVar8 + 8) == DAT_105d9454))
    goto LAB_103ded57;
  }
  else {
    pFVar8 = (FRotator *)&stack0xffffffdc;
  }
  uStack_40 = 0x103ded57;
  FCoords::operator*=(aFStack_4,pFVar8);
LAB_103ded57:
  pFVar2 = (FScale *)(iVar12 + 0x18 + DAT_105d96c8);
  if (((_DAT_105d96b0 != *(float *)(iVar12 + 0x18 + DAT_105d96c8)) ||
      (_DAT_105d96b4 != *(float *)(pFVar2 + 4))) || (_DAT_105d96b8 != *(float *)(pFVar2 + 8))) {
    uStack_40 = 0x103deda3;
    FCoords::operator*=(aFStack_4,pFVar2);
  }
  pFVar13 = aFStack_4;
  puVar11 = puVar11 + 6;
  for (iVar9 = 0xc; iVar9 != 0; iVar9 = iVar9 + -1) {
    *puVar11 = *(undefined4 *)pFVar13;
    pFVar13 = pFVar13 + 4;
    puVar11 = puVar11 + 1;
  }
  iVar12 = 4;
  iVar9 = iStack_8;
  do {
    iVar3 = *(int *)(*(int *)(unaff_ESI + 0x90) + 4 + iVar9);
    if (iVar3 != -1) {
      pFVar13 = aFStack_4;
      puVar11 = auStack_68;
      for (iVar10 = 0xc; iVar10 != 0; iVar10 = iVar10 + -1) {
        *puVar11 = *(undefined4 *)pFVar13;
        pFVar13 = pFVar13 + 4;
        puVar11 = puVar11 + 1;
      }
      CalculateChildBones((USkelModel *)unaff_ESI,iVar3);
    }
    iVar9 = iVar9 + 4;
    iVar12 = iVar12 + -1;
  } while (iVar12 != 0);
  return;
}

