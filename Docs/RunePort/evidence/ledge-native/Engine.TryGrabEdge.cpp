// Ghidra pseudocode, not buildable original source.

undefined4 FUN_103b9640(APawn *param_1)

{
  FVector *this;
  FCoords *pFVar1;
  FVector *pFVar2;
  undefined4 *puVar3;
  float *pfVar4;
  ulong uVar5;
  int iVar6;
  code *pcVar7;
  APawn *pAStack_14c;
  undefined1 *puStack_148;
  undefined1 *puStack_144;
  undefined4 uVar8;
  undefined1 *puVar9;
  undefined4 ****ppppuVar10;
  float *pfStack_12c;
  APawn *pAStack_128;
  undefined4 ***pppuStack_124;
  FVector *pFStack_120;
  float fStack_11c;
  float local_118;
  undefined1 *local_114;
  FVector *pFVar11;
  undefined4 uVar12;
  FVector *pFVar13;
  FVector *local_ec;
  undefined4 *local_e8;
  undefined4 local_e4;
  undefined1 *local_e0;
  undefined1 auStack_d8 [4];
  undefined1 local_d4 [8];
  int aiStack_cc [5];
  float local_b8;
  float local_b4;
  undefined1 *local_b0;
  float local_ac;
  undefined4 local_a8;
  float local_a4;
  uint local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  float local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  float local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60 [4];
  undefined4 local_50;
  undefined4 local_4c;
  FCoords local_30 [48];
  
  local_94 = 0;
  local_6c = *(undefined4 *)(param_1 + 0xdc);
  local_90 = 0.0;
  local_68 = *(undefined4 *)(param_1 + 0xe0);
  local_8c = 0;
  local_64 = *(undefined4 *)(param_1 + 0xe4);
  local_88 = 0;
  local_84 = 0;
  this = (FVector *)(param_1 + 0xdc);
  local_80 = 0;
  local_78 = 0x3f800000;
  local_ac = *(float *)(param_1 + 0x1f0);
  local_9c = 0;
  local_98 = 0;
  local_a8 = *(undefined4 *)(param_1 + 0x1f0);
  local_7c = 0;
  local_a4 = *(float *)(param_1 + 500);
  local_74 = 0xffffffff;
  local_70 = -NAN;
  local_a0 = *(uint *)(param_1 + 0x408) >> 7 & 1;
  *(uint *)(param_1 + 0x408) = *(uint *)(param_1 + 0x408) | 0x80;
  pcVar7 = GMath_exref + 0x18;
  pFVar1 = local_30;
  for (iVar6 = 0xc; iVar6 != 0; iVar6 = iVar6 + -1) {
    *(undefined4 *)pFVar1 = *(undefined4 *)pcVar7;
    pcVar7 = pcVar7 + 4;
    pFVar1 = pFVar1 + 4;
  }
  pFVar1 = FCoords::operator/=(local_30,(FRotator *)(param_1 + 0xe8));
  puVar3 = local_60;
  for (iVar6 = 0xc; iVar6 != 0; iVar6 = iVar6 + -1) {
    *puVar3 = *(undefined4 *)pFVar1;
    pFVar1 = pFVar1 + 4;
    puVar3 = puVar3 + 1;
  }
  local_ec = (FVector *)local_60[3];
  local_e8 = local_50;
  pFVar11 = (FVector *)0x40800000;
  local_e4 = local_4c;
  local_114 = (undefined1 *)0x103b977c;
  pFVar13 = this;
  pFVar2 = (FVector *)FVector::operator*((FVector *)&local_ec,(float)&local_b8);
  puVar3 = (undefined4 *)FVector::operator+(pFVar2,pFVar11);
  local_e8 = (undefined4 *)*puVar3;
  local_e4 = puVar3[1];
  local_e0 = (undefined1 *)puVar3[2];
  uVar12 = 0;
  local_118 = local_b4;
  fStack_11c = 8.40779e-45;
  local_114 = local_b0;
  pppuStack_124 = (undefined4 ***)&local_e8;
  pAStack_128 = param_1;
  pfStack_12c = &local_a4;
  pFStack_120 = this;
  (**(code **)(**(int **)(param_1 + 0x68) + 0xc0))();
  if (NAN(local_a4) || 1.0 < local_a4 == (local_a4 == 1.0)) {
    fStack_11c = local_ac;
    if (local_ac < 0.0) {
      fStack_11c = -local_ac;
    }
    if (fStack_11c < 0.2) {
      puVar3 = (undefined4 *)FVector::operator*((FVector *)&local_b4,(float)&local_118);
      local_e8 = (undefined4 *)*puVar3;
      local_e4 = puVar3[1];
      local_e0 = (undefined1 *)0x0;
      pFStack_120 = (FVector *)(*(float *)(param_1 + 0x1f0) * 1.5);
      puVar9 = &stack0xfffffefc;
      pFVar2 = (FVector *)FVector::SafeNormal((FVector *)&local_e8);
      iVar6 = FVector::operator*(pFVar2,(float)puVar9);
      local_ec = *(FVector **)(iVar6 + 4);
      local_e8 = *(undefined4 **)(iVar6 + 8);
      pppuStack_124 = (undefined4 ***)0x0;
      pFStack_120 = (FVector *)0x0;
      ppppuVar10 = &pppuStack_124;
      fStack_11c = *(float *)(param_1 + 500) + *(float *)(param_1 + 500);
      puStack_144 = (undefined1 *)0x103b98d5;
      pfVar4 = (float *)FVector::operator+(this,(FVector *)&stack0xfffffef4);
      fStack_11c = *pfVar4;
      local_118 = pfVar4[1];
      local_114 = (undefined1 *)pfVar4[2];
      uVar8 = 0;
      pAStack_14c = (APawn *)local_b4;
      puStack_148 = local_b0;
      puStack_144 = local_e0;
      (**(code **)(**(int **)(param_1 + 0x68) + 0xc0))
                (auStack_d8,param_1,&fStack_11c,&stack0xfffffefc,6);
      pfVar4 = &local_118;
      pAStack_128 = (APawn *)uVar8;
      pppuStack_124 = ppppuVar10;
      pFStack_120 = (FVector *)&fStack_11c;
      FVector::operator+=((FVector *)&stack0xfffffec0,(FVector *)&pAStack_14c);
      iVar6 = (**(code **)(**(int **)(param_1 + 0x68) + 0xc0))
                        (&stack0xffffff00,param_1,&puStack_144,&pfStack_12c,6,local_b4,local_b0,
                         local_d4,0,pfVar4);
      if (iVar6 != 0) {
        local_118 = 0.0;
        local_114 = (undefined1 *)0x0;
        local_ec = pFVar13;
        FVector::operator-=((FVector *)&stack0xfffffef4,(FVector *)&stack0xffffff00);
        puStack_144 = (undefined1 *)0x6;
        puStack_148 = &stack0xffffff08;
        pAStack_14c = (APawn *)&stack0xfffffef0;
        iVar6 = (**(code **)(**(int **)(param_1 + 0x68) + 0xc0))(aiStack_cc,param_1);
        if (iVar6 == 0) {
          thunk_FUN_1034a890();
          puStack_144 = &stack0xffffff0c;
          puStack_148 = &stack0xfffffef4;
          pAStack_14c = param_1;
          (**(code **)(**(int **)(param_1 + 0x68) + 0xc0))(&local_8c);
          if (0.7 <= local_70) {
            pAStack_14c = param_1;
            puStack_148 = (undefined1 *)uVar12;
            puStack_144 = local_d4;
            iVar6 = (**(code **)(**(int **)(param_1 + 0x68) + 0xb8))();
            if (iVar6 == 0) {
              fStack_11c = local_b8 - local_90;
              pfVar4 = (float *)FVector::SafeNormal((FVector *)&local_e4);
              fStack_11c = *pfVar4 * (*(float *)(param_1 + 0x1f0) + 4.0) + *(float *)this;
              local_ec = (FVector *)(*(int *)*(ULevel **)(param_1 + 0x68) + 0xbc);
              local_118 = (*(float *)(param_1 + 0x1f0) + 4.0) * pfVar4[1] +
                          *(float *)(param_1 + 0xe0);
              local_114 = (undefined1 *)
                          (*(float *)(param_1 + 0xe4) + (float)pFStack_120 + 8.0 +
                          *(float *)(param_1 + 500));
              ULevel::GetLevelInfo(*(ULevel **)(param_1 + 0x68));
              puStack_148 = (undefined1 *)local_b4;
              puStack_144 = local_b0;
              pAStack_14c = (APawn *)local_114;
              iVar6 = (**(code **)local_ec)(aiStack_cc,fStack_11c,local_118);
              if (iVar6 != 0) {
                uVar5 = APawn::eventGrabEdge(param_1);
                if (uVar5 != 0) {
                  *(uint *)(param_1 + 0x408) =
                       *(uint *)(param_1 + 0x408) ^
                       (aiStack_cc[0] << 7 ^ *(uint *)(param_1 + 0x408)) & 0x80;
                  return 1;
                }
              }
            }
          }
        }
      }
    }
  }
  *(uint *)(param_1 + 0x408) =
       *(uint *)(param_1 + 0x408) ^ (aiStack_cc[0] << 7 ^ *(uint *)(param_1 + 0x408)) & 0x80;
  return 0;
}

