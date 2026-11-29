// Ghidra pseudocode, not buildable original source.

/* public: int __thiscall APawn::walkReachable(class FVector,float,int,class AActor *) */

int __thiscall
APawn::walkReachable
          (APawn *this,float param_2,float param_3,float param_4,float param_5,uint param_6,
          float param_7)

{
  float fVar1;
  uint uVar2;
  float fVar3;
  float *pfVar4;
  undefined4 *puVar5;
  UClass *pUVar6;
  int iVar7;
  double dVar8;
  uint uStack_100;
  undefined1 auStack_e4 [12];
  undefined1 auStack_d8 [12];
  undefined1 auStack_cc [40];
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  float fStack_88;
  undefined4 uStack_84;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined1 *puStack_74;
  void *pvStack_70;
  undefined1 *puStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  int iStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  uint uStack_c;
  float fStack_8;
  
                    /* 0x43db  2353  ?walkReachable@APawn@@QAEHVFVector@@MHPAVAActor@@@Z */
  fVar3 = param_7;
  puStack_6c = &LAB_1041c4c0;
  pvStack_70 = ExceptionList;
  uStack_100 = DAT_1049fd00 ^ (uint)&uStack_64;
  puStack_74 = (undefined1 *)&uStack_100;
  ExceptionList = &pvStack_70;
  uStack_64 = *(undefined4 *)(this + 0xdc);
  uStack_60 = *(undefined4 *)(this + 0xe0);
  fStack_54 = param_5 * param_5;
  uStack_5c = *(undefined4 *)(this + 0xe4);
  uStack_3c = *(undefined4 *)(this + 0x110);
  fStack_1c = 16.0;
  uStack_40 = *(undefined4 *)(this + 0x10c);
  iVar7 = 1;
  param_6 = param_6 | 1;
  uStack_38 = *(undefined4 *)(this + 0x114);
  uStack_68 = 0;
  uStack_c = 0;
  if (((*(int *)GIsEditor_exref == 0) &&
      (fStack_1c = *(float *)(this + 0x1f0), (*(uint *)(this + 0x408) & 0x1000) != 0)) &&
     (fStack_1c < 128.0 != (fStack_1c == 128.0))) {
    fStack_1c = 128.0;
  }
  iStack_24 = 100;
  fStack_44 = fStack_1c * fStack_1c;
  fStack_8 = *(float *)(this + 500);
  fStack_20 = fStack_8;
  if (fStack_8 < 50.0) {
    fStack_20 = 50.0;
  }
  if (param_7 != 0.0) {
    fVar1 = *(float *)(this + 500);
    fStack_8 = *(float *)((int)param_7 + 500);
    param_7 = fVar1;
    fStack_20 = fStack_8;
    if (fStack_8 < fVar1 != (fStack_8 == fVar1)) {
      fStack_20 = fVar1;
    }
  }
  uStack_9c = 0;
  uStack_a4 = 0;
  uStack_98 = 0;
  uStack_a0 = 0;
  uStack_94 = 0;
  uStack_84 = 0;
  uStack_90 = 0;
  uStack_7c = 0xffffffff;
  uStack_8c = 0;
  uStack_78 = 0xffffffff;
  fStack_88 = 0.0;
  uStack_80 = 0x3f800000;
  while (iVar7 == 1) {
    fStack_50 = param_2 - *(float *)(this + 0xdc);
    fStack_4c = param_3 - *(float *)(this + 0xe0);
    param_7 = param_4 - *(float *)(this + 0xe4);
    fStack_10 = 0.0;
    fStack_8 = fStack_50 * fStack_50 + fStack_4c * fStack_4c + 0.0;
    fStack_48 = param_7;
    fStack_28 = fStack_4c;
    fStack_18 = fStack_50;
    fStack_14 = fStack_4c;
    if ((param_7 <= fStack_20) || ((param_7 - fStack_20) * 0.8 * (param_7 - fStack_20) <= fStack_8))
    {
      if (fStack_8 <= fStack_54) {
        iVar7 = 0;
        fStack_8 = param_7;
        if (param_7 < 0.0) {
          fStack_8 = -param_7;
        }
        if (fStack_20 <= fStack_8) {
          if ((fStack_88 < 0.95) && (0.7 < fStack_88)) {
            if ((0.0 <= param_7) ||
               (dVar8 = appSqrt((double)(1.0 / (fStack_88 * fStack_88) - 1.0)),
               (double)*(float *)(this + 500) + (double)*(float *)(this + 0x1f0) * dVar8 <=
               (double)param_7 * -1.0)) {
              fStack_8 = 46.0;
              if (fVar3 != 0.0) {
                fStack_8 = *(float *)((int)fVar3 + 0x1f0);
              }
              if ((*(float *)(this + 0x1f0) < fStack_8) &&
                 (dVar8 = appSqrt((double)(1.0 / (fStack_88 * fStack_88) - 1.0)),
                 (double)param_7 <
                 (double)fStack_20 +
                 (((double)fStack_8 + 15.0) - (double)*(float *)(this + 0x1f0)) * dVar8)) {
                uStack_c = 1;
              }
            }
            else {
              uStack_c = 1;
            }
          }
        }
        else {
          uStack_c = 1;
        }
      }
      else {
        if (fStack_44 <= fStack_8) {
          pfVar4 = (float *)FVector::SafeNormal((FVector *)&fStack_18);
          fStack_18 = *pfVar4;
          fStack_14 = pfVar4[1];
          fStack_10 = pfVar4[2];
          param_7 = fStack_1c * fStack_18;
          fStack_30 = fStack_14 * fStack_1c;
          fStack_2c = fStack_1c * fStack_10;
          fStack_34 = param_7;
          fStack_28 = fStack_30;
          fStack_8 = fStack_2c;
        }
        iVar7 = walkMove(this);
        if (iVar7 != 1) {
          if (iVar7 == 5) {
            iVar7 = 0;
            uStack_c = 1;
          }
          else if (this[0x9c] == (APawn)0x0) {
            iVar7 = 0;
            uStack_c = 0;
          }
          else if ((*(uint *)(this + 0x408) & 0x8000) == 0) {
            if ((*(uint *)(this + 0x408) & 0x1000) == 0) {
              if ((iVar7 == -1) && (*(float *)(this + 0x488) < fStack_1c)) {
                fStack_1c = *(float *)(this + 0x488);
                iVar7 = 1;
              }
            }
            else {
              param_6 = param_6 | 8;
              if (iVar7 == -1) {
                pfVar4 = (float *)FVector::SafeNormal((FVector *)&fStack_18);
                fStack_18 = *pfVar4;
                fStack_14 = pfVar4[1];
                fStack_10 = pfVar4[2];
                puVar5 = (undefined4 *)
                         thunk_FUN_1030ad10(auStack_cc,*(undefined4 *)(this + 0x474),&fStack_18);
                iVar7 = FindBestJump(this,param_2,param_3,param_4,*puVar5,puVar5[1],puVar5[2],
                                     auStack_e4);
              }
              else if (iVar7 == 0) {
                pfVar4 = (float *)FVector::SafeNormal((FVector *)&fStack_18);
                fStack_18 = *pfVar4;
                fStack_14 = pfVar4[1];
                fStack_10 = pfVar4[2];
                puVar5 = (undefined4 *)
                         thunk_FUN_1030ad10(auStack_d8,*(undefined4 *)(this + 0x474),&fStack_18);
                iVar7 = FindJumpUp(this,param_2,param_3,param_4,*puVar5,puVar5[1],puVar5[2],&param_2
                                  );
              }
            }
          }
          else {
            iVar7 = 0;
            param_6 = flyReachable(this,param_2,param_3,param_4,param_5);
            uStack_c = param_6;
          }
        }
        if (((*(byte *)(*(int *)(this + 0x424) + 0x48c) & 0x80) != 0) &&
           (*(int *)(*(int *)(this + 0x424) + 0x444) != *(int *)(this + 0x5e4))) {
          iVar7 = 0;
          uStack_c = 0;
        }
        uVar2 = *(uint *)(*(int *)(this + 0x94) + 0x48c);
        if ((((uVar2 & 2) != 0) && (iVar7 = 0, (*(uint *)(this + 0x408) & 0x4000) != 0)) &&
           ((-1 < (char)uVar2 || (*(int *)(*(int *)(this + 0x94) + 0x444) == *(int *)(this + 0x5e4))
            ))) {
          param_6 = swimReachable(this,param_2,param_3,param_4,param_5);
          uStack_c = param_6;
        }
      }
      iStack_24 = iStack_24 + -1;
      if (iStack_24 < 0) {
        iVar7 = 0;
      }
    }
    else {
      iVar7 = 0;
    }
  }
  if ((uStack_c == 0) && (fVar3 != 0.0)) {
    for (pUVar6 = *(UClass **)((int)fVar3 + 0x24); pUVar6 != (UClass *)0x0;
        pUVar6 = *(UClass **)(pUVar6 + 0x28)) {
      if (pUVar6 == &AWarpZoneMarker::PrivateStaticClass) {
        uStack_c = (uint)(*(int *)(this + 0x94) == *(int *)((int)fVar3 + 0x538));
        break;
      }
    }
  }
  (**(code **)(**(int **)(this + 0x68) + 0x8c))(this,uStack_64,uStack_60,uStack_5c,1,1);
  *(undefined4 *)(this + 0x10c) = uStack_40;
  *(undefined4 *)(this + 0x110) = uStack_3c;
  *(undefined4 *)(this + 0x114) = uStack_38;
  ExceptionList = pvStack_70;
  return -(uint)(uStack_c != 0) & param_6;
}

