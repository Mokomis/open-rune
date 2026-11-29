// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execGetJointRot(struct FFrame &,void * const) */

void __thiscall AActor::execGetJointRot(AActor *this,FFrame *param_1,void *param_2)

{
  FFrame *pFVar1;
  USkelModel *this_00;
  FFrame *pFVar2;
  DynSkel *pDVar3;
  FCoords *pFVar4;
  undefined4 *puVar5;
  int iVar6;
  int iVar7;
  FCoords *pFVar8;
  uint uStack_cc;
  FCoords aFStack_8c [48];
  undefined1 *puStack_5c;
  void *pvStack_58;
  undefined1 *puStack_54;
  undefined4 uStack_50;
  FCoords aFStack_4c [68];
  int iStack_8;
  
                    /* 0x19bf  2183  ?execGetJointRot@AActor@@QAEXAAUFFrame@@QAX@Z */
  pFVar2 = param_1;
  puStack_54 = &LAB_1041d990;
  pvStack_58 = ExceptionList;
  uStack_cc = DAT_1049fd00 ^ (uint)aFStack_4c;
  puStack_5c = (undefined1 *)&uStack_cc;
  ExceptionList = &pvStack_58;
  uStack_50 = 0;
  iStack_8 = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&iStack_8);
  pFVar1 = pFVar2 + 0xc;
  *(int *)pFVar1 = *(int *)pFVar1 + 1;
  this_00 = *(USkelModel **)(this + 0x268);
  if (this_00 == (USkelModel *)0x0) {
    *(undefined4 *)param_2 = 0;
    *(undefined4 *)((int)param_2 + 4) = 0;
    *(undefined4 *)((int)param_2 + 8) = 0;
  }
  else {
    if ((iStack_8 < *(int *)(this_00 + 0x58)) && (-1 < iStack_8)) {
      USkelModel::EnsureLatestCoords(this_00,this);
      pDVar3 = USkelModel::LockDSkel(*(USkelModel **)(this + 0x268),this,(FCacheItem **)&param_1);
      iVar7 = *(int *)(this + 0x268);
      puVar5 = (undefined4 *)(iStack_8 * 0xa0 + 0x18 + *(int *)pDVar3);
      pFVar4 = aFStack_8c;
      for (iVar6 = 0xc; iVar6 != 0; iVar6 = iVar6 + -1) {
        *(undefined4 *)pFVar4 = *puVar5;
        puVar5 = puVar5 + 1;
        pFVar4 = pFVar4 + 4;
      }
      pFVar4 = FCoords::operator/=(aFStack_8c,(FRotator *)(iVar7 + 0x78));
      pFVar8 = aFStack_4c;
      for (iVar7 = 0xc; iVar7 != 0; iVar7 = iVar7 + -1) {
        *(undefined4 *)pFVar8 = *(undefined4 *)pFVar4;
        pFVar4 = pFVar4 + 4;
        pFVar8 = pFVar8 + 4;
      }
      pFVar4 = (FCoords *)FCoords::Transpose(aFStack_4c);
      puVar5 = (undefined4 *)FCoords::OrthoRotation(pFVar4);
      *(undefined4 *)param_2 = *puVar5;
      *(undefined4 *)((int)param_2 + 4) = puVar5[1];
      *(undefined4 *)((int)param_2 + 8) = puVar5[2];
      USkelModel::UnlockDSkel(*(USkelModel **)(this + 0x268),(FCacheItem *)param_1);
      ExceptionList = pvStack_58;
      return;
    }
    *(undefined4 *)param_2 = 0;
    *(undefined4 *)((int)param_2 + 4) = 0;
    *(undefined4 *)((int)param_2 + 8) = 0;
  }
  FOutputDevice::Logf((FOutputDevice *)0x0,(wchar_t *)pFVar2);
  ExceptionList = pvStack_58;
  return;
}

