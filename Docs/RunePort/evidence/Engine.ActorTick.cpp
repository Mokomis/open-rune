// Ghidra pseudocode, not buildable original source.

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: virtual int __thiscall AActor::Tick(float,enum ELevelTick) */

int __thiscall AActor::Tick(AActor *this,float param_1,ELevelTick param_2)

{
  float *pfVar1;
  float fVar2;
  AActor AVar3;
  undefined4 uVar4;
  uchar *puVar5;
  int iVar6;
  FSkelAnimSeq *pFVar7;
  UFunction *pUVar8;
  ulong uVar9;
  UClass *pUVar10;
  float *pfVar11;
  FSkelAnimSeq *pFVar12;
  APlayerPawn *this_00;
  AActor *this_01;
  undefined2 in_FPUControlWord;
  float10 fVar13;
  float10 extraout_ST0;
  float10 fVar14;
  float10 fVar15;
  float10 extraout_ST0_00;
  float10 extraout_ST0_01;
  float10 extraout_ST1;
  float fVar16;
  uint uStack_90;
  undefined4 uStack_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  float fStack_64;
  undefined4 uStack_60;
  float fStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  FSkelAnimSeq *pFStack_50;
  float fStack_4c;
  float fStack_48;
  FSkelAnimSeq *pFStack_44;
  FSkelAnimSeq *pFStack_40;
  float fStack_3c;
  FSkelAnimSeq *pFStack_30;
  FSkelAnimSeq *pFStack_2c;
  float fStack_28;
  FSkelAnimSeq *pFStack_24;
  FSkelAnimSeq *pFStack_20;
  AActor *pAStack_1c;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x3bb1  1888  ?Tick@AActor@@UAEHMW4ELevelTick@@@Z */
  puStack_c = &LAB_1041ad80;
  pvStack_10 = ExceptionList;
  uStack_90 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_90;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  if (((*(uint *)(this + 0x28) & 0x800000) == 0) ||
     (((((*(uint *)(this + 0x28) & 0x1000000) == 0 && (this[0x30] != (AActor)0x0)) &&
       (this[0x30] != (AActor)0x5)) ||
      (((float)*(double *)(*(int *)(this + 0x68) + 0xdc) -
        *(float *)(*(int *)(*(int *)(this + 0x68) + 0x98) + ((byte)this[0x9c] + 0xb) * 0x18) <= 5.0
       || (*(char *)(*(int *)(this + 100) + 0x624) != '\0')))))) {
    if ((*(int *)(this + 0x38) != 0) &&
       ((*(uint *)(*(int *)(this + 0x38) + 0x28) >> 10 & 1) !=
        *(uint *)(*(int *)(this + 0x68) + 0x10c))) {
      puStack_14 = (undefined1 *)&uStack_90;
      puVar5 = FMemStack::PushBytes(&GEngineMem,8,8);
      if (puVar5 != (uchar *)0x0) {
        uVar4 = *(undefined4 *)(*(int *)(this + 0x68) + 0x104);
        *(AActor **)puVar5 = this;
        *(undefined4 *)(puVar5 + 4) = uVar4;
        *(uchar **)(*(int *)(this + 0x68) + 0x104) = puVar5;
        ExceptionList = pvStack_10;
        return 0;
      }
      *(undefined4 *)(*(int *)(this + 0x68) + 0x104) = 0;
      ExceptionList = pvStack_10;
      return 0;
    }
    pAStack_1c = (AActor *)0x0;
    *(uint *)(this + 0x28) =
         *(uint *)(this + 0x28) ^
         (*(int *)(*(int *)(this + 0x68) + 0x10c) << 10 ^ *(uint *)(this + 0x28)) & 0x400;
    if ((*(uint *)(this + 0x28) & 0x2000000) != 0) {
      for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
          pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
        if (pUVar10 == &APawn::PrivateStaticClass) {
          pAStack_1c = this;
          if ((this == (AActor *)0x0) || (fStack_28 = 1.4013e-45, this[0x31] != (AActor)0x2))
          goto LAB_10396998;
          goto LAB_1039699b;
        }
      }
      pAStack_1c = (AActor *)0x0;
    }
LAB_10396998:
    fStack_28 = 0.0;
LAB_1039699b:
    Profiler::Start(&GProfile,0xe6,2);
    uStack_18 = param_1;
    pFStack_2c = (FSkelAnimSeq *)0x0;
LAB_103969b5:
    iVar6 = IsAnimating(this);
    if (iVar6 != 0) {
      fVar15 = (float10)0;
      fVar13 = (float10)uStack_18;
      if ((fVar13 <= fVar15) || (pFStack_2c = pFStack_2c + 1, 4 < (int)pFStack_2c))
      goto LAB_10396df7;
      pFStack_24 = *(FSkelAnimSeq **)(this + 0x54);
      if (fVar15 < (float10)*(float *)(this + 0x54) == (fVar15 == (float10)*(float *)(this + 0x54)))
      {
        pFStack_30 = (FSkelAnimSeq *)
                     (float)((float10)*(float *)(this + 0x54) +
                            (float10)*(float *)(this + 0x5c) * fVar13);
        *(FSkelAnimSeq **)(this + 0x54) = pFStack_30;
        if (fVar15 <= (float10)(float)pFStack_30) goto code_r0x10396d98;
        goto LAB_10396df7;
      }
      if (fVar15 < (float10)*(float *)(this + 0x58) == (fVar15 == (float10)*(float *)(this + 0x58)))
      {
        pFStack_30 = *(FSkelAnimSeq **)(this + 0x240);
        fVar16 = FVector::Size((FVector *)(this + 0x10c));
        pFStack_20 = (FSkelAnimSeq *)(-*(float *)(this + 0x58) * fVar16);
        if ((float)pFStack_20 < (float)pFStack_30 != ((float)pFStack_20 == (float)pFStack_30)) {
          pFStack_20 = pFStack_30;
        }
        fVar13 = (float10)uStack_18;
        *(float *)(this + 0x54) =
             (float)((float10)*(float *)(this + 0x54) + fVar13 * (float10)(float)pFStack_20);
      }
      else {
        *(float *)(this + 0x54) =
             (float)((float10)*(float *)(this + 0x58) * fVar13 + (float10)*(float *)(this + 0x54));
      }
      if (((((byte)this[0x2c] & 2) == 0) && (((byte)this[0x28] & 0x40) == 0)) ||
         ((*(int *)(this + 0x13c) == 0 && (*(int *)(this + 0x268) == 0)))) {
        for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
            pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
          if (pUVar10 == &AAnimationProxy::PrivateStaticClass) goto LAB_10396aa2;
        }
LAB_10396c46:
        fVar15 = (float10)0;
        fVar14 = (float10)(float)pFStack_24;
      }
      else {
LAB_10396aa2:
        pFStack_20 = (FSkelAnimSeq *)0x0;
        if (*(USkelModel **)(this + 0x268) == (USkelModel *)0x0) {
          for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
              pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
            if (pUVar10 == &AAnimationProxy::PrivateStaticClass) {
              iVar6 = *(int *)(this + 0x38);
              if ((iVar6 != 0) && (*(USkelModel **)(iVar6 + 0x268) != (USkelModel *)0x0)) {
                pFStack_20 = USkelModel::GetAnimSeq
                                       (*(USkelModel **)(iVar6 + 0x268),iVar6,
                                        *(undefined4 *)(this + 0x50));
              }
              goto LAB_10396b0d;
            }
          }
          pFStack_20 = (FSkelAnimSeq *)
                       (**(code **)(**(int **)(this + 0x13c) + 0x68))(*(undefined4 *)(this + 0x50));
        }
        else {
          pFStack_20 = USkelModel::GetAnimSeq
                                 (*(USkelModel **)(this + 0x268),this,*(undefined4 *)(this + 0x50));
        }
LAB_10396b0d:
        fVar15 = (float10)0;
        if (pFStack_20 == (FSkelAnimSeq *)0x0) {
          fVar13 = (float10)uStack_18;
          goto LAB_10396c46;
        }
        if (((byte)this[0x2c] & 2) == 0) {
          fVar14 = (float10)(float)pFStack_24;
          pFVar12 = pFStack_20;
        }
        else {
          pFStack_30 = (FSkelAnimSeq *)(float)*(int *)(pFStack_20 + 0xc);
          pFVar7 = (FSkelAnimSeq *)FUN_1040ac80();
          iVar6 = FUN_1040ac80();
          fVar14 = extraout_ST0;
          fVar15 = extraout_ST1;
          while (pFVar12 = pFStack_20, (int)pFVar7 < iVar6) {
            pFVar7 = pFVar7 + 1;
            pFStack_30 = pFVar7;
            pUVar8 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_FrameNotify,0);
            (**(code **)(*(int *)this + 0x10))(pUVar8,&pFStack_30,0);
            fVar15 = (float10)0;
            fVar14 = (float10)(float)pFStack_24;
          }
        }
        pfVar11 = (float *)0x0;
        pFStack_20 = (FSkelAnimSeq *)0x47c35000;
        for (iVar6 = 0; iVar6 < *(int *)(pFVar12 + 0x18); iVar6 = iVar6 + 1) {
          pfVar1 = (float *)(*(int *)(pFVar12 + 0x14) + iVar6 * 8);
          if ((((fVar14 < (float10)*(float *)(*(int *)(pFVar12 + 0x14) + iVar6 * 8)) ||
               ((fVar15 == fVar14 && (fVar15 == (float10)*pfVar1)))) &&
              (*pfVar1 < *(float *)(this + 0x54) != (*pfVar1 == *(float *)(this + 0x54)))) &&
             ((pFStack_24 = (FSkelAnimSeq *)(float)((float10)*pfVar1 - fVar14),
              pfVar11 == (float *)0x0 || ((float)pFStack_24 < (float)pFStack_20)))) {
            pfVar11 = pfVar1;
            pFStack_20 = pFStack_24;
          }
        }
        if (pfVar11 != (float *)0x0) {
          uStack_18 = (float)((((float10)*(float *)(this + 0x54) - (float10)*pfVar11) *
                              (float10)uStack_18) / ((float10)*(float *)(this + 0x54) - fVar14));
          if (fVar15 != (float10)*pfVar11) {
            *(float *)(this + 0x54) = *pfVar11;
          }
          pUVar8 = UObject::FindFunction((UObject *)this,pfVar11[1],0);
          if (pUVar8 != (UFunction *)0x0) {
            (**(code **)(*(int *)this + 0x10))(pUVar8,0,0);
          }
          goto LAB_103969b5;
        }
        fVar13 = (float10)uStack_18;
      }
      if (*(float *)(this + 0x54) < *(float *)(this + 0x23c)) goto LAB_10396df7;
      if (((byte)this[0x28] & 0x20) == 0) {
        *(uint *)(this + 0x28) = *(uint *)(this + 0x28) | 0x10;
        uStack_18 = (float)((((float10)*(float *)(this + 0x54) - (float10)*(float *)(this + 0x23c))
                            * fVar13) / ((float10)*(float *)(this + 0x54) - fVar14));
        *(undefined4 *)(this + 0x54) = *(undefined4 *)(this + 0x23c);
        *(float *)(this + 0x58) = (float)fVar15;
        if (fStack_28 == 0.0) {
          pUVar8 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_AnimEnd,0);
          (**(code **)(*(int *)this + 0x10))(pUVar8,0,0);
        }
        if ((byte)this[0x32] < 2) {
          for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
              pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
            if (pUVar10 == &AWeapon::PrivateStaticClass) goto LAB_103969b5;
          }
          *(float *)(this + 0x248) = *(float *)(this + 0x54) * 10000.0;
          pFStack_30 = (FSkelAnimSeq *)(*(float *)(this + 0x58) * 5000.0);
          *(FSkelAnimSeq **)(this + 0x24c) = pFStack_30;
          if (32767.0 < (float)pFStack_30) {
            *(undefined4 *)(this + 0x24c) = 0x46fffe00;
          }
        }
      }
      else {
        if (1.0 <= *(float *)(this + 0x54)) {
          fVar16 = *(float *)(this + 0x54);
          fVar2 = *(float *)(this + 0x54);
          *(float *)(this + 0x54) = (float)fVar15;
          fVar15 = (((float10)fVar16 - (float10)1.0) * fVar13) / ((float10)fVar2 - fVar14);
        }
        uStack_18 = (float)fVar15;
        if (fVar14 < (float10)*(float *)(this + 0x23c)) {
          if (*(int *)(*(int *)(this + 0xc) + 0x24) == 0x181) goto LAB_10396dd3;
          goto LAB_10396dd7;
        }
      }
      goto LAB_103969b5;
    }
