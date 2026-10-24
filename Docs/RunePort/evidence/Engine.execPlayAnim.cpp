// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execPlayAnim(struct FFrame &,void * const) */

void __thiscall AActor::execPlayAnim(AActor *this,FFrame *param_1,void *param_2)

{
  FSkelAnimSeq *pFVar1;
  int *piVar2;
  UClass *pUVar3;
  int iVar4;
  FFrame *this_00;
  FSkelAnimSeq *pFVar5;
  UObject *this_01;
  FOutputDevice *this_02;
  float10 fVar6;
  float fVar7;
  undefined4 uStack_8;
  float fStack_4;
  
                    /* 0x48b3  2221  ?execPlayAnim@AActor@@QAEXAAUFFrame@@QAX@Z */
  this_00 = param_1;
  uStack_8 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_8);
  fStack_4 = 1.0;
  FFrame::Step(this_00,*(UObject **)(this_00 + 8),&fStack_4);
  param_1 = (FFrame *)0xbf800000;
  FFrame::Step(this_00,*(UObject **)(this_00 + 8),&param_1);
  *(int *)(this_00 + 0xc) = *(int *)(this_00 + 0xc) + 1;
  piVar2 = *(int **)(this + 0x13c);
  if ((piVar2 == (int *)0x0) && (*(int *)(this + 0x268) == 0)) {
    pUVar3 = *(UClass **)(this + 0x24);
    while( true ) {
      if (pUVar3 == (UClass *)0x0) {
        FOutputDevice::Logf((FOutputDevice *)0x0,(wchar_t *)this_00);
        return;
      }
      if (pUVar3 == &AAnimationProxy::PrivateStaticClass) break;
      pUVar3 = *(UClass **)(pUVar3 + 0x28);
    }
  }
  for (pUVar3 = *(UClass **)(this + 0x24); pUVar3 != (UClass *)0x0;
      pUVar3 = *(UClass **)(pUVar3 + 0x28)) {
    if (pUVar3 == &AAnimationProxy::PrivateStaticClass) {
      iVar4 = *(int *)(this + 0x38);
      if ((iVar4 == 0) || (*(USkelModel **)(iVar4 + 0x268) == (USkelModel *)0x0)) goto LAB_103d2300;
      pFVar5 = USkelModel::GetAnimSeq(*(USkelModel **)(iVar4 + 0x268),iVar4,uStack_8);
      goto LAB_103d2111;
    }
  }
  if (*(USkelModel **)(this + 0x268) == (USkelModel *)0x0) {
    if (piVar2 == (int *)0x0) goto LAB_103d2300;
    pFVar5 = (FSkelAnimSeq *)(**(code **)(*piVar2 + 0x68))(uStack_8);
  }
  else {
    pFVar5 = USkelModel::GetAnimSeq(*(USkelModel **)(this + 0x268),this,uStack_8);
  }
LAB_103d2111:
  if (pFVar5 == (FSkelAnimSeq *)0x0) {
LAB_103d2300:
    this_01 = *(UObject **)(this + 0x268);
    if (this_01 == (UObject *)0x0) {
      this_01 = *(UObject **)(this + 0x13c);
    }
    UObject::GetName(this_01);
    FName::operator*((FName *)&uStack_8);
    FOutputDevice::Logf(this_02,(wchar_t *)this_00);
    return;
  }
  if (*(int *)(this + 0x50) == 0) {
    param_1 = (FFrame *)0x0;
  }
  *(undefined4 *)(this + 0x50) = uStack_8;
  pFVar1 = pFVar5 + 0xc;
  *(float *)(this + 0x58) = (*(float *)(pFVar5 + 0x10) * fStack_4) / (float)*(int *)pFVar1;
  *(float *)(this + 0x23c) = 1.0 - 1.0 / (float)*(int *)pFVar1;
  *(uint *)(this + 0x28) =
       (uint)(*(int *)(pFVar5 + 0x18) != 0) << 6 | *(uint *)(this + 0x28) & 0xffffff8f;
  if (*(float *)(this + 0x23c) == 0.0) {
    *(uint *)(this + 0x28) = *(uint *)(this + 0x28) & 0xffffffbf;
    *(undefined4 *)(this + 0x240) = 0;
    *(undefined4 *)(this + 0x244) = 0;
    if ((float)param_1 <= 0.0) {
      fVar7 = 10.0;
    }
    else {
      fVar7 = 1.0 / (float)param_1;
    }
    *(float *)(this + 0x5c) = fVar7;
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
            fVar7 = FVector::Size((FVector *)(this + 0x10c));
            param_1 = (FFrame *)(*(float *)(this + 0x58) * 0.5);
            fVar6 = (float10)thunk_FUN_10348f30(param_1,fVar7 * -1.0 * *(float *)(this + 0x244));
            *(float *)(this + 0x5c) = (float)fVar6;
          }
        }
        else {
          *(undefined4 *)(this + 0x5c) = *(undefined4 *)(this + 0x244);
        }
        goto LAB_103d2291;
      }
      *(undefined4 *)(this + 0x5c) = 0;
      fVar7 = 0.001;
    }
    else {
      *(float *)(this + 0x5c) = 1.0 / ((float)*(int *)pFVar1 * (float)param_1);
      fVar7 = -1.0 / (float)*(int *)pFVar1;
    }
    *(float *)(this + 0x54) = fVar7;
  }
LAB_103d2291:
  *(float *)(this + 0x248) = *(float *)(this + 0x54) * 10000.0;
  *(float *)(this + 0x24c) = *(float *)(this + 0x58) * 5000.0;
  if (32767.0 < *(float *)(this + 0x58) * 5000.0) {
    *(undefined4 *)(this + 0x24c) = 0x46fffe00;
  }
  *(float *)(this + 0x250) = *(float *)(this + 0x5c) * 1000.0;
  *(float *)(this + 0x254) = *(float *)(this + 0x23c) * 10000.0;
  *(undefined4 *)(this + 0x244) = *(undefined4 *)(this + 0x58);
  return;
}

