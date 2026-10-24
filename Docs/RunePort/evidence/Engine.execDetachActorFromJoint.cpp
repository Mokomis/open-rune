// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execDetachActorFromJoint(struct FFrame &,void * const) */

void __thiscall AActor::execDetachActorFromJoint(AActor *this,FFrame *param_1,void *param_2)

{
  FFrame *pFVar1;
  AActor *pAVar2;
  float *pfVar3;
  FOutputDevice *this_00;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  FFrame *pFVar8;
  bool bVar9;
  DynSkel *pDVar10;
  int iVar11;
  uint uStack_88;
  undefined1 auStack_78 [56];
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  int iStack_28;
  float fStack_24;
  float fStack_20;
  AActor *pAStack_1c;
  int iStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x2978  2140  ?execDetachActorFromJoint@AActor@@QAEXAAUFFrame@@QAX@Z */
  pFVar8 = param_1;
  puStack_c = &LAB_1041dae0;
  pvStack_10 = ExceptionList;
  uStack_88 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_88;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  iStack_18 = 0;
  pAStack_1c = this;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&iStack_18);
  pFVar1 = pFVar8 + 0xc;
  *(int *)pFVar1 = *(int *)pFVar1 + 1;
  this_00 = *(FOutputDevice **)(this + 0x268);
  if (((this_00 != (FOutputDevice *)0x0) && (iStack_18 < *(int *)(this_00 + 0x58))) &&
     (-1 < iStack_18)) {
    iVar4 = *(int *)(this + iStack_18 * 4 + 0x334);
    *(undefined4 *)(this + iStack_18 * 4 + 0x334) = 0;
    if (iVar4 != 0) {
      *(uint *)(iVar4 + 0x1b4) = *(uint *)(iVar4 + 0x1b4) & 0xffffdfff;
      *(undefined4 *)(iVar4 + 0x1b8) = 0;
      *(undefined1 *)(iVar4 + 0x1bc) = 0;
      bVar9 = USkelModel::DSkelLocked(*(USkelModel **)(this + 0x268));
      if (!bVar9) {
        pDVar10 = USkelModel::LockDSkel(*(USkelModel **)(this + 0x268),this,(FCacheItem **)&param_1)
        ;
        iVar5 = *(int *)pDVar10;
        iVar11 = iStack_18 * 0xa0;
        iVar6 = *(int *)(iVar11 + 0xc + iVar5);
        iVar7 = *(int *)(iVar11 + 0x10 + iVar5);
        pfVar3 = (float *)(iVar11 + iVar5);
        fStack_3c = *pfVar3;
        fStack_38 = pfVar3[1];
        fStack_34 = pfVar3[2];
        fStack_40 = pfVar3[5];
        USkelModel::UnlockDSkel(*(USkelModel **)(pAStack_1c + 0x268),(FCacheItem *)param_1);
        fStack_3c = fStack_3c - *(float *)(iVar4 + 0xdc);
        pAVar2 = pAStack_1c + 0x68;
        iStack_28 = iVar7 - *(int *)(iVar4 + 0xec);
        fStack_38 = fStack_38 - *(float *)(iVar4 + 0xe0);
        fStack_34 = fStack_34 - *(float *)(iVar4 + 0xe4);
        fStack_24 = fStack_34;
        fStack_20 = fStack_38;
        pAStack_1c = (AActor *)fStack_3c;
        (**(code **)(**(int **)pAVar2 + 0x88))
                  (iVar4,fStack_3c,fStack_38,fStack_34,iVar6 - *(int *)(iVar4 + 0xe8),iStack_28,
                   (int)fStack_40 - *(int *)(iVar4 + 0xf0),auStack_78,0,0,0,0);
      }
    }
    *(int *)param_2 = iVar4;
    ExceptionList = pvStack_10;
    return;
  }
  FOutputDevice::Logf(this_00,(wchar_t *)pFVar8);
  ExceptionList = pvStack_10;
  return;
}