LAB_10396df7:
    Profiler::Stop(&GProfile,0xe6,2);
    Profiler::Start(&GProfile,0xe7,2);
    if (*(USkelModel **)(this + 0x268) != (USkelModel *)0x0) {
      USkelModel::TickSkeleton(*(USkelModel **)(this + 0x268),this,param_1);
    }
    Profiler::Stop(&GProfile,0xe7,2);
    for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
        pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
      if (pUVar10 == &AParticleSystem::PrivateStaticClass) {
        if (((byte)this[0x28] & 2) == 0) {
          Profiler::Start(&GProfile,0xe8,2);
          uVar9 = appCycles();
          *(int *)(*(int *)(this + 0x68) + 0x1154) =
               *(int *)(*(int *)(this + 0x68) + 0x1154) - uVar9;
          AParticleSystem::TickParticleSystem((AParticleSystem *)this,param_1);
          uVar9 = appCycles();
          *(int *)(*(int *)(this + 0x68) + 0x1154) =
               *(int *)(*(int *)(this + 0x68) + 0x1154) + (uVar9 - 0x22);
          Profiler::Stop(&GProfile,0xe8,2);
        }
        break;
      }
    }
    this_01 = pAStack_1c;
    if (((*(float *)(this + 0x17c) != *(float *)(this + 0x188)) ||
        (*(float *)(this + 0x180) != *(float *)(this + 0x18c))) ||
       (*(float *)(this + 0x184) != *(float *)(this + 400))) {
      if (*(float *)(this + 0x17c) != *(float *)(this + 0x188)) {
        pFStack_24 = (FSkelAnimSeq *)(*(float *)(this + 0x17c) - *(float *)(this + 0x188));
        pFStack_30 = (FSkelAnimSeq *)(param_1 * (float)pFStack_24);
        if ((float)pFStack_24 <= 0.0) {
          pFVar12 = pFStack_30;
          if (!NAN((float)pFStack_30) && -1.0 < (float)pFStack_30 != ((float)pFStack_30 == -1.0)) {
            pFVar12 = (FSkelAnimSeq *)0xbf800000;
          }
          *(float *)(this + 0x17c) = *(float *)(this + 0x17c) - (float)pFVar12;
        }
        else {
          pFStack_2c = pFStack_30;
          if ((float)pFStack_30 <= 1.0) {
            pFStack_2c = (FSkelAnimSeq *)0x3f800000;
          }
          *(float *)(this + 0x17c) = *(float *)(this + 0x17c) - (float)pFStack_2c;
        }
        pFStack_2c = pFStack_24;
        if ((float)pFStack_24 < 0.0) {
          pFStack_2c = (FSkelAnimSeq *)-(float)pFStack_24;
        }
        if ((float)pFStack_2c <= 1.0) {
          *(undefined4 *)(this + 0x17c) = *(undefined4 *)(this + 0x188);
        }
      }
      if (*(float *)(this + 0x180) != *(float *)(this + 0x18c)) {
        pFStack_24 = (FSkelAnimSeq *)(*(float *)(this + 0x180) - *(float *)(this + 0x18c));
        pFStack_30 = (FSkelAnimSeq *)((float)pFStack_24 * param_1);
        if ((float)pFStack_24 <= 0.0) {
          pFVar12 = pFStack_30;
          if (-1.0 <= (float)pFStack_30) {
            pFVar12 = (FSkelAnimSeq *)0xbf800000;
          }
          *(float *)(this + 0x180) = *(float *)(this + 0x180) - (float)pFVar12;
        }
        else if ((float)pFStack_30 < 1.0 == ((float)pFStack_30 == 1.0)) {
          *(float *)(this + 0x180) = *(float *)(this + 0x180) - (float)pFStack_30;
        }
        else {
          *(float *)(this + 0x180) = *(float *)(this + 0x180) - 1.0;
        }
        pFStack_2c = pFStack_24;
        if ((float)pFStack_24 < 0.0) {
          pFStack_2c = (FSkelAnimSeq *)-(float)pFStack_24;
        }
        if ((float)pFStack_2c <= 1.0) {
          *(undefined4 *)(this + 0x180) = *(undefined4 *)(this + 0x18c);
        }
      }
      if (*(float *)(this + 0x184) != *(float *)(this + 400)) {
        pFStack_24 = (FSkelAnimSeq *)(*(float *)(this + 0x184) - *(float *)(this + 400));
        pFStack_30 = (FSkelAnimSeq *)((float)pFStack_24 * param_1);
        if ((float)pFStack_24 <= 0.0) {
          pFVar12 = pFStack_30;
          if (-1.0 <= (float)pFStack_30) {
            pFVar12 = (FSkelAnimSeq *)0xbf800000;
          }
          *(float *)(this + 0x184) = *(float *)(this + 0x184) - (float)pFVar12;
        }
        else if ((float)pFStack_30 < 1.0 == ((float)pFStack_30 == 1.0)) {
          *(float *)(this + 0x184) = *(float *)(this + 0x184) - (float)pFStack_30;
        }
        else {
          *(float *)(this + 0x184) = *(float *)(this + 0x184) - 1.0;
        }
        pFStack_2c = pFStack_24;
        if ((float)pFStack_24 < 0.0) {
          pFStack_2c = (FSkelAnimSeq *)-(float)pFStack_24;
        }
        if ((float)pFStack_2c <= 1.0) {
          *(undefined4 *)(this + 0x184) = *(undefined4 *)(this + 400);
        }
      }
    }
    for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
        pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
      if (pUVar10 == &APlayerPawn::PrivateStaticClass) {
        if (((*(float *)(this + 0x94c) != *(float *)(this + 0x958)) ||
            (*(float *)(this + 0x950) != *(float *)(this + 0x95c))) ||
           (*(float *)(this + 0x954) != *(float *)(this + 0x960))) {
          if (*(float *)(this + 0x94c) != *(float *)(this + 0x958)) {
            pFStack_24 = (FSkelAnimSeq *)(*(float *)(this + 0x94c) - *(float *)(this + 0x958));
            pFStack_30 = (FSkelAnimSeq *)((float)pFStack_24 * param_1);
            if ((float)pFStack_24 <= 0.0) {
              pFVar12 = pFStack_30;
              if (-1.0 <= (float)pFStack_30) {
                pFVar12 = (FSkelAnimSeq *)0xbf800000;
              }
              *(float *)(this + 0x94c) = *(float *)(this + 0x94c) - (float)pFVar12;
            }
            else if ((float)pFStack_30 < 1.0 == ((float)pFStack_30 == 1.0)) {
              *(float *)(this + 0x94c) = *(float *)(this + 0x94c) - (float)pFStack_30;
            }
            else {
              *(float *)(this + 0x94c) = *(float *)(this + 0x94c) - 1.0;
            }
            pFStack_2c = pFStack_24;
            if ((float)pFStack_24 < 0.0) {
              pFStack_2c = (FSkelAnimSeq *)-(float)pFStack_24;
            }
            if ((float)pFStack_2c <= 1.0) {
              *(undefined4 *)(this + 0x94c) = *(undefined4 *)(this + 0x958);
            }
          }
          if (*(float *)(this + 0x950) != *(float *)(this + 0x95c)) {
            pFStack_24 = (FSkelAnimSeq *)(*(float *)(this + 0x950) - *(float *)(this + 0x95c));
            pFStack_30 = (FSkelAnimSeq *)((float)pFStack_24 * param_1);
            if ((float)pFStack_24 <= 0.0) {
              pFVar12 = pFStack_30;
              if (-1.0 <= (float)pFStack_30) {
                pFVar12 = (FSkelAnimSeq *)0xbf800000;
              }
              *(float *)(this + 0x950) = *(float *)(this + 0x950) - (float)pFVar12;
            }
            else if ((float)pFStack_30 < 1.0 == ((float)pFStack_30 == 1.0)) {
              *(float *)(this + 0x950) = *(float *)(this + 0x950) - (float)pFStack_30;
            }
            else {
              *(float *)(this + 0x950) = *(float *)(this + 0x950) - 1.0;
            }
            pFStack_2c = pFStack_24;
            if ((float)pFStack_24 < 0.0) {
              pFStack_2c = (FSkelAnimSeq *)-(float)pFStack_24;
            }
            if ((float)pFStack_2c <= 1.0) {
              *(undefined4 *)(this + 0x950) = *(undefined4 *)(this + 0x95c);
            }
          }
          if (*(float *)(this + 0x954) != *(float *)(this + 0x960)) {
            pFStack_24 = (FSkelAnimSeq *)(*(float *)(this + 0x954) - *(float *)(this + 0x960));
            pFStack_30 = (FSkelAnimSeq *)((float)pFStack_24 * param_1);
            if ((float)pFStack_24 <= 0.0) {
              pFVar12 = pFStack_30;
              if (-1.0 <= (float)pFStack_30) {
                pFVar12 = (FSkelAnimSeq *)0xbf800000;
              }
              *(float *)(this + 0x954) = *(float *)(this + 0x954) - (float)pFVar12;
            }
            else if ((float)pFStack_30 < 1.0 == ((float)pFStack_30 == 1.0)) {
              *(float *)(this + 0x954) = *(float *)(this + 0x954) - (float)pFStack_30;
            }
            else {
              *(float *)(this + 0x954) = *(float *)(this + 0x954) - 1.0;
            }
            pFStack_2c = pFStack_24;
            if ((float)pFStack_24 < 0.0) {
              pFStack_2c = (FSkelAnimSeq *)-(float)pFStack_24;
            }
            if ((float)pFStack_2c <= 1.0) {
              *(undefined4 *)(this + 0x954) = *(undefined4 *)(this + 0x960);
            }
          }
        }
        break;
      }
    }
    AVar3 = this[0x194];
    if ((AVar3 != (AActor)0x0) && (AVar3 != this[0x175])) {
      pFStack_24 = (FSkelAnimSeq *)(uint)(byte)this[0x175];
      fVar16 = (float)(int)((int)pFStack_24 - (uint)(byte)AVar3);
      if (fVar16 <= 0.0) {
        pFStack_2c = (FSkelAnimSeq *)(param_1 * 3.0 * fVar16);
        if (-1.0 <= (float)pFStack_2c) {
          pFStack_2c = (FSkelAnimSeq *)0xbf800000;
        }
        uStack_18 = (float)CONCAT22(in_FPUControlWord,(undefined2)uStack_18);
        pFStack_30 = (FSkelAnimSeq *)(int)ROUND((float)(int)pFStack_24 - (float)pFStack_2c);
        this[0x175] = pFStack_30._0_1_;
      }
      else {
        pFStack_2c = (FSkelAnimSeq *)(param_1 * 3.0 * fVar16);
        if ((float)pFStack_2c < 1.0 != ((float)pFStack_2c == 1.0)) {
          pFStack_2c = (FSkelAnimSeq *)0x3f800000;
        }
        uStack_18 = (float)CONCAT22(in_FPUControlWord,(undefined2)uStack_18);
        pFStack_30 = (FSkelAnimSeq *)(int)ROUND((float)(int)pFStack_24 - (float)pFStack_2c);
        this[0x175] = pFStack_30._0_1_;
      }
    }
    if (fStack_28 == 0.0) {
      if (this[0x32] == (AActor)0x3) {
        if (this[0x31] == (AActor)0x4) {
          if (pAStack_1c != (AActor *)0x0) {
            for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
                pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
              if (pUVar10 == &APlayerPawn::PrivateStaticClass) {
                if ((this != (AActor *)0x0) && (iVar6 = *(int *)(this + 0x8b4), iVar6 != 0)) {
                  pUVar10 = *(UClass **)(iVar6 + 0x24);
                  goto LAB_10397779;
                }
                break;
              }
            }
          }
LAB_103977eb:
          if (0.0 < *(float *)(this + 0x44)) {
            fStack_28 = param_1 + *(float *)(this + 0x48);
            *(float *)(this + 0x48) = fStack_28;
            if (*(float *)(this + 0x44) < fStack_28 != (*(float *)(this + 0x44) == fStack_28)) {
              if (0.0 < *(float *)(this + 0x44)) {
                pFStack_30 = (FSkelAnimSeq *)FUN_1040ac80();
                *(float *)(this + 0x48) =
                     *(float *)(this + 0x48) - (float)(int)pFStack_30 * *(float *)(this + 0x44);
                if ((pFStack_30 != (FSkelAnimSeq *)0x0) && ((*(uint *)(this + 0x28) & 0x2000) == 0))
                {
                  *(float *)(this + 0x44) = (float)extraout_ST0_00;
                }
              }
              pUVar8 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_Timer,0);
              (**(code **)(*(int *)this + 0x10))(pUVar8,0,0);
            }
          }
          pFStack_30 = (FSkelAnimSeq *)param_1;
          pUVar8 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_Tick,0);
          (**(code **)(*(int *)this + 0x10))(pUVar8,&pFStack_30,0);
          (**(code **)(*(int *)this + 0x14))(param_1);
        }
      }
      else if ((byte)this[0x31] < 2) {
        if (this[0x30] == (AActor)0x2) {
          (**(code **)(*(int *)this + 0x98))(param_1);
          this_01 = pAStack_1c;
        }
      }
      else {
        this_00 = (APlayerPawn *)0x0;
        if (pAStack_1c != (AActor *)0x0) {
          for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
              pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
            this_00 = (APlayerPawn *)this;
            if (pUVar10 == &APlayerPawn::PrivateStaticClass) goto LAB_103978e6;
          }
          this_00 = (APlayerPawn *)0x0;
        }
