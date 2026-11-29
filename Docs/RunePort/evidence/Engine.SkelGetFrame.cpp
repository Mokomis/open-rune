// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall USkelModel::GetFrame(class AActor *,class FCoords const &,float,class
   FVector *) */

void __thiscall
USkelModel::GetFrame
          (USkelModel *this,AActor *param_1,FCoords *param_2,float param_3,FVector *param_4)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  USkelModel *pUVar5;
  uint uVar6;
  int iVar7;
  float fVar8;
  int iVar9;
  int *piVar10;
  int iVar11;
  FSkelAnimSeq *pFVar12;
  undefined4 *puVar13;
  longlong lVar14;
  float fVar15;
  uint uStack_94;
  FSkelAnimSeq aFStack_84 [60];
  FCacheItem *pFStack_48;
  FSkelAnimSeq *pFStack_44;
  float fStack_40;
  FSkelAnimSeq *pFStack_3c;
  FCacheItem *pFStack_38;
  float fStack_34;
  FSkelAnimSeq *pFStack_30;
  FSkelAnimSeq *pFStack_2c;
  int iStack_28;
  float fStack_24;
  float fStack_20;
  USkelModel *pUStack_1c;
  char cStack_15;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x3e0e  1194
                       ?GetFrame@USkelModel@@QAEXPAVAActor@@ABVFCoords@@MPAVFVector@@@Z */
  puStack_c = &LAB_1041e5f0;
  pvStack_10 = ExceptionList;
  uStack_94 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_94;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  pFStack_48 = (FCacheItem *)0x0;
  cStack_15 = '\x01';
  pUStack_1c = this;
  Profiler::Start(&GProfile,0xce,2);
  uVar6 = (uint)(byte)param_1[0x264];
  if (*(int *)(param_1 + 0x26c) == 0) {
    iVar11 = *(int *)(this + 0x54);
  }
  else {
    iVar11 = *(int *)(*(int *)(param_1 + 0x26c) + 0x54);
  }
  if ((int)uVar6 < 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = iVar11 - 1U;
    if ((int)uVar6 < (int)(iVar11 - 1U)) {
      uVar2 = uVar6;
    }
  }
  param_1[0x264] = SUB41(uVar2,0);
  DAT_105d9447 = param_3 < 0.1;
  *(int *)(this + 0x114) = *(int *)(this + 0x114) + 1;
  DAT_105d9445 = param_3 < 0.8;
  DAT_105d9444 = param_3 < 0.9;
  pFStack_38 = (FCacheItem *)0x0;
  if (*(int *)(param_1 + 0x24) == 0) {
    uVar3 = 0;
  }
  else {
    uVar3 = *(undefined4 *)(*(int *)(param_1 + 0x24) + 4);
  }
  uVar6 = *(int *)(param_1 + 4) * 0x100 + 0x35;
  lVar14 = __allmul(uVar3,0,0,1);
  pFStack_3c = (FSkelAnimSeq *)FMemCache::Get(&GCache,lVar14 + (ulonglong)uVar6,&pFStack_38,8);
  if (pFStack_3c == (FSkelAnimSeq *)0x0) {
    cStack_15 = '\0';
    uStack_8 = CONCAT31(uStack_8._1_3_,1);
    pFStack_2c = pFStack_3c;
    pFStack_3c = (FSkelAnimSeq *)
                 FMemCache::Create(&GCache,lVar14 + (ulonglong)uVar6,&pFStack_38,
                                   *(int *)(pUStack_1c + 0x58) * 0x2c + 0x10,8,0);
    uStack_8 = 0;
  }
  pFStack_2c = pFStack_3c + 8;
  pFVar12 = pFStack_3c + 0x10;
  pFStack_44 = pFVar12;
  if (cStack_15 == '\0') {
    for (iVar11 = 0; iVar11 < 2; iVar11 = iVar11 + 1) {
      *(undefined4 *)(pFStack_3c + iVar11 * 4) = 0;
      *(undefined4 *)(pFStack_2c + iVar11 * 4) = 0x3f800000;
      appMemset(pFVar12,0,*(int *)(pUStack_1c + 0x58) * 0x2c);
    }
  }
  pUVar5 = pUStack_1c;
  DAT_105d9448 = LockDSkel(pUStack_1c,param_1,&pFStack_48);
  Profiler::Start(&GProfile,0xd6,2);
  for (fVar8 = 0.0; fVar15 = 0.0, fStack_40 = fVar8, (int)fVar8 < 2; fVar8 = (float)((int)fVar8 + 1)
      ) {
    if ((fVar8 == 0.0) || (iVar11 = *(int *)(param_1 + 0x27c), iVar11 == 0)) {
      fStack_20 = *(float *)(param_1 + 0x54);
      fVar15 = 3.7510462e-29;
      pFStack_30 = GetAnimSeq(pUVar5,param_1,*(undefined4 *)(param_1 + 0x50));
    }
    else {
      fStack_20 = *(float *)(iVar11 + 0x54);
      fVar15 = 3.7510387e-29;
      pFStack_30 = GetAnimSeq(pUVar5,param_1,*(undefined4 *)(iVar11 + 0x50));
    }
    if ((0.0 <= fStack_20) || (cStack_15 == '\0')) {
      bVar1 = false;
      fStack_34 = fStack_20;
      if (fStack_20 < 0.0) {
        fStack_34 = 0.0;
      }
      pFVar12 = pFStack_30 + 0xc;
      fStack_24 = (float)*(int *)pFVar12 * fStack_34;
      iStack_28 = appFloor(fStack_24);
      fStack_24 = fStack_24 - (float)iStack_28;
      fStack_34 = (float)((iStack_28 + 1) % *(int *)pFVar12);
      if (0.0 <= fStack_24) {
        if (1.0 <= fStack_24) {
          fStack_24 = 1.0;
        }
      }
      else {
        fStack_24 = 0.0;
      }
      *(float *)(pFStack_3c + (int)fVar8 * 4) = fStack_20;
      *(float *)(pFStack_2c + (int)fVar8 * 4) = 1.0 / (float)*(int *)pFVar12;
      pUVar5 = pUStack_1c;
    }
    else {
      iStack_28 = 0;
      fStack_34 = 0.0;
      bVar1 = true;
      fStack_24 = fStack_20 * (float)*(int *)(pFStack_30 + 0xc) + 1.0;
      if (0.0 <= fStack_24) {
        if (1.0 <= fStack_24) {
          fStack_24 = 1.0;
        }
      }
      else {
        fStack_24 = 0.0;
      }
    }
    for (fStack_20 = 0.0; (int)fStack_20 < *(int *)(pUVar5 + 0x58);
        fStack_20 = (float)((int)fStack_20 + 1)) {
      if (*(float *)((int)fStack_20 * 0x8c + 0x18 + *(int *)(pUVar5 + 0x90)) == fVar8) {
        iVar9 = (int)fStack_20 * 0x2c;
        puVar13 = (undefined4 *)(iVar9 + DAT_105d96bc);
        iVar11 = iStack_28;
        if (bVar1) {
          pFVar12 = pFStack_44 + iVar9;
          for (iVar7 = 0xb; fVar8 = fStack_20, iVar7 != 0; iVar7 = iVar7 + -1) {
            *puVar13 = *(undefined4 *)pFVar12;
            pFVar12 = pFVar12 + 4;
            puVar13 = puVar13 + 1;
          }
        }
        else {
          puVar4 = (undefined4 *)GetJointState(pUStack_1c,aFStack_84,(int)pFStack_30,(int)fStack_20)
          ;
          for (iVar7 = 0xb; fVar15 = fStack_20, fVar8 = fStack_34, iVar7 != 0; iVar7 = iVar7 + -1) {
            *puVar13 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar13 = puVar13 + 1;
          }
        }
        puVar13 = (undefined4 *)(iVar9 + DAT_105d96e0);
        puVar4 = (undefined4 *)GetJointState(pUStack_1c,aFStack_84,(int)pFStack_30,(int)fVar15);
        for (iVar7 = 0xb; iVar7 != 0; iVar7 = iVar7 + -1) {
          *puVar13 = *puVar4;
          puVar4 = puVar4 + 1;
          puVar13 = puVar13 + 1;
        }
        fVar15 = (float)(iVar9 + DAT_105d96c8);
        thunk_FUN_103dd5e0(iVar9 + DAT_105d96bc,iVar9 + DAT_105d96e0,fStack_24,fVar15,fVar8,iVar11);
      }
      fVar8 = fStack_40;
      pUVar5 = pUStack_1c;
    }
  }
  if ((DAT_105d9445 != '\0') && (0.0 < *(float *)(param_1 + 0x270))) {
    fVar8 = *(float *)(param_1 + 0x270);
    if ((0.0 <= fVar8) && (fVar15 = fVar8, 1.0 <= fVar8)) {
      fVar15 = 1.0;
    }
    if ((*(int *)(param_1 + 0x278) != 0) &&
       (pFStack_3c = GetAnimSeq(pUStack_1c,param_1,*(undefined4 *)(param_1 + 0x278)),
       pFStack_3c != (FSkelAnimSeq *)0x0)) {
      fStack_40 = *(float *)(param_1 + 0x54);
      if (fStack_40 < 0.0) {
        fStack_40 = 0.0;
      }
      pFVar12 = pFStack_3c + 0xc;
      fStack_20 = (float)*(int *)pFVar12 * fStack_40;
      iStack_28 = appFloor(fStack_20);
      fStack_24 = fStack_20 - (float)iStack_28;
      fStack_34 = (float)((iStack_28 + 1) % *(int *)pFVar12);
      for (fStack_20 = 0.0; (int)fStack_20 < *(int *)(pUStack_1c + 0x58);
          fStack_20 = (float)((int)fStack_20 + 1)) {
        if (((byte)param_1[(int)fStack_20 + 0x300] & 1) != 0) {
          iVar7 = (int)fStack_20 * 0x2c;
          puVar13 = (undefined4 *)(iVar7 + DAT_105d96bc);
          iVar11 = iStack_28;
          puVar4 = (undefined4 *)GetJointState(pUStack_1c,aFStack_84,(int)pFStack_3c,(int)fStack_20)
          ;
          for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
            *puVar13 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar13 = puVar13 + 1;
          }
          puVar13 = (undefined4 *)(iVar7 + DAT_105d96d4);
          fVar8 = fStack_34;
          puVar4 = (undefined4 *)GetJointState(pUStack_1c,aFStack_84,(int)pFStack_3c,(int)fStack_20)
          ;
          for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
            *puVar13 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar13 = puVar13 + 1;
          }
          thunk_FUN_103dd5e0(iVar7 + DAT_105d96bc,iVar7 + DAT_105d96d4,fStack_24,
                             iVar7 + DAT_105d96e0,fVar8,iVar11);
          puVar13 = (undefined4 *)(iVar7 + DAT_105d96c8);
          puVar4 = (undefined4 *)(iVar7 + DAT_105d96bc);
          for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
            *puVar4 = *puVar13;
            puVar13 = puVar13 + 1;
            puVar4 = puVar4 + 1;
          }
          thunk_FUN_103dd5e0(iVar7 + DAT_105d96bc,iVar7 + DAT_105d96e0,fVar15,iVar7 + DAT_105d96c8,
                             fVar8,iVar11);
        }
      }
    }
  }
  fVar8 = *(float *)(param_1 + 0x54);
  if ((!NAN(fVar8) && -0.01 < fVar8 != (fVar8 == -0.01)) || (cStack_15 == '\0')) {
    for (iVar11 = 0; iVar11 < *(int *)(pUStack_1c + 0x58); iVar11 = iVar11 + 1) {
      puVar13 = (undefined4 *)(iVar11 * 0x2c + DAT_105d96c8);
      pFVar12 = pFStack_44 + iVar11 * 0x2c;
      for (iVar9 = 0xb; iVar9 != 0; iVar9 = iVar9 + -1) {
        *(undefined4 *)pFVar12 = *puVar13;
        puVar13 = puVar13 + 1;
        pFVar12 = pFVar12 + 4;
      }
    }
  }
  Profiler::Stop(&GProfile,0xd6,2);
  Profiler::Start(&GProfile,0xd7,2);
  thunk_FUN_103dfca0(param_1,&DAT_105d96c8);
  Profiler::Stop(&GProfile,0xd7,2);
  Profiler::Start(&GProfile,0xd8,2);
  SetAnimFrame(pUStack_1c,param_2,param_1);
  Profiler::Stop(&GProfile,0xd8,2);
  Profiler::Start(&GProfile,0xd9,2);
  if (param_4 != (FVector *)0x0) {
    pUVar5 = *(USkelModel **)(param_1 + 0x26c);
    if (*(USkelModel **)(param_1 + 0x26c) == (USkelModel *)0x0) {
      pUVar5 = pUStack_1c;
    }
    piVar10 = (int *)((uint)(byte)param_1[0x264] * 0xf4 + *(int *)(pUVar5 + 0x84));
    for (iVar11 = 0; iVar11 < *piVar10; iVar11 = iVar11 + 1) {
      if (*(int *)(piVar10[0x30] + iVar11 * 4) == 0) {
        TransformVertex(pUStack_1c,param_1,(Vertex *)(piVar10[5] + iVar11 * 0x24),
                        param_4 + iVar11 * 0xc);
      }
    }
  }
  Profiler::Stop(&GProfile,0xd9,2);
  UnlockDSkel(pUStack_1c,pFStack_48);
  *(int *)(pFStack_38 + 0x10) = *(int *)(pFStack_38 + 0x10) + -0x1000000;
  Profiler::Stop(&GProfile,0xce,2);
  ExceptionList = pvStack_10;
  return;
}

