// Ghidra pseudocode, not buildable original source.

/* public: virtual struct FCheckResult * __thiscall ULevel::MultiLineCheck(class FMemStack &,class
   FVector,class FVector,class FVector,int,class ALevelInfo *,unsigned char) */

FCheckResult * __thiscall
ULevel::MultiLineCheck
          (ULevel *this,FMemStack *param_1,float param_3,float param_4,float param_5,float param_6,
          float param_7,float param_8,undefined4 param_9,undefined4 param_10,undefined4 param_11,
          float param_12,float param_13,float param_14)

{
  FCheckResult *pFVar1;
  int iVar2;
  uint *puVar3;
  float *pfVar4;
  UClass *pUVar5;
  float *pfVar6;
  uint uVar7;
  FCheckResult *pFVar8;
  int iVar9;
  int iVar10;
  float *pfVar11;
  FCheckResult *pFVar12;
  float fVar13;
  uint uStack_c88;
  float afStack_c78 [4];
  float fStack_c68;
  float fStack_c64;
  float fStack_c60;
  float fStack_c5c;
  float fStack_c54;
  undefined1 auStack_78 [24];
  float fStack_60;
  float fStack_5c;
  ULevel *pUStack_58;
  int iStack_48;
  int iStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  ULevel *pUStack_20;
  float fStack_1c;
  uint uStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x210d  1455
                       ?MultiLineCheck@ULevel@@UAEPAUFCheckResult@@AAVFMemStack@@VFVector@@11HPAVALevelInfo@@E@Z
                        */
  fVar13 = param_13;
  puStack_c = &LAB_1041a470;
  pvStack_10 = ExceptionList;
  uStack_c88 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_c88;
  ExceptionList = &pvStack_10;
  uStack_18 = 0;
  iVar9 = 0x40;
  do {
    iVar9 = iVar9 + -1;
  } while (-1 < iVar9);
  fStack_24 = 1.0;
  iStack_48 = 0;
  iStack_44 = 0;
  uStack_8 = 1;
  pUStack_20 = this;
  puVar3 = &uStack_c88;
  if ((param_13 != 0.0) &&
     (iVar9 = (**(code **)(**(int **)(*(int *)((int)param_13 + 0x68) + 0x98) + 0x58))
                        (afStack_c78,0,param_3,param_4,param_5,param_6,param_7,param_8,param_9,
                         param_10,param_11,(uint)param_14 & 0xff), puVar3 = (uint *)puStack_14,
     iVar9 == 0)) {
    afStack_c78[1] = fVar13;
    param_13 = afStack_c78[2] - param_6;
    iStack_44 = 1;
    fStack_3c = afStack_c78[3] - param_7;
    fStack_38 = fStack_c68 - param_8;
    fStack_40 = param_13;
    fStack_24 = fStack_3c;
    fStack_1c = fStack_38;
    fVar13 = FVector::Size((FVector *)&fStack_40);
    fStack_24 = ((fVar13 + 5.0) * fStack_c54) / (fVar13 + 0.0001);
    if (1.0 <= fStack_24) {
      fStack_24 = 1.0;
    }
    param_3 = fStack_24 * (param_3 - param_6) + param_6;
    param_4 = param_7 + (param_4 - param_7) * fStack_24;
    param_5 = param_8 + fStack_24 * (param_5 - param_8);
    if (fStack_c54 < 0.01) {
      iStack_48 = 1;
    }
    uStack_18 = uStack_18 + 1;
    param_13 = param_3;
    fStack_34 = param_3;
    fStack_30 = param_4;
    fStack_2c = param_5;
    fStack_28 = param_5;
    fStack_1c = param_4;
    puVar3 = (uint *)puStack_14;
  }
  puStack_14 = (undefined1 *)puVar3;
  uVar7 = uStack_18;
  uStack_8 = 3;
  if ((param_12 != 0.0) && (*(int **)(pUStack_20 + 0xf8) != (int *)0x0)) {
    pfVar4 = (float *)(**(code **)(**(int **)(pUStack_20 + 0xf8) + 0x10))
                                (param_1,param_3,param_4,param_5,param_6,param_7,param_8,param_9,
                                 param_10,param_11,param_14);
    while ((pfVar4 != (float *)0x0 && (uVar7 < 0x40))) {
      if (iStack_48 == 0) {
LAB_1038f8e2:
        if (iStack_44 != 0) {
          for (pUVar5 = *(UClass **)((AActor *)pfVar4[1] + 0x24); pUVar5 != (UClass *)0x0;
              pUVar5 = *(UClass **)(pUVar5 + 0x28)) {
            if (pUVar5 == &AMover::PrivateStaticClass) goto LAB_1038f90f;
          }
          iVar9 = AActor::IsPolyobj((AActor *)pfVar4[1]);
          if (iVar9 != 0) {
LAB_1038f90f:
            if (((fStack_c64 == pfVar4[5]) && (fStack_c60 == pfVar4[6])) &&
               (fStack_c5c == pfVar4[7])) {
              param_13 = pfVar4[2] - afStack_c78[2];
              param_12 = pfVar4[4] - fStack_c68;
              param_14 = param_12 * param_12 +
                         param_13 * param_13 +
                         (pfVar4[3] - afStack_c78[3]) * (pfVar4[3] - afStack_c78[3]);
              if (param_14 < 4.0) {
                FVector::operator-((FVector *)&param_3,(FVector *)&fStack_34);
                param_14 = FVector::Size((FVector *)&fStack_34);
                param_14 = param_14 + 0.0001;
                pfVar6 = (float *)FVector::operator/((FVector *)&fStack_34,(float)auStack_78);
                fStack_34 = *pfVar6;
                fStack_30 = pfVar6[1];
                fStack_2c = pfVar6[2];
                fStack_40 = afStack_c78[2] - fStack_34 * 2.0;
                fStack_3c = afStack_c78[3] - fStack_30 * 2.0;
                fStack_38 = fStack_c68 - fStack_2c * 2.0;
                pfVar4[2] = fStack_40;
                pfVar4[3] = fStack_3c;
                pfVar4[4] = fStack_38;
                param_13 = pfVar4[2] - param_6;
                param_12 = pfVar4[3] - param_7;
                pUStack_58 = (ULevel *)(pfVar4[4] - param_8);
                fStack_60 = param_13;
                fStack_5c = param_12;
                pUStack_20 = pUStack_58;
                param_13 = FVector::Size((FVector *)&fStack_60);
                pfVar4[9] = param_13 / param_14;
              }
            }
          }
        }
        pfVar4[9] = fStack_24 * pfVar4[9];
        uVar7 = uStack_18 + 1;
        pfVar6 = pfVar4;
        pfVar11 = afStack_c78 + uStack_18 * 0xc;
        for (iVar9 = 0xc; uStack_18 = uVar7, iVar9 != 0; iVar9 = iVar9 + -1) {
          *pfVar11 = *pfVar6;
          pfVar6 = pfVar6 + 1;
          pfVar11 = pfVar11 + 1;
        }
      }
      else {
        for (pUVar5 = *(UClass **)((int)pfVar4[1] + 0x24); pUVar5 != (UClass *)0x0;
            pUVar5 = *(UClass **)(pUVar5 + 0x28)) {
          if (pUVar5 == &AMover::PrivateStaticClass) goto LAB_1038f8e2;
        }
        iVar9 = AActor::IsPolyobj((AActor *)pfVar4[1]);
        if (iVar9 != 0) goto LAB_1038f8e2;
      }
      pfVar4 = (float *)*pfVar4;
    }
  }
  pFVar8 = (FCheckResult *)0x0;
  uStack_8 = 0;
  if (uVar7 != 0) {
    appQsort(afStack_c78,uVar7,0x30,(_func_int_void_ptr_void_ptr *)&LAB_10302f72);
    pFVar8 = (FCheckResult *)FMemStack::PushBytes(param_1,uVar7 * 0x30,8);
    iVar9 = 0;
    while (iVar9 < (int)uVar7) {
      pFVar1 = pFVar8 + iVar9 * 0x30;
      iVar2 = iVar9 * 0xc;
      iVar9 = iVar9 + 1;
      pfVar4 = afStack_c78 + iVar2;
      pFVar12 = pFVar1;
      for (iVar10 = 0xc; iVar10 != 0; iVar10 = iVar10 + -1) {
        *(float *)pFVar12 = *pfVar4;
        pfVar4 = pfVar4 + 1;
        pFVar12 = pFVar12 + 4;
      }
      uVar7 = uStack_18;
      if (iVar9 < (int)uStack_18) {
        *(FCheckResult **)pFVar1 = pFVar1 + 0x30;
      }
      else {
        *(undefined4 *)pFVar1 = 0;
      }
    }
  }
  ExceptionList = pvStack_10;
  return pFVar8;
}

