// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall APawn::execSkeletonLook(struct FFrame &,void * const) */

void __thiscall APawn::execSkeletonLook(APawn *this,FFrame *param_1,void *param_2)

{
  FFrame *pFVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  FName *pFVar5;
  FFrame *pFVar6;
  float fVar7;
  FFrame *pFVar8;
  int iVar9;
  double dVar10;
  int iVar11;
  undefined4 *puVar12;
  uint uStack_50;
  FFrame *pFStack_40;
  float fStack_3c;
  float fStack_38;
  undefined4 uStack_34;
  int iStack_30;
  int iStack_2c;
  float fStack_20;
  FFrame *pFStack_1c;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x1aeb  2253  ?execSkeletonLook@APawn@@QAEXAAUFFrame@@QAX@Z */
  pFVar8 = param_1;
  puStack_c = &LAB_1041c430;
  pvStack_10 = ExceptionList;
  uStack_50 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_50;
  ExceptionList = &pvStack_10;
  uStack_18 = 0;
  puVar12 = &uStack_18;
  uStack_8 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),puVar12);
  *(int *)(pFVar8 + 0xc) = *(int *)(pFVar8 + 0xc) + 1;
  if (((byte)this[0x7d4] & 1) == 0) {
    ExceptionList = pvStack_10;
    return;
  }
  if (*(int *)(this + 0x568) < 1) {
    ExceptionList = pvStack_10;
    return;
  }
  pFStack_40 = *(FFrame **)(this + 0xe8);
  iVar9 = *(int *)(this + 0xec);
  iVar3 = *(int *)(this + 0xf0);
  if (((byte)this[0x820] & 1) == 0) {
    iVar4 = *(int *)(this + 0x7f8);
    if (iVar4 == 0) {
      if (((*(float *)(this + 0x7fc) == 0.0) && (*(float *)(this + 0x800) == 0.0)) &&
         (*(float *)(this + 0x804) == 0.0)) {
        *(undefined4 *)(this + 0x814) = 0;
        *(undefined4 *)(this + 0x818) = 0;
        *(undefined4 *)(this + 0x81c) = 0;
        goto LAB_103b1ce0;
      }
      puVar12 = &uStack_34;
      param_1 = (FFrame *)(*(float *)(this + 0x7fc) - *(float *)(this + 0xdc));
      fStack_3c = *(float *)(this + 0x800) - *(float *)(this + 0xe0);
      fStack_38 = *(float *)(this + 0x804) - *(float *)(this + 0xe4);
      pFStack_40 = param_1;
      fStack_20 = fStack_3c;
      pFStack_1c = (FFrame *)fStack_38;
      puVar2 = (undefined4 *)FVector::Rotation((FVector *)&pFStack_40);
      *(undefined4 *)(this + 0x814) = *puVar2;
      *(undefined4 *)(this + 0x818) = puVar2[1];
      *(undefined4 *)(this + 0x81c) = puVar2[2];
    }
    else {
      param_1 = (FFrame *)(*(float *)(iVar4 + 0xdc) - *(float *)(this + 0xdc));
      fStack_3c = *(float *)(iVar4 + 0xe0) - *(float *)(this + 0xe0);
      puVar12 = &uStack_34;
      fStack_38 = *(float *)(iVar4 + 0xe4) - *(float *)(this + 0xe4);
      pFStack_40 = param_1;
      fStack_20 = fStack_38;
      pFStack_1c = (FFrame *)fStack_3c;
      puVar2 = (undefined4 *)FVector::Rotation((FVector *)&pFStack_40);
      *(undefined4 *)(this + 0x814) = *puVar2;
      *(undefined4 *)(this + 0x818) = puVar2[1];
      *(undefined4 *)(this + 0x81c) = puVar2[2];
    }
    *(int *)(this + 0x818) = *(int *)(this + 0x818) - iVar9;
    *(int *)(this + 0x81c) = *(int *)(this + 0x81c) - iVar3;
  }
