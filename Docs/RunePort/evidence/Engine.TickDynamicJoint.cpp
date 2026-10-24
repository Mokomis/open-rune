// Ghidra pseudocode, not buildable original source.

void FUN_103e1730(float param_1,AActor *param_2,int param_3)

{
  FVector *pFVar1;
  FVector *this;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  AActor AVar7;
  uint *puVar8;
  float *pfVar9;
  undefined4 *puVar10;
  int iVar11;
  int *piVar12;
  undefined4 *puVar13;
  int in_ECX;
  float10 fVar14;
  float fVar15;
  float fVar16;
  int iVar17;
  int iVar18;
  float fVar19;
  uint uStack_98;
  FCoords local_88 [12];
  float local_7c;
  float local_78;
  float local_74;
  float local_70;
  float local_6c;
  float local_68;
  float local_64;
  float local_60;
  float local_5c;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_1041e3f0;
  local_10 = ExceptionList;
  uStack_98 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_98;
  ExceptionList = &local_10;
  local_18 = 1.0;
  AVar7 = param_2[param_3 + 0x300];
  local_1c = 2000.0;
  local_8 = 0;
  if ((char)AVar7 < '\0') {
    local_14 = (undefined1 *)&uStack_98;
    if (*(int *)GIsEditor_exref == 0) {
      local_14 = (undefined1 *)&uStack_98;
      AActor::eventGetAccelJointParms(param_2,param_3,&local_18,&local_1c);
    }
    local_50 = *(float *)(in_ECX + 0x50);
    local_58 = *(float *)(in_ECX + 0x48);
    local_54 = *(float *)(in_ECX + 0x4c);
    pFVar1 = (FVector *)(in_ECX + 0x48);
    *(float *)(in_ECX + 0x54) = *(float *)(in_ECX + 0x54) + param_1 * *(float *)(in_ECX + 0x60);
    *(float *)(in_ECX + 0x58) = *(float *)(in_ECX + 0x58) + *(float *)(in_ECX + 100) * param_1;
    *(float *)(in_ECX + 0x5c) = *(float *)(in_ECX + 0x68) * param_1 + *(float *)(in_ECX + 0x5c);
    local_1c = *(float *)(in_ECX + 0x5c) * param_1;
    *(float *)pFVar1 = param_1 * *(float *)(in_ECX + 0x54) + *(float *)pFVar1;
    *(float *)(in_ECX + 0x4c) = *(float *)(in_ECX + 0x4c) + *(float *)(in_ECX + 0x58) * param_1;
    *(float *)(in_ECX + 0x50) = local_1c + *(float *)(in_ECX + 0x50);
    if (((*(float *)pFVar1 != 0.0) || (*(float *)(in_ECX + 0x4c) != 0.0)) ||
       (*(float *)(in_ECX + 0x50) != 0.0)) {
      fVar19 = *(float *)(in_ECX + 0x6c);
      pfVar9 = (float *)FVector::SafeNormal(pFVar1);
      fVar2 = pfVar9[1];
      local_1c = fVar19 * pfVar9[2];
      *(float *)pFVar1 = fVar19 * *pfVar9;
      *(float *)(in_ECX + 0x4c) = fVar2 * fVar19;
      *(float *)(in_ECX + 0x50) = local_1c;
    }
    local_64 = *(float *)pFVar1 - local_58;
    local_60 = *(float *)(in_ECX + 0x4c) - local_54;
    local_5c = *(float *)(in_ECX + 0x50) - local_50;
    *(float *)(in_ECX + 0x54) = local_64;
    *(float *)(in_ECX + 0x58) = local_60;
    *(float *)(in_ECX + 0x5c) = local_5c;
    local_68 = 1.0 - local_18;
    local_70 = local_68 * *(float *)(in_ECX + 0x54);
    local_6c = *(float *)(in_ECX + 0x58) * local_68;
    local_68 = local_68 * *(float *)(in_ECX + 0x5c);
    puVar10 = (undefined4 *)FVector::operator/((FVector *)&local_70,(float)&local_7c);
    *(undefined4 *)(in_ECX + 0x54) = *puVar10;
    *(undefined4 *)(in_ECX + 0x58) = puVar10[1];
    *(undefined4 *)(in_ECX + 0x5c) = puVar10[2];
    ExceptionList = local_10;
    return;
  }
  if (((byte)AVar7 & 2) == 0) {
    if ((((byte)AVar7 & 4) != 0) &&
       ((((pFVar1 = (FVector *)(in_ECX + 0x54), *(float *)pFVar1 != 0.0 ||
          (*(float *)(in_ECX + 0x58) != 0.0)) ||
         ((*(float *)(in_ECX + 0x5c) != 0.0 ||
          ((*(float *)(in_ECX + 0x60) != *(float *)(in_ECX + 0x48) ||
           (*(float *)(in_ECX + 100) != *(float *)(in_ECX + 0x4c))))))) ||
        (*(float *)(in_ECX + 0x68) != *(float *)(in_ECX + 0x50))))) {
      local_70 = 0.0;
      local_6c = 0.0;
      local_68 = 0.0;
      local_1c = 2000.0;
      puVar8 = &uStack_98;
      if (*(int *)GIsEditor_exref == 0) {
        AActor::eventGetSpringJointParms(param_2,param_3,&local_18,&local_1c,(FVector *)&local_70);
        puVar8 = (uint *)local_14;
      }
      local_14 = (undefined1 *)puVar8;
      this = (FVector *)(in_ECX + 0x48);
      FVector::operator-(this,(FVector *)&local_7c);
      local_20 = *(float *)(in_ECX + 0x4c) - *(float *)(in_ECX + 100);
      fVar19 = -local_1c;
      local_24 = local_20 * fVar19 * param_1;
      *(float *)pFVar1 =
           *(float *)pFVar1 + param_1 * fVar19 * (*(float *)this - *(float *)(in_ECX + 0x60));
      *(float *)(in_ECX + 0x58) = local_24 + *(float *)(in_ECX + 0x58);
      *(float *)(in_ECX + 0x5c) =
           fVar19 * (*(float *)(in_ECX + 0x50) - *(float *)(in_ECX + 0x68)) * param_1 +
           *(float *)(in_ECX + 0x5c);
      local_18 = local_18 * param_1;
      local_28 = local_18 * *(float *)pFVar1;
      fVar19 = *(float *)(in_ECX + 0x58) * local_18;
      local_18 = local_18 * *(float *)(in_ECX + 0x5c);
      if (local_18 * local_18 + local_28 * local_28 + fVar19 * fVar19 <=
          *(float *)(in_ECX + 0x5c) * *(float *)(in_ECX + 0x5c) +
          *(float *)pFVar1 * *(float *)pFVar1 +
          *(float *)(in_ECX + 0x58) * *(float *)(in_ECX + 0x58)) {
        *(float *)pFVar1 = *(float *)pFVar1 - local_28;
        *(float *)(in_ECX + 0x58) = *(float *)(in_ECX + 0x58) - fVar19;
        *(float *)(in_ECX + 0x5c) = *(float *)(in_ECX + 0x5c) - local_18;
      }
      else {
        *(undefined4 *)pFVar1 = 0;
        *(undefined4 *)(in_ECX + 0x58) = 0;
        *(undefined4 *)(in_ECX + 0x5c) = 0;
      }
      fVar19 = param_1 * local_1c;
      local_3c = (float)(*(int *)(in_ECX + 0x8c) - *(int *)(in_ECX + 0x74));
      local_38 = (float)(*(int *)(in_ECX + 0x90) - *(int *)(in_ECX + 0x78));
      local_40 = (float)(*(int *)(in_ECX + 0x88) - *(int *)(in_ECX + 0x70));
      local_2c = fVar19;
      piVar12 = (int *)FRotator::operator*((FRotator *)&local_40,(float)local_88);
      *(int *)(in_ECX + 0x7c) = *(int *)(in_ECX + 0x7c) + *piVar12;
      *(int *)(in_ECX + 0x80) = *(int *)(in_ECX + 0x80) + piVar12[1];
      *(int *)(in_ECX + 0x84) = *(int *)(in_ECX + 0x84) + piVar12[2];
      local_2c = *(float *)(in_ECX + 0x58) * param_1;
      local_28 = *(float *)(in_ECX + 0x5c) * param_1;
      *(float *)this = param_1 * *(float *)pFVar1 + *(float *)this;
      *(float *)(in_ECX + 0x4c) = local_2c + *(float *)(in_ECX + 0x4c);
      *(float *)(in_ECX + 0x50) = local_28 + *(float *)(in_ECX + 0x50);
      piVar12 = (int *)FRotator::operator*((FRotator *)(in_ECX + 0x7c),(float)local_88);
      *(int *)(in_ECX + 0x70) = *(int *)(in_ECX + 0x70) + *piVar12;
      *(int *)(in_ECX + 0x74) = *(int *)(in_ECX + 0x74) + piVar12[1];
      *(int *)(in_ECX + 0x78) = *(int *)(in_ECX + 0x78) + piVar12[2];
      iVar17 = param_3;
      USkelModel::WorldToJoint
                (*(USkelModel **)(param_2 + 0x268),(AActor *)&local_40,(FVector *)param_2,
                 (int)&local_70);
      iVar11 = in_ECX + 0x60;
      FVector::operator-(this,(FVector *)&local_4c);
      if (local_40 < 0.0) {
        local_40 = -local_40;
      }
      if (local_3c < 0.0) {
        local_3c = -local_3c;
      }
      if (local_38 < 0.0) {
        local_38 = -local_38;
      }
      fVar14 = (float10)thunk_FUN_10361400(local_4c,-local_40,local_40,iVar11,iVar17,param_1,fVar19)
      ;
      local_4c = (float)fVar14;
      fVar14 = (float10)thunk_FUN_10361400(local_48,-local_3c,local_3c);
      local_48 = (float)fVar14;
      fVar14 = (float10)thunk_FUN_10361400(local_44,-local_38,local_38);
      local_44 = (float)fVar14;
      local_40 = local_4c + *(float *)(in_ECX + 0x60);
      local_3c = *(float *)(in_ECX + 100) + local_48;
      local_38 = *(float *)(in_ECX + 0x68) + local_44;
      *(float *)this = local_40;
      *(float *)(in_ECX + 0x4c) = local_3c;
      *(float *)(in_ECX + 0x50) = local_38;
      local_2c = local_3c;
      local_28 = local_38;
      fVar14 = (float10)thunk_FUN_103d9ca0(this,(float *)(in_ECX + 0x60));
      if ((fVar14 < (float10)0.1) &&
         ((float10)(*(float *)(in_ECX + 0x5c) * *(float *)(in_ECX + 0x5c) +
                   *(float *)pFVar1 * *(float *)pFVar1 +
                   *(float *)(in_ECX + 0x58) * *(float *)(in_ECX + 0x58)) < (float10)0.1)) {
        local_40 = 0.0;
        local_3c = 0.0;
        *(undefined4 *)this = *(undefined4 *)(in_ECX + 0x60);
        local_38 = 0.0;
        *(undefined4 *)(in_ECX + 0x4c) = *(undefined4 *)(in_ECX + 100);
        *(undefined4 *)(in_ECX + 0x50) = *(undefined4 *)(in_ECX + 0x68);
        *(undefined4 *)pFVar1 = 0;
        *(undefined4 *)(in_ECX + 0x58) = 0;
        *(undefined4 *)(in_ECX + 0x5c) = 0;
      }
      iVar11 = in_ECX + 0x60;
      local_58 = 0.0;
      local_54 = 0.0;
      local_50 = 0.0;
      FVector::operator-(this,(FVector *)&local_64);
      if (((local_7c < 0.0) && (0.0 < local_64)) || ((0.0 < local_7c && (local_64 < 0.0)))) {
        local_58 = local_64;
      }
      if (((local_78 < 0.0) && (0.0 < local_60)) || ((0.0 < local_78 && (local_60 < 0.0)))) {
        local_54 = local_60;
      }
      if (((local_74 < 0.0) && (0.0 < local_5c)) || ((0.0 < local_74 && (local_5c < 0.0)))) {
        local_50 = local_5c;
      }
      if (((local_58 != 0.0) || (local_54 != 0.0)) || (local_50 != 0.0)) {
        iVar17 = in_ECX + 0x18;
        iVar18 = iVar17;
        puVar10 = (undefined4 *)FVector::TransformVectorBy((FVector *)&local_58,local_88);
        puVar13 = (undefined4 *)FVector::TransformVectorBy(pFVar1,(FCoords *)&local_40);
        AActor::eventJointChangedDirection
                  (param_2,param_3,*puVar13,puVar13[1],puVar13[2],*puVar10,puVar10[1],puVar10[2],
                   iVar17,iVar18,iVar11);
        ExceptionList = local_10;
        return;
      }
    }
  }
  else {
    local_14 = (undefined1 *)&uStack_98;
    if (*(int *)GIsEditor_exref == 0) {
      local_14 = (undefined1 *)&uStack_98;
      AActor::eventGetAccelJointParms(param_2,param_3,&local_18,&local_1c);
    }
    iVar11 = FUN_1040ac80();
    local_58 = *(float *)(in_ECX + 0x48);
    local_28 = *(float *)(GMath_exref + (iVar11 + 0x4000 >> 2 & 0x3fffU) * 4 + 0x8c);
    local_54 = *(float *)(in_ECX + 0x4c);
    local_50 = *(float *)(in_ECX + 0x50);
    pFVar1 = (FVector *)(in_ECX + 0x48);
    *(float *)(in_ECX + 0x54) = param_1 * *(float *)(in_ECX + 0x60) + *(float *)(in_ECX + 0x54);
    *(float *)(in_ECX + 0x58) = *(float *)(in_ECX + 0x58) + *(float *)(in_ECX + 100) * param_1;
    *(float *)(in_ECX + 0x5c) = *(float *)(in_ECX + 0x68) * param_1 + *(float *)(in_ECX + 0x5c);
    local_24 = *(float *)(in_ECX + 0x54) * param_1;
    local_20 = *(float *)(in_ECX + 0x58) * param_1;
    local_1c = *(float *)(in_ECX + 0x5c) * param_1;
    *(float *)pFVar1 = local_24 + *(float *)pFVar1;
    *(float *)(in_ECX + 0x4c) = *(float *)(in_ECX + 0x4c) + local_20;
    *(float *)(in_ECX + 0x50) = *(float *)(in_ECX + 0x50) + local_1c;
    if ((*(uint *)(param_2 + 0x260) & 0x4000) != 0) {
      local_70 = -*(float *)(param_2 + 0x10c);
      local_6c = -*(float *)(param_2 + 0x110);
      local_68 = -*(float *)(param_2 + 0x114);
      local_24 = local_6c;
      local_20 = local_68;
      pfVar9 = (float *)USkelModel::WorldToJoint
                                  (*(USkelModel **)(param_2 + 0x268),(AActor *)&local_7c,
                                   (FVector *)param_2,(int)&local_70);
      fVar19 = pfVar9[1];
      local_24 = pfVar9[2] * param_1;
      *(float *)pFVar1 = *(float *)pFVar1 + param_1 * *pfVar9;
      *(float *)(in_ECX + 0x4c) = fVar19 * param_1 + *(float *)(in_ECX + 0x4c);
      *(float *)(in_ECX + 0x50) = local_24 + *(float *)(in_ECX + 0x50);
    }
    if (((*(float *)pFVar1 != 0.0) || (*(float *)(in_ECX + 0x4c) != 0.0)) ||
       (*(float *)(in_ECX + 0x50) != 0.0)) {
      fVar19 = *(float *)(in_ECX + 0x6c);
      pfVar9 = (float *)FVector::SafeNormal(pFVar1);
      fVar2 = pfVar9[1];
      local_24 = fVar19 * pfVar9[2];
      *(float *)pFVar1 = fVar19 * *pfVar9;
      *(float *)(in_ECX + 0x4c) = fVar2 * fVar19;
      *(float *)(in_ECX + 0x50) = local_24;
    }
    local_64 = *(float *)pFVar1 - local_58;
    local_60 = *(float *)(in_ECX + 0x4c) - local_54;
    local_5c = *(float *)(in_ECX + 0x50) - local_50;
    *(float *)(in_ECX + 0x54) = local_64;
    *(float *)(in_ECX + 0x58) = local_60;
    *(float *)(in_ECX + 0x5c) = local_5c;
    local_68 = 1.0 - local_18;
    local_70 = local_68 * *(float *)(in_ECX + 0x54);
    local_6c = *(float *)(in_ECX + 0x58) * local_68;
    local_68 = local_68 * *(float *)(in_ECX + 0x5c);
    puVar10 = (undefined4 *)FVector::operator/((FVector *)&local_70,(float)&local_7c);
    *(undefined4 *)(in_ECX + 0x54) = *puVar10;
    *(undefined4 *)(in_ECX + 0x58) = puVar10[1];
    *(undefined4 *)(in_ECX + 0x5c) = puVar10[2];
    fVar19 = *(float *)(in_ECX + 0x4c);
    fVar2 = *(float *)(in_ECX + 100);
    fVar3 = *(float *)(in_ECX + 0x60);
    fVar4 = *(float *)pFVar1;
    fVar5 = *(float *)(in_ECX + 0x50);
    fVar6 = *(float *)(in_ECX + 0x68);
    fVar15 = FVector::Size((FVector *)(in_ECX + 0x60));
    fVar16 = FVector::Size(pFVar1);
    if ((fVar5 * fVar6 + fVar3 * fVar4 + fVar19 * fVar2) / (fVar16 * fVar15) < local_28) {
      *(undefined4 *)(in_ECX + 0x54) = 0;
      *(undefined4 *)(in_ECX + 0x58) = 0;
      *(undefined4 *)(in_ECX + 0x5c) = 0;
      ExceptionList = local_10;
      return;
    }
  }
  ExceptionList = local_10;
  return;
}

