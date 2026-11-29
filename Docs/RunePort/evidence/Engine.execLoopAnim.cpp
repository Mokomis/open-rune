// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execLoopAnim(struct FFrame &,void * const) */

void __thiscall AActor::execLoopAnim(AActor *this,FFrame *param_1,void *param_2)

{
  FSkelAnimSeq *pFVar1;
  int iVar2;
  int *piVar3;
  UClass *pUVar4;
  int iVar5;
  FFrame *this_00;
  FSkelAnimSeq *pFVar6;
  int iVar7;
  UObject *this_01;
  FOutputDevice *this_02;
  float10 fVar8;
  float fVar9;
  int iStack_c;
  float fStack_8;
  float fStack_4;
  
                    /* 0x4115  2203  ?execLoopAnim@AActor@@QAEXAAUFFrame@@QAX@Z */
  this_00 = param_1;
  iStack_c = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&iStack_c);
  fStack_8 = 1.0;
  FFrame::Step(this_00,*(UObject **)(this_00 + 8),&fStack_8);
  param_1 = (FFrame *)0xbf800000;
  FFrame::Step(this_00,*(UObject **)(this_00 + 8),&param_1);
  fStack_4 = 0.0;
  FFrame::Step(this_00,*(UObject **)(this_00 + 8),&fStack_4);
  *(int *)(this_00 + 0xc) = *(int *)(this_00 + 0xc) + 1;
  piVar3 = *(int **)(this + 0x13c);
  if ((piVar3 == (int *)0x0) && (*(int *)(this + 0x268) == 0)) {
    pUVar4 = *(UClass **)(this + 0x24);
    while( true ) {
      if (pUVar4 == (UClass *)0x0) {
        FOutputDevice::Logf((FOutputDevice *)0x0,(wchar_t *)this_00);
        return;
      }
      if (pUVar4 == &AAnimationProxy::PrivateStaticClass) break;
      pUVar4 = *(UClass **)(pUVar4 + 0x28);
    }
  }
  for (pUVar4 = *(UClass **)(this + 0x24); pUVar4 != (UClass *)0x0;
      pUVar4 = *(UClass **)(pUVar4 + 0x28)) {
    if (pUVar4 == &AAnimationProxy::PrivateStaticClass) {
      iVar2 = *(int *)(this + 0x38);
      if ((iVar2 == 0) || (*(USkelModel **)(iVar2 + 0x268) == (USkelModel *)0x0)) goto LAB_103d27c6;
      pFVar6 = USkelModel::GetAnimSeq(*(USkelModel **)(iVar2 + 0x268),iVar2,iStack_c);
      goto LAB_103d2531;
    }
  }
  if (*(USkelModel **)(this + 0x268) == (USkelModel *)0x0) {
    if (piVar3 == (int *)0x0) goto LAB_103d27c6;
    pFVar6 = (FSkelAnimSeq *)(**(code **)(*piVar3 + 0x68))(iStack_c);
  }
  else {
    pFVar6 = USkelModel::GetAnimSeq(*(USkelModel **)(this + 0x268),this,iStack_c);
  }