LAB_103b1ce0:
  while (0x8000 < *(int *)(this + 0x818)) {
    *(int *)(this + 0x818) = *(int *)(this + 0x818) + -0xffff;
  }
  while (*(int *)(this + 0x818) < -0x8000) {
    *(int *)(this + 0x818) = *(int *)(this + 0x818) + 0xffff;
  }
  while (0x8000 < *(int *)(this + 0x814)) {
    *(int *)(this + 0x814) = *(int *)(this + 0x814) + -0xffff;
  }
  while (*(int *)(this + 0x814) < -0x8000) {
    *(int *)(this + 0x814) = *(int *)(this + 0x814) + 0xffff;
  }
  param_1 = (FFrame *)((*(float *)(this + 0x7f4) * 65535.0) / 360.0);
  dVar10 = appCos((double)((((float)*(int *)(this + 0x818) + (float)*(int *)(this + 0x818)) *
                           3.1415927) / 65535.0));
  if (dVar10 < (double)*(float *)(this + 0x4b8)) {
    param_1 = (FFrame *)((float)param_1 * 0.5);
    *(undefined4 *)(this + 0x814) = 0;
    *(undefined4 *)(this + 0x818) = 0;
    *(undefined4 *)(this + 0x81c) = 0;
  }
  pFStack_1c = *(FFrame **)(this + 0x80c);
  iVar9 = *(int *)(this + 0x818);
  if (iVar9 < (int)pFStack_1c) {
    iVar3 = FUN_1040ac80(puVar12);
    *(int *)(this + 0x80c) = iVar3;
    if (iVar3 < iVar9) {
LAB_103b1e1a:
      *(int *)(this + 0x80c) = iVar9;
    }
  }
  else {
    iVar3 = FUN_1040ac80(puVar12);
    *(int *)(this + 0x80c) = iVar3;
    if (iVar9 < iVar3) goto LAB_103b1e1a;
  }
  pFStack_1c = *(FFrame **)(this + 0x808);
  iVar9 = *(int *)(this + 0x814);
  param_1 = (FFrame *)((*(float *)(this + 0x7f4) * 0.5 * 65535.0) / 360.0);
  if (iVar9 < (int)pFStack_1c) {
    iVar3 = FUN_1040ac80();
    *(int *)(this + 0x808) = iVar3;
    if (iVar9 <= iVar3) goto LAB_103b1e84;
  }
  else {
    iVar3 = FUN_1040ac80();
    *(int *)(this + 0x808) = iVar3;
    if (iVar3 <= iVar9) goto LAB_103b1e84;
  }
  *(int *)(this + 0x808) = iVar9;
