// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execSetJointRot(struct FFrame &,void * const) */

void __thiscall AActor::execSetJointRot(AActor *this,FFrame *param_1,void *param_2)

{
  int *piVar1;
  USkelModel *this_00;
  FFrame *this_01;
  DynSkel *pDVar2;
  int iVar3;
  uint uStack_3c;
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x30f8  2247  ?execSetJointRot@AActor@@QAEXAAUFFrame@@QAX@Z */
  this_01 = param_1;
  puStack_c = &LAB_1041da80;
  pvStack_10 = ExceptionList;
  uStack_3c = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_3c;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  iStack_18 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&iStack_18);
  FFrame::Step(this_01,*(UObject **)(this_01 + 8),&iStack_2c);
  *(int *)(this_01 + 0xc) = *(int *)(this_01 + 0xc) + 1;
  this_00 = *(USkelModel **)(this + 0x268);
  if (((this_00 != (USkelModel *)0x0) && (iStack_18 < *(int *)(this_00 + 0x58))) && (-1 < iStack_18)
     ) {
    pDVar2 = USkelModel::LockDSkel(this_00,this,(FCacheItem **)&param_1);
    iVar3 = -iStack_2c;
    iStack_2c = -iStack_28;
    iStack_28 = -iStack_24;
    piVar1 = (int *)(iStack_18 * 0xa0 + 0x94 + *(int *)pDVar2);
    *piVar1 = iStack_2c;
    piVar1[1] = iStack_28;
    piVar1[2] = iVar3;
    iStack_24 = iVar3;
    USkelModel::UnlockDSkel(*(USkelModel **)(this + 0x268),(FCacheItem *)param_1);
    ExceptionList = pvStack_10;
    return;
  }
  FOutputDevice::Logf((FOutputDevice *)this_00,(wchar_t *)this_01);
  ExceptionList = pvStack_10;
  return;
}

