// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execApplyJointForce(struct FFrame &,void * const) */

void __thiscall AActor::execApplyJointForce(AActor *this,FFrame *param_1,void *param_2)

{
  USkelModel *this_00;
  FFrame *this_01;
  DynSkel *pDVar1;
  float *pfVar2;
  uint uStack_48;
  AActor aAStack_38 [12];
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  int iStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x1d93  2118  ?execApplyJointForce@AActor@@QAEXAAUFFrame@@QAX@Z */
  this_01 = param_1;
  puStack_c = &LAB_1041d9c0;
  pvStack_10 = ExceptionList;
  uStack_48 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_48;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  iStack_18 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&iStack_18);
  FFrame::Step(this_01,*(UObject **)(this_01 + 8),&fStack_2c);
  *(int *)(this_01 + 0xc) = *(int *)(this_01 + 0xc) + 1;
  this_00 = *(USkelModel **)(this + 0x268);
  if ((((this_00 != (USkelModel *)0x0) && (iStack_18 < *(int *)(this_00 + 0x58))) &&
      (-1 < iStack_18)) && (((byte)this[iStack_18 + 0x300] & 0x86) != 0)) {
    pDVar1 = USkelModel::LockDSkel(this_00,this,(FCacheItem **)&param_1);
    pfVar2 = (float *)USkelModel::WorldToJoint
                                (*(USkelModel **)(this + 0x268),aAStack_38,(FVector *)this,
                                 (int)&fStack_2c);
    fStack_2c = *pfVar2;
    fStack_28 = pfVar2[1];
    fStack_24 = pfVar2[2];
    pfVar2 = (float *)(iStack_18 * 0xa0 + 0x54 + *(int *)pDVar1);
    *pfVar2 = *(float *)(iStack_18 * 0xa0 + 0x54 + *(int *)pDVar1) + fStack_2c;
    pfVar2[1] = pfVar2[1] + fStack_28;
    pfVar2[2] = pfVar2[2] + fStack_24;
    USkelModel::UnlockDSkel(*(USkelModel **)(this + 0x268),(FCacheItem *)param_1);
    ExceptionList = pvStack_10;
    return;
  }
  FOutputDevice::Logf((FOutputDevice *)this_00,(wchar_t *)this_01);
  ExceptionList = pvStack_10;
  return;
}

