// Ghidra pseudocode, not buildable original source.

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: virtual int __thiscall USkelModel::LineCheck(struct FCheckResult &,class AActor *,class
   FVector,class FVector,class FVector,unsigned long) */

int __thiscall
USkelModel::LineCheck
          (USkelModel *this,int param_1,FPlane *param_2,undefined4 param_4,undefined4 param_5,
          undefined4 param_6,undefined4 param_7,undefined4 param_8,undefined4 param_9,
          undefined4 param_10,undefined4 param_11,undefined4 param_12,uint param_13)

{
  float fVar1;
  int *piVar2;
  UObject *pUVar3;
  USkelModel *pUVar4;
  uint *puVar5;
  undefined4 *puVar6;
  int iVar7;
  UFunction *pUVar8;
  int iVar9;
  int iVar10;
  byte bVar11;
  int iVar12;
  FCacheItem *pFVar13;
  FPlane *pFVar14;
  int iVar15;
  uint uStack_120;
  FPlane aFStack_110 [4];
  float afStack_10c [23];
  FCoords aFStack_b0 [16];
  FPlane aFStack_a0 [4];
  float afStack_9c [11];
  undefined1 auStack_70 [4];
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  float fStack_4c;
  undefined1 *puStack_40;
  void *pvStack_3c;
  undefined1 *puStack_38;
  undefined4 uStack_34;
  undefined1 auStack_30 [12];
  int *piStack_24;
  FCacheItem *pFStack_20;
  UObject *pUStack_1c;
  FCacheItem *pFStack_18;
  int iStack_14;
  int iStack_10;
  FCacheItem *pFStack_c;
  USkelModel *pUStack_8;
  
                    /* 0x1483  1426
                       ?LineCheck@USkelModel@@UAEHAAUFCheckResult@@PAVAActor@@VFVector@@22K@Z */
  pUVar3 = (UObject *)param_2;
  puStack_38 = &LAB_1041e680;
  pvStack_3c = ExceptionList;
  uStack_120 = DAT_1049fd00 ^ (uint)auStack_30;
  puStack_40 = (undefined1 *)&uStack_120;
  ExceptionList = &pvStack_3c;
  uStack_34 = 0;
  pUStack_8 = this;
  if ((param_13 & 0x40) == 0) {
    puVar5 = &uStack_120;
    if ((char)param_13 < '\0') {
      iStack_14 = 0;
      pFStack_c = (FCacheItem *)0x1;
      *(undefined4 *)(param_1 + 0x28) = 0;
      *(undefined4 *)(param_1 + 0x2c) = 0;
      puVar5 = &uStack_120;
      if (param_2 == (FPlane *)0x0) {
        appFailAssert("Owner",".\\UnSkel.cpp",0x139);
        puVar5 = (uint *)puStack_40;
      }
      puStack_40 = (undefined1 *)puVar5;
      EnsureLatestCoords(this,(AActor *)param_2);
      iVar7 = 0;
      while (iVar7 < *(int *)(pUStack_8 + 0x58)) {
        if (((byte)pUVar3[iVar7 + 0x300] & 0x10) == 0) {
LAB_103e42bd:
          iVar7 = iVar7 + 1;
        }
        else {
          param_2 = aFStack_110;
          pFStack_18 = (FCacheItem *)0x40000000;
          iStack_14 = 1;
          iStack_10 = 6;
          while (iStack_10 = iStack_10 + -1, -1 < iStack_10) {
            FPlane::FPlane(param_2);
            param_2 = param_2 + 0x10;
          }
          DAT_105d9448 = LockDSkel(pUStack_8,(AActor *)pUVar3,&pFStack_20);
          param_2 = (FPlane *)0x0;
          while ((int)param_2 < 6) {
            fVar1 = *(float *)(pUVar3 + 0x158);
            iVar9 = iVar7 * 0x8c + *(int *)(pUStack_8 + 0x90);
            iVar10 = (int)param_2 * 0x10;
            iVar15 = iVar9 + 0x2c + iVar10;
            pFVar14 = aFStack_110 + iVar10;
            *(undefined4 *)pFVar14 = *(undefined4 *)(iVar9 + 0x2c + iVar10);
            afStack_10c[(int)param_2 * 4] = *(float *)(iVar15 + 4);
            afStack_10c[(int)param_2 * 4 + 1] = *(float *)(iVar15 + 8);
            afStack_10c[(int)param_2 * 4 + 2] = *(float *)(iVar15 + 0xc);
            if (fVar1 != 1.0) {
              afStack_10c[(int)param_2 * 4 + 2] =
                   *(float *)(pUVar3 + 0x158) * *(float *)(pUVar3 + 0x158) *
                   afStack_10c[(int)param_2 * 4 + 2];
            }
            puVar6 = (undefined4 *)FPlane::TransformPlaneByOrtho(pFVar14,aFStack_b0);
            *(undefined4 *)pFVar14 = *puVar6;
            afStack_10c[(int)param_2 * 4] = (float)puVar6[1];
            afStack_10c[(int)param_2 * 4 + 1] = (float)puVar6[2];
            afStack_10c[(int)param_2 * 4 + 2] = (float)puVar6[3];
            param_2 = (FPlane *)((int)param_2 + 1);
          }
          UnlockDSkel(pUStack_8,pFStack_20);
          iVar15 = LineCheckJointBox(pUStack_8,auStack_70,pUVar3,param_4,param_5,param_6,param_7,
                                     param_8,param_9,param_10,param_11,param_12,param_13,aFStack_110
                                    );
          if ((iVar15 != 0) || ((float)pFStack_18 <= fStack_4c)) goto LAB_103e42bd;
          *(float *)(param_1 + 0x24) = fStack_4c;
          *(undefined4 *)(param_1 + 8) = uStack_68;
          *(undefined4 *)(param_1 + 0xc) = uStack_64;
          *(undefined4 *)(param_1 + 0x14) = uStack_5c;
          *(undefined4 *)(param_1 + 0x10) = uStack_60;
          *(undefined4 *)(param_1 + 0x18) = uStack_58;
          *(undefined4 *)(param_1 + 0x1c) = uStack_54;
          *(undefined4 *)(param_1 + 4) = uStack_6c;
          *(undefined4 *)(param_1 + 0x2c) = 0;
          *(undefined4 *)(param_1 + 0x28) = 0;
          *(USkelModel **)(param_1 + 0x20) = pUStack_8;
          pFStack_c = (FCacheItem *)0x0;
          bVar11 = (byte)iVar7;
          if (iVar7 < 0x20) {
            iVar7 = iVar7 + 1;
            *(int *)(param_1 + 0x28) = 1 << (bVar11 & 0x1f);
          }
          else {
            if (0x3f < iVar7) goto LAB_103e42bd;
            iVar7 = iVar7 + 1;
            *(int *)(param_1 + 0x2c) = 1 << (bVar11 - 0x20 & 0x1f);
          }
        }
      }
      puVar5 = (uint *)puStack_40;
      if (iStack_14 != 0) {
        ExceptionList = pvStack_3c;
        return (int)pFStack_c;
      }
    }
  }
  else {
    puVar5 = &uStack_120;
    if (((param_2 != (FPlane *)0x0) &&
        (puVar5 = &uStack_120, ((byte)*(UObject *)(param_2 + 0x1f8) & 0x40) != 0)) &&
       (puVar5 = &uStack_120, DAT_105cc7dc != (int *)0x0)) {
      puStack_40 = (undefined1 *)&uStack_120;
      EnsureLatestCoords(this,(AActor *)param_2);
      for (pFVar13 = (FCacheItem *)0x0; puVar5 = (uint *)puStack_40,
          (int)pFVar13 < *(int *)(pUStack_8 + 0x58); pFVar13 = pFVar13 + 1) {
        if (((byte)(pFVar13 + 0x300)[(int)pUVar3] & 0x10) != 0) {
          _vector_constructor_iterator_(aFStack_a0,0x10,6,FPlane_exref);
          DAT_105d9448 = LockDSkel(pUStack_8,(AActor *)pUVar3,&pFStack_c);
          param_2 = (FPlane *)0x0;
          while ((int)param_2 < 6) {
            fVar1 = *(float *)(pUVar3 + 0x158);
            puVar6 = (undefined4 *)
                     ((int)pFVar13 * 0x8c + *(int *)(pUStack_8 + 0x90) + 0x2c + (int)param_2 * 0x10)
            ;
            pFVar14 = aFStack_a0 + (int)param_2 * 0x10;
            *(undefined4 *)pFVar14 = *puVar6;
            afStack_9c[(int)param_2 * 4] = (float)puVar6[1];
            afStack_9c[(int)param_2 * 4 + 1] = (float)puVar6[2];
            afStack_9c[(int)param_2 * 4 + 2] = (float)puVar6[3];
            if (fVar1 != 1.0) {
              afStack_9c[(int)param_2 * 4 + 2] =
                   *(float *)(pUVar3 + 0x158) * *(float *)(pUVar3 + 0x158) *
                   afStack_9c[(int)param_2 * 4 + 2];
            }
            puVar6 = (undefined4 *)FPlane::TransformPlaneByOrtho(pFVar14,aFStack_b0);
            *(undefined4 *)pFVar14 = *puVar6;
            afStack_9c[(int)param_2 * 4] = (float)puVar6[1];
            afStack_9c[(int)param_2 * 4 + 1] = (float)puVar6[2];
            afStack_9c[(int)param_2 * 4 + 2] = (float)puVar6[3];
            param_2 = (FPlane *)((int)param_2 + 1);
          }
          UnlockDSkel(pUStack_8,pFStack_c);
          iVar7 = LineCheckJointBox(pUStack_8,param_1,pUVar3,param_4,param_5,param_6,param_7,param_8
                                    ,param_9,param_10,param_11,param_12,param_13,aFStack_a0);
          piVar2 = DAT_105cc7dc;
          if (iVar7 == 0) {
            pUStack_1c = pUVar3;
            pFStack_18 = pFVar13;
            pUVar8 = UObject::FindFunctionChecked((UObject *)DAT_105cc7dc,_ENGINE_TouchJointOf,0);
            (**(code **)(*piVar2 + 0x10))(pUVar8,&pUStack_1c,0);
            piStack_24 = DAT_105cc7dc;
            pFStack_20 = pFVar13;
            pUVar8 = UObject::FindFunctionChecked(pUVar3,_ENGINE_JointTouchedBy,0);
            (**(code **)(*(int *)pUVar3 + 0x10))(pUVar8,&piStack_24,0);
          }
        }
      }
    }
  }
  puStack_40 = (undefined1 *)puVar5;
  if (((byte)pUVar3[0x1f8] & 0x20) != 0) {
    iStack_14 = 0;
    iStack_10 = 1;
    EnsureLatestCoords(pUStack_8,(AActor *)pUVar3);
    iVar7 = 0;
    while (iVar7 < *(int *)(pUStack_8 + 0x58)) {
      if (((byte)pUVar3[iVar7 + 0x300] & 0x10) == 0) {
LAB_103e44da:
        iVar7 = iVar7 + 1;
      }
      else {
        iStack_14 = 1;
        pFStack_20 = (FCacheItem *)0x40000000;
        pFStack_c = (FCacheItem *)0x6;
        pFVar14 = aFStack_110;
        while (pFStack_c = pFStack_c + -1, -1 < (int)pFStack_c) {
          FPlane::FPlane(pFVar14);
          pFVar14 = pFVar14 + 0x10;
        }
        DAT_105d9448 = LockDSkel(pUStack_8,(AActor *)pUVar3,&pFStack_18);
        for (iVar15 = 0; pUVar4 = pUStack_8, iVar15 < 6; iVar15 = iVar15 + 1) {
          fVar1 = *(float *)(pUVar3 + 0x158);
          iVar10 = iVar7 * 0x8c + *(int *)(pUStack_8 + 0x90);
          iVar12 = iVar15 * 0x10;
          iVar9 = iVar10 + 0x2c + iVar12;
          pFVar14 = aFStack_110 + iVar12;
          *(undefined4 *)pFVar14 = *(undefined4 *)(iVar10 + 0x2c + iVar12);
          afStack_10c[iVar15 * 4] = *(float *)(iVar9 + 4);
          afStack_10c[iVar15 * 4 + 1] = *(float *)(iVar9 + 8);
          afStack_10c[iVar15 * 4 + 2] = *(float *)(iVar9 + 0xc);
          if (fVar1 != 1.0) {
            afStack_10c[iVar15 * 4 + 2] =
                 *(float *)(pUVar3 + 0x158) * *(float *)(pUVar3 + 0x158) *
                 afStack_10c[iVar15 * 4 + 2];
          }
          puVar6 = (undefined4 *)FPlane::TransformPlaneByOrtho(pFVar14,aFStack_b0);
          *(undefined4 *)pFVar14 = *puVar6;
          afStack_10c[iVar15 * 4] = (float)puVar6[1];
          afStack_10c[iVar15 * 4 + 1] = (float)puVar6[2];
          afStack_10c[iVar15 * 4 + 2] = (float)puVar6[3];
        }
        UnlockDSkel(pUStack_8,pFStack_18);
        iVar15 = LineCheckJointBox(pUVar4,auStack_70,pUVar3,param_4,param_5,param_6,param_7,param_8,
                                   param_9,param_10,param_11,param_12,param_13,aFStack_110);
        if ((iVar15 != 0) || ((float)pFStack_20 <= fStack_4c)) goto LAB_103e44da;
        *(float *)(param_1 + 0x24) = fStack_4c;
        *(undefined4 *)(param_1 + 8) = uStack_68;
        *(undefined4 *)(param_1 + 0x14) = uStack_5c;
        *(undefined4 *)(param_1 + 0xc) = uStack_64;
        *(undefined4 *)(param_1 + 4) = uStack_6c;
        *(undefined4 *)(param_1 + 0x10) = uStack_60;
        *(undefined4 *)(param_1 + 0x18) = uStack_58;
        *(undefined4 *)(param_1 + 0x2c) = 0;
        iStack_10 = 0;
        *(undefined4 *)(param_1 + 0x1c) = uStack_54;
        *(int *)(param_1 + 0x28) = iVar7;
        *(USkelModel **)(param_1 + 0x20) = pUVar4;
        iVar7 = iVar7 + 1;
      }
    }
    if (iStack_14 != 0) {
      ExceptionList = pvStack_3c;
      return iStack_10;
    }
  }
  iVar7 = UPrimitive::LineCheck
                    ((UPrimitive *)pUStack_8,param_1,pUVar3,param_4,param_5,param_6,param_7,param_8,
                     param_9,param_10,param_11,param_12,param_13);
  ExceptionList = pvStack_3c;
  return iVar7;
}