LAB_103b1e84:
  param_1 = *(FFrame **)(this + 0x7e4);
  pFStack_1c = param_1;
  if (((byte)this[0x7f0] & 4) != 0) {
    pFStack_1c = (FFrame *)((int)param_1 * 2);
  }
  pFVar8 = (FFrame *)0x0;
  pFStack_40 = (FFrame *)0x0;
  iStack_30 = 0;
  iStack_2c = 0;
  iVar9 = 0;
  fStack_38 = 0.0;
  if ((*(uint *)(this + 0x7f0) & 1) == 0) {
    if ((*(uint *)(this + 0x7f0) & 2) != 0) {
      iStack_30 = *(int *)(this + 0x80c);
      iStack_2c = *(int *)(this + 0x810);
      pFVar8 = *(FFrame **)(this + 0x808);
    }
  }
  else {
    iVar9 = *(int *)(this + 0x80c);
    iVar3 = *(int *)(this + 0x7e8);
    pFStack_40 = *(FFrame **)(this + 0x808);
    fStack_38 = *(float *)(this + 0x810);
    if (iVar3 < iVar9) {
      iStack_30 = iVar9 - iVar3;
      iVar9 = iVar3;
    }
    else if (iVar9 < -iVar3) {
      iStack_30 = iVar3 + iVar9;
      iVar9 = -iVar3;
    }
    if ((int)pFStack_1c < (int)pFStack_40) {
      pFVar8 = pFStack_40 + -(int)pFStack_1c;
      pFStack_40 = pFStack_1c;
    }
    else if ((int)pFStack_40 < -(int)param_1) {
      pFVar8 = param_1 + (int)pFStack_40;
      pFStack_40 = (FFrame *)-(int)param_1;
    }
  }
  if (0 < *(int *)(this + 0x7ec)) {
    fStack_38 = (float)(iVar9 / 2);
  }
  if (0 < *(int *)(this + 0x7e0)) {
    iStack_2c = iStack_30 / 2;
  }
  iVar3 = *(int *)(this + 0x7dc);
  iVar4 = -iVar3;
  if ((-iVar3 <= iStack_30) && (iVar4 = iStack_30, iVar3 <= iStack_30)) {
    iVar4 = iVar3;
  }
  iStack_30 = iVar4;
  pFVar1 = *(FFrame **)(this + 0x7d8);
  pFVar6 = (FFrame *)-(int)pFVar1;
  if (((int)pFVar6 <= (int)pFVar8) && (pFVar6 = pFVar8, (int)pFVar1 <= (int)pFVar8)) {
    pFVar6 = pFVar1;
  }
  iVar3 = -*(int *)(this + 0x7e0);
  if ((iStack_2c < iVar3) || (iVar3 = *(int *)(this + 0x7e0), iVar3 <= iStack_2c)) {
    iStack_2c = iVar3;
  }
  iVar3 = *(int *)(this + 0x7e8);
  iVar4 = -iVar3;
  if ((iVar4 <= iVar9) && (iVar4 = iVar9, iVar3 <= iVar9)) {
    iVar4 = iVar3;
  }
  pFVar8 = (FFrame *)-(int)param_1;
  if (((int)pFStack_40 < -(int)param_1) || (pFVar8 = pFStack_1c, (int)pFStack_1c <= (int)pFStack_40)
     ) {
    pFStack_40 = pFVar8;
  }
  iVar9 = -*(int *)(this + 0x7ec);
  if (((int)fStack_38 < iVar9) || (iVar9 = *(int *)(this + 0x7ec), iVar9 <= (int)fStack_38)) {
    fStack_38 = (float)iVar9;
  }
  pFStack_40 = pFStack_40 + *(int *)(this + 0xe8);
  fStack_38 = (float)((int)fStack_38 + *(int *)(this + 0xf0));
  iVar4 = iVar4 + *(int *)(this + 0xec);
  pFVar6 = pFVar6 + *(int *)(this + 0xe8);
  iStack_2c = iStack_2c + *(int *)(this + 0xf0);
  iStack_30 = iStack_30 + *(int *)(this + 0xec);
  if (*(int *)(this + 0x268) != 0) {
    pFVar5 = (FName *)FName::FName((FName *)&param_1,L"torso",1);
    iVar9 = USkelModel::JointNamed(*(USkelModel **)(this + 0x268),pFVar5);
    if (0 < iVar9) {
      iVar3 = iStack_2c;
      iVar11 = iStack_30;
      if (((byte)this[0x7f0] & 2) == 0) {
        pFVar6 = *(FFrame **)(this + 0xe8);
        iVar3 = *(int *)(this + 0xf0);
        iVar11 = *(int *)(this + 0xec);
      }
      USkelModel::TurnJointTo(*(USkelModel **)(this + 0x268),iVar9,pFVar6,iVar11,iVar3);
    }
    pFVar5 = (FName *)FName::FName((FName *)&param_1,L"head",1);
    iVar9 = USkelModel::JointNamed(*(USkelModel **)(this + 0x268),pFVar5);
    if (0 < iVar9) {
      fVar7 = fStack_38;
      pFVar8 = pFStack_40;
      if (((byte)this[0x7f0] & 1) == 0) {
        iVar4 = *(int *)(this + 0xec);
        fVar7 = (float)*(int *)(this + 0xf0);
        pFVar8 = *(FFrame **)(this + 0xe8);
      }
      USkelModel::TurnJointTo(*(USkelModel **)(this + 0x268),iVar9,pFVar8,iVar4,fVar7,this);
    }
  }
  ExceptionList = pvStack_10;
  return;
}