LAB_103978e6:
        Profiler::Start(&GProfile,0xe9,2);
        if ((this_00 == (APlayerPawn *)0x0) || (*(int *)(this_00 + 0x87c) == 0)) {
          if (param_2 == 1) {
LAB_103979bd:
            Profiler::Stop(&GProfile,0xe9,2);
            ExceptionList = pvStack_10;
            return 1;
          }
          if ((*(int *)(this + 0xc) == 0) || ((*(uint *)(*(int *)(this + 0xc) + 0x20) & 0x10) != 0))
          {
            eventTick(this,param_1);
          }
        }
        else {
          for (pUVar10 = *(UClass **)(this_00 + 0x24); pUVar10 != (UClass *)0x0;
              pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
            if (pUVar10 == &ACamera::PrivateStaticClass) {
              if ((*(uint *)(this_00 + 0x8a4) & 0x800) == 0) goto LAB_103979bd;
              break;
            }
          }
          (**(code **)(**(int **)(this_00 + 0x87c) + 0x54))(param_1);
          APlayerPawn::eventPlayerInput(this_00,param_1);
          eventTick(this,param_1);
          APlayerPawn::eventPlayerTick(this_00,param_1);
          (**(code **)(**(int **)(this_00 + 0x87c) + 0x54))(0xbf800000);
          if ((*(int *)(*(int *)(this + 0x68) + 0x88) != 0) &&
             (*(int *)(*(int *)(*(int *)(this + 0x68) + 0x88) + 0x38) == 0)) {
            *(undefined4 *)(this_00 + 0xb58) = *(undefined4 *)(this_00 + 0x4f8);
            *(undefined4 *)(this_00 + 0xb5c) = *(undefined4 *)(this_00 + 0x4fc);
          }
        }
        (**(code **)(*(int *)this + 0x14))(param_1);
        if (0.0 < *(float *)(this + 0x44)) {
          fStack_28 = param_1 + *(float *)(this + 0x48);
          *(float *)(this + 0x48) = fStack_28;
          if (*(float *)(this + 0x44) < fStack_28 != (*(float *)(this + 0x44) == fStack_28)) {
            if (0.0 < *(float *)(this + 0x44)) {
              pFStack_30 = (FSkelAnimSeq *)FUN_1040ac80();
              *(float *)(this + 0x48) =
                   *(float *)(this + 0x48) - (float)(int)pFStack_30 * *(float *)(this + 0x44);
              if ((pFStack_30 != (FSkelAnimSeq *)0x0) && ((*(uint *)(this + 0x28) & 0x2000) == 0)) {
                *(float *)(this + 0x44) = (float)extraout_ST0_01;
              }
            }
            pUVar8 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_Timer,0);
            (**(code **)(*(int *)this + 0x10))(pUVar8,0,0);
          }
        }
        Profiler::Stop(&GProfile,0xe9,2);
        if (*(float *)(this + 0x4c) != 0.0) {
          pFStack_30 = (FSkelAnimSeq *)(*(float *)(this + 0x4c) - param_1);
          *(FSkelAnimSeq **)(this + 0x4c) = pFStack_30;
          if ((float)pFStack_30 < 0.0001 != ((float)pFStack_30 == 0.0001)) {
            pUVar8 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_Expired,0);
            (**(code **)(*(int *)this + 0x10))(pUVar8,0,0);
            (**(code **)(**(int **)(this + 0x68) + 0x94))(this,0);
            ExceptionList = pvStack_10;
            return 1;
          }
          if (((float)pFStack_30 <= 1.0) && (this[0x12d] != (AActor)0x4)) {
            *(FSkelAnimSeq **)(this + 0x198) = pFStack_30;
            this[0x12d] = (AActor)0x5;
          }
        }
        Profiler::Start(&GProfile,0xea,2);
        if ((this[0x30] != (AActor)0x0) && (this[0x31] != (AActor)0x3)) {
          (**(code **)(*(int *)this + 0x98))(param_1);
        }
        Profiler::Stop(&GProfile,0xea,2);
        this_01 = pAStack_1c;
      }
    }
    else {
      if ((((*(uint *)(pAStack_1c + 0x408) & 2) != 0) &&
          ((*(uint *)(pAStack_1c + 0x408) & 0x8000) == 0)) &&
         ((*(byte *)(*(int *)(this + 0x94) + 0x48c) & 2) == 0)) {
        uStack_58 = 0xffffffff;
        uStack_78 = 0;
        uStack_54 = 0xffffffff;
        uStack_74 = 0;
        uStack_70 = 0;
        uStack_6c = 0;
        uStack_68 = 0;
        fStack_64 = 0.0;
        uStack_80 = 0;
        fStack_5c = 1.0;
        uStack_7c = 0;
        pFStack_44 = *(FSkelAnimSeq **)(this + 0x1f0);
        uStack_60 = 0;
        pFStack_40 = *(FSkelAnimSeq **)(this + 0x1f0);
        fStack_3c = *(float *)(this + 500);
        pFStack_50 = (FSkelAnimSeq *)(*(float *)(this + 0xdc) - 0.0);
        fStack_4c = *(float *)(this + 0xe0) - 0.0;
        fStack_48 = *(float *)(this + 0xe4) - 8.0;
        pFStack_30 = pFStack_50;
        pFStack_2c = (FSkelAnimSeq *)fStack_4c;
        fStack_28 = fStack_48;
        (**(code **)(**(int **)(this + 0x68) + 0xc0))
                  (&uStack_80,this,&pFStack_50,this + 0xdc,6,pFStack_44,pFStack_40,fStack_3c,0);
        if ((fStack_5c == 1.0) || (fStack_64 < 0.7)) {
          iVar6 = *(int *)(this + 0x94);
          fVar16 = *(float *)(iVar6 + 0x40c);
          fVar2 = *(float *)(iVar6 + 0x410);
          *(float *)(this + 0x10c) =
               param_1 * *(float *)(iVar6 + 0x408) * 0.5 + *(float *)(this + 0x10c);
          *(float *)(this + 0x110) = fVar16 * 0.5 * param_1 + *(float *)(this + 0x110);
          *(float *)(this + 0x114) = fVar2 * 0.5 * param_1 + *(float *)(this + 0x114);
        }
      }
      pFStack_44 = (FSkelAnimSeq *)(*(float *)(this + 0x10c) * param_1);
      pFStack_40 = (FSkelAnimSeq *)(*(float *)(this + 0x110) * param_1);
      fStack_3c = param_1 * *(float *)(this + 0x114);
      pFStack_30 = pFStack_44;
      pFStack_2c = pFStack_40;
      fStack_28 = fStack_3c;
      moveSmooth(this,pFStack_44,pFStack_40,fStack_3c);
      if ((*(int *)(this + 0xc) == 0) ||
         (this_01 = pAStack_1c, (*(uint *)(*(int *)(this + 0xc) + 0x20) & 0x10) != 0)) {
        pFStack_30 = (FSkelAnimSeq *)param_1;
        pUVar8 = UObject::FindFunctionChecked((UObject *)this,_ENGINE_Tick,0);
        (**(code **)(*(int *)this + 0x10))(pUVar8,&pFStack_30,0);
        this_01 = pAStack_1c;
      }
    }
    if (((*(int *)(*(int *)(this + 0x68) + 0x88) != 0) &&
        (*(int *)(*(int *)(*(int *)(this + 0x68) + 0x88) + 0x38) != 0)) &&
       (this[0x31] == (AActor)0x4)) {
      if (this_01 == (AActor *)0x0) {
        ExceptionList = pvStack_10;
        return 1;
      }
      for (pUVar10 = *(UClass **)(this + 0x24); pUVar10 != (UClass *)0x0;
          pUVar10 = *(UClass **)(pUVar10 + 0x28)) {
        if (pUVar10 == &APlayerPawn::PrivateStaticClass) {
          if (((this != (AActor *)0x0) && (*(int *)(this + 0x8b4) != 0)) &&
             ((((byte)this[0x408] & 1) == 0 &&
              (iVar6 = thunk_FUN_103967f0(*(int *)(this + 0x8b4)), iVar6 != 0)))) {
            *(undefined4 *)(this + 0xb3c) = *(undefined4 *)(iVar6 + 0x4f8);
            *(undefined4 *)(this + 0xb40) = *(undefined4 *)(iVar6 + 0x4fc);
            *(undefined4 *)(this + 0xb44) = *(undefined4 *)(iVar6 + 0x500);
            *(undefined4 *)(this + 0xb48) = *(undefined4 *)(iVar6 + 0x520);
            iVar6 = *(int *)(iVar6 + 0x4e0);
            if (iVar6 != 0) {
              *(undefined4 *)(this + 0xb4c) = *(undefined4 *)(iVar6 + 0x438);
              *(undefined4 *)(this + 0xb50) = *(undefined4 *)(iVar6 + 0x43c);
              *(undefined4 *)(this + 0xb54) = *(undefined4 *)(iVar6 + 0x440);
            }
          }
          break;
        }
      }
    }
    if (this_01 != (AActor *)0x0) {
      if ((((byte)*(APawn *)(this_01 + 0x408) & 2) != 0) && (2 < (byte)this[0x31])) {
        if (((byte)*(APawn *)(this_01 + 0x40c) & 1) == 0) {
          *(undefined4 *)(this_01 + 0x4f8) = *(undefined4 *)(this + 0xe8);
          *(undefined4 *)(this_01 + 0x4fc) = *(undefined4 *)(this + 0xec);
          *(undefined4 *)(this_01 + 0x500) = *(undefined4 *)(this + 0xf0);
        }
        else {
          pFStack_30 = (FSkelAnimSeq *)param_1;
          pUVar8 = UObject::FindFunctionChecked((UObject *)this_01,_ENGINE_UpdateEyeHeight,0);
          (**(code **)(*(int *)this_01 + 0x10))(pUVar8,&pFStack_30,0);
        }
      }
      if ((this[0x31] == (AActor)0x4) && (param_2 == 2)) {
        if (*(float *)(this_01 + 0x410) < 0.0) {
          *(float *)(this_01 + 0x410) = *(float *)(this_01 + 0x410) + 0.2;
        }
        *(float *)(this_01 + 0x410) = *(float *)(this_01 + 0x410) - param_1;
        if ((((byte)*(APawn *)(this_01 + 0x408) & 2) != 0) &&
           (((byte)*(APawn *)(this_01 + 0x28) & 2) == 0)) {
          APawn::ShowSelf((APawn *)this_01);
        }
        if ((*(float *)(this_01 + 0x410) < 0.0) &&
           ((*(int *)(this_01 + 0xc) == 0 ||
            ((*(uint *)(*(int *)(this_01 + 0xc) + 0x20) & 0x200) != 0)))) {
          APawn::CheckEnemyVisible((APawn *)this_01);
          *(undefined4 *)(this_01 + 0x410) = 0x3dcccccd;
        }
        if (0.0 < *(float *)(this_01 + 0x414)) {
          param_2 = (ELevelTick)(*(float *)(this_01 + 0x414) - param_1);
          *(ELevelTick *)(this_01 + 0x414) = param_2;
          if ((float)param_2 < 0.001) {
            *(undefined4 *)(this_01 + 0x414) = 0;
            pUVar8 = UObject::FindFunctionChecked((UObject *)this_01,_ENGINE_PainTimer,0);
            (**(code **)(*(int *)this_01 + 0x10))(pUVar8,0,0);
          }
        }
        if (0.0 < *(float *)(this_01 + 0x418)) {
          param_2 = (ELevelTick)(*(float *)(this_01 + 0x418) - param_1);
          *(ELevelTick *)(this_01 + 0x418) = param_2;
          if ((float)param_2 < 0.001) {
            *(undefined4 *)(this_01 + 0x418) = 0;
            pUVar8 = UObject::FindFunctionChecked((UObject *)this_01,_ENGINE_SpeechTimer,0);
            (**(code **)(*(int *)this_01 + 0x10))(pUVar8,0,0);
          }
        }
        if (0.0 < *(float *)(this_01 + 0x41c)) {
          param_2 = (ELevelTick)(*(float *)(this_01 + 0x41c) - param_1);
          *(ELevelTick *)(this_01 + 0x41c) = param_2;
          if ((float)param_2 < 0.001) {
            *(undefined4 *)(this_01 + 0x41c) = 0;
            pUVar8 = UObject::FindFunctionChecked((UObject *)this_01,_ENGINE_AmbientSoundTimer,0);
            (**(code **)(*(int *)this_01 + 0x10))(pUVar8,0,0);
          }
        }
        if ((*(uint *)(this_01 + 0x408) & 0x80000000) != 0) {
          pUVar8 = UObject::FindFunctionChecked((UObject *)this_01,_ENGINE_UpdateTactics,0);
          (**(code **)(*(int *)this_01 + 0x10))(pUVar8,&param_1,0);
        }
      }
    }
  }
  ExceptionList = pvStack_10;
  return 1;
