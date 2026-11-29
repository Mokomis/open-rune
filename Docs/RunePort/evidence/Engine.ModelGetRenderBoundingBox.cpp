// Ghidra pseudocode, not buildable original source.

/* public: virtual class FBox __thiscall UModel::GetRenderBoundingBox(class AActor const *,int) */

AActor * __thiscall UModel::GetRenderBoundingBox(UModel *this,AActor *param_1,int param_2)

{
  FVector *pFVar1;
  UModel *pUVar2;
  int iVar3;
  int iVar4;
  AActor *pAVar5;
  int in_stack_0000000c;
  uint uStack_84;
  undefined1 auStack_74 [48];
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined1 uStack_2c;
  FCoords aFStack_28 [20];
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x42af  1234  ?GetRenderBoundingBox@UModel@@UAE?AVFBox@@PBVAActor@@H@Z */
  puStack_c = &LAB_1041ed50;
  pvStack_10 = ExceptionList;
  uStack_84 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  ExceptionList = &pvStack_10;
  puStack_14 = (undefined1 *)&uStack_84;
  iVar4 = 0;
  uStack_8 = 0;
  if (param_2 == 0) {
    pUVar2 = this + 0x28;
  }
  else {
    if ((in_stack_0000000c == 0) || (*(int *)(this + 0x54) == 0)) {
      (**(code **)(*(int *)param_2 + 0x94))(auStack_74);
      FBox::TransformBy((FBox *)(this + 0x28),(FCoords *)param_1);
      ExceptionList = pvStack_10;
      return param_1;
    }
    (**(code **)(*(int *)param_2 + 0x94))(auStack_74);
    uStack_44 = 0;
    uStack_2c = 0;
    uStack_40 = 0;
    uStack_3c = 0;
    uStack_38 = 0;
    uStack_34 = 0;
    uStack_30 = 0;
    for (; iVar4 < *(int *)(*(int *)(this + 0x54) + 0x2c); iVar4 = iVar4 + 1) {
      iVar3 = 0;
      while( true ) {
        if (*(int *)(*(int *)(*(int *)(this + 0x54) + 0x28) + 0x100 + iVar4 * 0x110) <= iVar3)
        break;
        pFVar1 = (FVector *)
                 FVector::TransformPointBy
                           ((FVector *)
                            (*(int *)(*(int *)(this + 0x54) + 0x28) + iVar4 * 0x110 +
                            (iVar3 * 3 + 0xc) * 4),aFStack_28);
        FBox::operator+=((FBox *)&uStack_44,pFVar1);
        iVar3 = iVar3 + 1;
      }
    }
    pUVar2 = (UModel *)&uStack_44;
  }
  pAVar5 = param_1;
  for (iVar4 = 7; iVar4 != 0; iVar4 = iVar4 + -1) {
    *(undefined4 *)pAVar5 = *(undefined4 *)pUVar2;
    pUVar2 = pUVar2 + 4;
    pAVar5 = pAVar5 + 4;
  }
  ExceptionList = pvStack_10;
  return param_1;
}

