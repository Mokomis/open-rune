// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall USkelModel::SetAnimFrame(class FCoords const &,class AActor *) */

void __thiscall USkelModel::SetAnimFrame(USkelModel *this,FCoords *param_1,AActor *param_2)

{
  FVector *this_00;
  uint uVar1;
  undefined4 uVar2;
  uint *puVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  FCoords *pFVar7;
  undefined4 auStack_100 [9];
  undefined4 uStack_dc;
  uint uStack_d0;
  FCoords aFStack_c0 [56];
  undefined4 uStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined1 *puStack_58;
  void *pvStack_54;
  undefined1 *puStack_50;
  undefined4 uStack_4c;
  undefined1 auStack_48 [4];
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_34;
  undefined4 uStack_30;
  undefined4 uStack_2c;
  float fStack_28;
  float fStack_24;
  float afStack_20 [2];
  uint uStack_18;
  USkelModel *pUStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  
                    /* 0x2a0e  1716  ?SetAnimFrame@USkelModel@@QAEXABVFCoords@@PAVAActor@@@Z */
  puStack_50 = &LAB_1041e270;
  pvStack_54 = ExceptionList;
  uStack_d0 = DAT_1049fd00 ^ (uint)auStack_48;
  puStack_58 = (undefined1 *)&uStack_d0;
  ExceptionList = &pvStack_54;
  uVar1 = *(uint *)(param_2 + 0x1b4);
  uStack_4c = 0;
  DAT_105d9440 = param_2;
  if (((uVar1 & 0x2000) != 0) && (*(int *)(param_2 + 0x1b8) != 0)) {
    *(uint *)(param_2 + 0x1b4) = (*(uint *)(*(int *)(param_2 + 0x1b8) + 0x1b4) ^ uVar1) & 4 ^ uVar1;
  }
  puVar3 = &uStack_d0;
  if (((byte)param_2[0x1b4] & 4) != 0) {
    uStack_44 = 0x3f800000;
    uStack_40 = 0;
    uStack_3c = 0;
    uStack_34 = 0;
    uStack_30 = 0;
    uStack_2c = 0;
    uStack_88 = 0;
    uStack_84 = 0;
    uStack_7c = 0x3f800000;
    uStack_80 = 0;
    uStack_78 = 0;
    uStack_70 = 0;
    fStack_10 = 1.0;
    uStack_74 = 0;
    uStack_6c = 0x3f800000;
    fStack_c = 1.0;
    uStack_64 = 0;
    uStack_68 = 0;
    fStack_8 = -1.0;
    uStack_60 = 0;
    afStack_20[1] = 0.0;
    fStack_28 = 1.0;
    uStack_5c = 0x3f800000;
    fStack_24 = 1.0;
    afStack_20[0] = -1.0;
    uStack_18 = 0;
    pUStack_14 = this;
    FCoords::operator*=((FCoords *)&uStack_88,(FScale *)&fStack_28);
    for (iVar5 = 0; param_2 = DAT_105d9440, this = pUStack_14, puVar3 = (uint *)puStack_58,
        iVar5 < *(int *)(pUStack_14 + 0x58); iVar5 = iVar5 + 1) {
      iVar6 = iVar5 * 0x2c;
      this_00 = (FVector *)(iVar6 + DAT_105d96c8);
      uStack_dc = 0x103e07cd;
      puVar4 = (undefined4 *)FVector::TransformPointBy(this_00,(FCoords *)&fStack_10);
      *(undefined4 *)this_00 = *puVar4;
      *(undefined4 *)(this_00 + 4) = puVar4[1];
      *(undefined4 *)(this_00 + 8) = puVar4[2];
      *(int *)(iVar6 + 0xc + DAT_105d96c8) = 0x10000 - *(int *)(iVar6 + 0xc + DAT_105d96c8);
      *(int *)(iVar6 + 0x14 + DAT_105d96c8) = 0x10000 - *(int *)(iVar6 + 0x14 + DAT_105d96c8);
    }
  }
  puStack_58 = (undefined1 *)puVar3;
  pFVar7 = aFStack_c0;
  for (iVar5 = 0xc; iVar5 != 0; iVar5 = iVar5 + -1) {
    *(undefined4 *)pFVar7 = *(undefined4 *)param_1;
    param_1 = param_1 + 4;
    pFVar7 = pFVar7 + 4;
  }
  fStack_10 = *(float *)(this + 0x6c) + *(float *)(param_2 + 0x15c) + *(float *)(param_2 + 0xdc);
  fStack_c = *(float *)(this + 0x70) + *(float *)(param_2 + 0xe0) + *(float *)(param_2 + 0x160);
  pUStack_14 = (USkelModel *)
               (*(float *)(this + 0x74) + *(float *)(param_2 + 0xe4) + *(float *)(param_2 + 0x164));
  fStack_8 = (float)pUStack_14;
  FCoords::operator*=(aFStack_c0,(FVector *)&fStack_10);
  if (((*(uint *)(DAT_105d9440 + 0x1b4) & 4) != 0) &&
     ((*(uint *)(DAT_105d9440 + 0x1b4) & 0x2000) == 0)) {
    afStack_20[0] = 0.0;
    afStack_20[1] = 4.59177e-41;
    uStack_18 = 0;
    FCoords::operator*=(aFStack_c0,(FRotator *)afStack_20);
  }
  FCoords::operator*=(aFStack_c0,(FRotator *)(DAT_105d9440 + 0xe8));
  FCoords::operator*=(aFStack_c0,(FRotator *)(this + 0x78));
  if (*(float *)(DAT_105d9440 + 0x158) != 1.0) {
    fStack_28 = *(float *)(DAT_105d9440 + 0x158);
    uStack_18 = uStack_18 & 0xffffff00;
    afStack_20[1] = 0.0;
    fStack_24 = fStack_28;
    afStack_20[0] = fStack_28;
    fStack_10 = fStack_28;
    fStack_c = fStack_28;
    fStack_8 = fStack_28;
    FCoords::operator*=(aFStack_c0,(FScale *)&fStack_28);
  }
  uVar2 = *(undefined4 *)(this + 0x68);
  pFVar7 = aFStack_c0;
  puVar4 = auStack_100;
  for (iVar5 = 0xc; iVar5 != 0; iVar5 = iVar5 + -1) {
    *puVar4 = *(undefined4 *)pFVar7;
    pFVar7 = pFVar7 + 4;
    puVar4 = puVar4 + 1;
  }
  uStack_4c = CONCAT31(uStack_4c._1_3_,1);
  CalculateChildBones(this,uVar2);
  ExceptionList = pvStack_54;
  return;
}