code_r0x10396d98:
  if (((byte)this[0x2c] & 2) != 0) {
    eventFrameNotify(this,0);
  }
  uStack_18 = ((*(float *)(this + 0x54) - 0.0) * uStack_18) /
              (*(float *)(this + 0x54) - (float)pFStack_24);
  *(undefined4 *)(this + 0x54) = 0;
  if (*(float *)(this + 0x58) == 0.0) {
LAB_10396dd3:
    *(uint *)(this + 0x28) = *(uint *)(this + 0x28) | 0x10;
LAB_10396dd7:
    if (fStack_28 == 0.0) {
      eventAnimEnd(this);
    }
  }
  goto LAB_103969b5;
LAB_10397779:
  if (pUVar10 == (UClass *)0x0) goto LAB_103977eb;
  if (pUVar10 == &APawn::PrivateStaticClass) {
    if (iVar6 != 0) {
      *(undefined4 *)(this + 0xb3c) = *(undefined4 *)(iVar6 + 0x4f8);
      *(undefined4 *)(this + 0xb40) = *(undefined4 *)(iVar6 + 0x4fc);
      *(undefined4 *)(this + 0xb44) = *(undefined4 *)(iVar6 + 0x500);
      *(undefined4 *)(this + 0xb48) = *(undefined4 *)(iVar6 + 0x520);
      iVar6 = *(int *)(iVar6 + 0x4e0);
      if (iVar6 != 0) {
        *(undefined4 *)(this + 0xb4c) = *(undefined4 *)(iVar6 + 0x438);
        *(undefined4 *)(this + 0xb50) = *(undefined4 *)(iVar6 + 0x43c);
        *(undefined4 *)(this + 0xb54) = *(undefined4 *)(iVar6 + 0x440);
      }
    }
    goto LAB_103977eb;
  }
  pUVar10 = *(UClass **)(pUVar10 + 0x28);
  goto LAB_10397779;
}

