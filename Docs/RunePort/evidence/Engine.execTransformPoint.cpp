// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall UCanvas::execTransformPoint(struct FFrame &,void * const) */

void __thiscall UCanvas::execTransformPoint(UCanvas *this,FFrame *param_1,void *param_2)

{
  int iVar1;
  UCanvas *pUVar2;
  int iVar3;
  float *pfVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  uint uStack_54;
  FCoords aFStack_44 [12];
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_24;
  UCanvas *pUStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x3e59  2270  ?execTransformPoint@UCanvas@@QAEXAAUFFrame@@QAX@Z */
  puStack_c = &LAB_10416ae0;
  pvStack_10 = ExceptionList;
  uStack_54 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_54;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  pUStack_20 = this;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&fStack_38);
  uStack_18 = 0;
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_18);
  if (*(int *)GPropAddr_exref == 0) {
    puVar6 = &uStack_18;
  }
  else {
    puVar6 = *(undefined4 **)GPropAddr_exref;
  }
  uStack_1c = 0;
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_1c);
  pUVar2 = pUStack_20;
  if (*(int *)GPropAddr_exref == 0) {
    puVar7 = &uStack_1c;
  }
  else {
    puVar7 = *(undefined4 **)GPropAddr_exref;
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  if (*(int *)(pUStack_20 + 0x8c) != 0) {
    iVar1 = *(int *)(pUStack_20 + 0x8c);
    pUStack_20 = *(UCanvas **)(iVar1 + 200);
    iVar3 = iVar1 + 0x34;
    fStack_24 = *(float *)(iVar1 + 0xcc);
    pfVar4 = (float *)FVector::TransformPointBy((FVector *)&fStack_38,aFStack_44);
    fStack_30 = pfVar4[2];
    if (fStack_30 < 1.0 == (fStack_30 == 1.0)) {
      fStack_30 = 1.0 / fStack_30;
      fStack_38 = (float)pUStack_20 +
                  fStack_30 * *(float *)(*(int *)(pUVar2 + 0x8c) + 0xdc) * *pfVar4;
      fStack_34 = *(float *)(*(int *)(pUVar2 + 0x8c) + 0xdc) * pfVar4[1] * fStack_30 + fStack_24;
      uVar5 = FUN_1040ac80(iVar3);
      *puVar6 = uVar5;
      uVar5 = FUN_1040ac80();
      *puVar7 = uVar5;
      ExceptionList = pvStack_10;
      return;
    }
    *puVar6 = 0xfffffc18;
    *puVar7 = 0xfffffc18;
  }
  ExceptionList = pvStack_10;
  return;
}