LAB_103d2531:
  iVar2 = iStack_c;
  if (pFVar6 == (FSkelAnimSeq *)0x0) {
LAB_103d27c6:
    this_01 = *(UObject **)(this + 0x268);
    if (this_01 == (UObject *)0x0) {
      this_01 = *(UObject **)(this + 0x13c);
    }
    UObject::GetName(this_01);
    FName::operator*((FName *)&iStack_c);
    FOutputDevice::Logf(this_02,(wchar_t *)this_00);
    return;
  }
  iVar5 = *(int *)(this + 0x50);
  if (((iVar5 == iStack_c) && (((byte)this[0x28] & 0x20) != 0)) &&
     (iVar7 = IsAnimating(this), iVar7 != 0)) {
    pFVar1 = pFVar6 + 0xc;
    fVar9 = *(float *)(pFVar6 + 0x10);
    iVar2 = *(int *)pFVar1;
    *(uint *)(this + 0x28) = *(uint *)(this + 0x28) & 0xffffffef;
    *(float *)(this + 0x58) = (fStack_8 * fVar9) / (float)iVar2;
    if (fStack_4 == 0.0) {
      fStack_4 = 0.0;
    }
    else {
      fStack_4 = (*(float *)(pFVar6 + 0x10) / (float)*(int *)pFVar1) * fStack_4;
    }
    *(float *)(this + 0x240) = fStack_4;
    *(undefined4 *)(this + 0x244) = *(undefined4 *)(this + 0x58);
    *(float *)(this + 0x24c) = *(float *)(this + 0x58) * 5000.0;
    fVar9 = 1.0 - 1.0 / (float)*(int *)pFVar1;
    goto LAB_103d25b5;
  }
  if (iVar5 == 0) {
    param_1 = (FFrame *)0x0;
  }
  *(int *)(this + 0x50) = iVar2;
  pFVar1 = pFVar6 + 0xc;
  *(float *)(this + 0x58) = (fStack_8 * *(float *)(pFVar6 + 0x10)) / (float)*(int *)pFVar1;
  *(float *)(this + 0x23c) = 1.0 - 1.0 / (float)*(int *)pFVar1;
  if (fStack_4 == 0.0) {
    fVar9 = 0.0;
  }
  else {
    fVar9 = (*(float *)(pFVar6 + 0x10) / (float)*(int *)pFVar1) * fStack_4;
  }
  *(float *)(this + 0x240) = fVar9;
  *(uint *)(this + 0x28) =
       (uint)(*(int *)(pFVar6 + 0x18) != 0) << 6 | *(uint *)(this + 0x28) & 0xffffffaf | 0x20;
  if (*(float *)(this + 0x23c) == 0.0) {
    *(uint *)(this + 0x28) = *(uint *)(this + 0x28) & 0xffffffbf;
    *(undefined4 *)(this + 0x240) = 0;
    *(undefined4 *)(this + 0x244) = 0;
    if ((float)param_1 <= 0.0) {
      fVar9 = 10.0;
    }
    else {
      fVar9 = 1.0 / (float)param_1;
    }
    *(float *)(this + 0x5c) = fVar9;
    *(float *)(this + 0x54) = -1.0 / (float)*(int *)pFVar1;
    *(undefined4 *)(this + 0x58) = 0;
  }
  else {
    if ((float)param_1 <= 0.0) {
      if ((float)param_1 == -1.0) {
        *(float *)(this + 0x54) = -1.0 / (float)*(int *)pFVar1;
        if (*(float *)(this + 0x244) <= 0.0) {
          if (0.0 <= *(float *)(this + 0x244)) {
            *(float *)(this + 0x5c) = 1.0 / ((float)*(int *)pFVar1 * 0.025);
          }
          else {
            fVar9 = FVector::Size((FVector *)(this + 0x10c));
            param_1 = (FFrame *)(*(float *)(this + 0x58) * 0.5);
            fVar8 = (float10)thunk_FUN_10348f30(param_1,fVar9 * -1.0 * *(float *)(this + 0x244));
            *(float *)(this + 0x5c) = (float)fVar8;
          }
        }
        else {
          *(undefined4 *)(this + 0x5c) = *(undefined4 *)(this + 0x244);
        }
        goto LAB_103d2764;
      }
      *(undefined4 *)(this + 0x5c) = 0;
      fVar9 = 0.0001;
    }
    else {
      *(float *)(this + 0x5c) = 1.0 / ((float)*(int *)pFVar1 * (float)param_1);
      fVar9 = -1.0 / (float)*(int *)pFVar1;
    }
    *(float *)(this + 0x54) = fVar9;
  }
LAB_103d2764:
  *(undefined4 *)(this + 0x244) = *(undefined4 *)(this + 0x58);
  *(float *)(this + 0x248) = *(float *)(this + 0x54) * 10000.0;
  *(float *)(this + 0x24c) = *(float *)(this + 0x58) * 5000.0;
  if (32767.0 < *(float *)(this + 0x58) * 5000.0) {
    *(undefined4 *)(this + 0x24c) = 0x46fffe00;
  }
  *(float *)(this + 0x250) = *(float *)(this + 0x5c) * 1000.0;
  fVar9 = *(float *)(this + 0x23c);
LAB_103d25b5:
  *(float *)(this + 0x254) = fVar9 * -10000.0;
  return;
}

