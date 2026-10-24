// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execSweepActors(struct FFrame &,void * const) */

void __thiscall AActor::execSweepActors(AActor *this,FFrame *param_1,void *param_2)

{
  char cVar1;
  char cVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  UClass *pUVar5;
  FMemStack *pFVar6;
  undefined4 *puVar7;
  FVector *pFVar8;
  undefined4 uVar9;
  undefined4 *puVar10;
  undefined4 uVar11;
  code *pcVar12;
  undefined4 *unaff_EDI;
  float10 extraout_ST0;
  FFrame *pFVar13;
  FMemStack **ppFVar14;
  AActor *pAVar15;
  undefined4 uVar16;
  undefined1 *puVar17;
  AActor *pAVar18;
  undefined4 uVar19;
  int iStack_170;
  float fStack_16c;
  int iStack_168;
  FMemStack *pFStack_164;
  UClass *pUStack_160;
  FTaggedMemory *pFStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
  int *piVar20;
  undefined4 auStack_134 [2];
  undefined1 auStack_12c [4];
  int *piStack_128;
  float *pfStack_124;
  FMemStack *pFStack_120;
  UClass *pUStack_11c;
  FTaggedMemory *pFStack_118;
  undefined1 *puStack_10c;
  AActor *pAStack_108;
  ushort *puStack_104;
  uint uStack_100;
  FFrame *pFStack_fc;
  int iStack_f8;
  float fStack_f4;
  int aiStack_f0 [3];
  code *pcStack_e4;
  undefined4 uStack_e0;
  undefined4 uStack_dc;
  undefined4 auStack_d8 [3];
  AActor *pAStack_cc;
  undefined4 uStack_c4;
  FVector aFStack_c0 [8];
  undefined4 uStack_b8;
  undefined1 auStack_b4 [12];
  AActor aAStack_a8 [4];
  FVector aFStack_a4 [8];
  FVector aFStack_9c [4];
  FVector aFStack_98 [4];
  FVector aFStack_94 [8];
  FVector aFStack_8c [8];
  undefined1 auStack_84 [24];
  FVector aFStack_6c [12];
  undefined1 auStack_60 [32];
  uint uStack_40;
  uint uStack_4;
  
                    /* 0x360c  2263  ?execSweepActors@AActor@@QAEXAAUFFrame@@QAX@Z */
  uStack_4 = DAT_1049fd00 ^ (uint)auStack_134;
  pFStack_fc = param_1;
  pUStack_11c = (UClass *)0x0;
  pAStack_cc = this;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&pUStack_11c);
  fStack_f4 = 0.0;
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&fStack_f4);
  if (*(int *)GPropAddr_exref == 0) {
    pfStack_124 = &fStack_f4;
  }
  else {
    pfStack_124 = *(float **)GPropAddr_exref;
  }
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),aiStack_f0);
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),auStack_d8);
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),aFStack_c0);
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),auStack_b4);
  puStack_104 = (ushort *)0x0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&puStack_104);
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),auStack_84);
  if (*(int *)GPropAddr_exref == 0) {
    puStack_10c = auStack_84;
  }
  else {
    puStack_10c = *(undefined1 **)GPropAddr_exref;
  }
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),aAStack_a8);
  if (*(int *)GPropAddr_exref == 0) {
    pAStack_108 = aAStack_a8;
  }
  else {
    pAStack_108 = *(AActor **)GPropAddr_exref;
  }
  iStack_f8 = 0;
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&iStack_f8);
  if (*(int *)GPropAddr_exref == 0) {
    piStack_128 = &iStack_f8;
  }
  else {
    piStack_128 = *(int **)GPropAddr_exref;
  }
  uStack_100 = 0;
  *(undefined4 *)GPropAddr_exref = 0;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_100);
  if (*(int *)GPropAddr_exref == 0) {
    pFStack_120 = (FMemStack *)&uStack_100;
  }
  else {
    pFStack_120 = *(FMemStack **)GPropAddr_exref;
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  Profiler::Start(&GProfile,0xdd,2);
  uStack_e0 = *(undefined4 *)GMem_exref;
  uStack_dc = *(undefined4 *)(GMem_exref + 0xc);
  pcStack_e4 = GMem_exref;
  if (pUStack_11c == (UClass *)0x0) {
    pUStack_11c = &PrivateStaticClass;
  }
  piVar20 = aiStack_f0;
  FVector::operator-(aFStack_c0,aFStack_9c);
  uStack_154 = 0x103d4d90;
  FVector::operator-((FVector *)&uStack_b8,aFStack_94);
  pFVar13 = (FFrame *)FVector::Size(aFStack_a4);
  FVector::Size(aFStack_98);
  FUN_1040ac80();
  pFStack_164 = (FMemStack *)(float)extraout_ST0;
  pUStack_160 = (UClass *)(float)extraout_ST0;
  pFStack_15c = (FTaggedMemory *)(float)extraout_ST0;
  auStack_134[0] = 0;
  uStack_154 = *(undefined4 *)(this + 100);
  uStack_158 = 1;
  iStack_170 = iStack_f8;
  fStack_16c = fStack_f4;
  iStack_168 = aiStack_f0[0];
  pcVar12 = GMem_exref;
  uVar19 = uStack_dc;
  pFStack_120 = pFStack_164;
  pUStack_11c = pUStack_160;
  pFStack_118 = pFStack_15c;
  puVar7 = (undefined4 *)
           (**(code **)(**(int **)(this + 0x68) + 200))
                     (GMem_exref,uStack_e0,uStack_dc,auStack_d8[0]);
  uStack_100 = (uint)**(ushort **)(param_1 + 0xc);
  puStack_104 = *(ushort **)(param_1 + 0xc) + 1;
  *(ushort **)(param_1 + 0xc) = puStack_104;
LAB_103d4eb0:
  while (uVar16 = uVar19, iStack_168 < iStack_170) {
    if (puVar7 != (undefined4 *)0x0) {
      *(undefined4 *)pUStack_160 = puVar7[1];
      *piVar20 = puVar7[2];
      piVar20[1] = puVar7[3];
      piVar20[2] = puVar7[4];
      *unaff_EDI = puVar7[5];
      unaff_EDI[1] = puVar7[6];
      unaff_EDI[2] = puVar7[7];
      if (puVar7[8] != 0) {
        for (pUVar5 = *(UClass **)(puVar7[8] + 0x24); pUVar5 != (UClass *)0x0;
            pUVar5 = *(UClass **)(pUVar5 + 0x28)) {
          if (pUVar5 == &USkelModel::PrivateStaticClass) goto LAB_103d50c0;
        }
      }
      if (puVar7[1] != 0) {
        for (pUVar5 = *(UClass **)(puVar7[1] + 0x24); pUVar5 != (UClass *)0x0;
            pUVar5 = *(UClass **)(pUVar5 + 0x28)) {
          if (pUVar5 == &ALevelInfo::PrivateStaticClass) goto LAB_103d50c0;
        }
      }
      *(undefined4 *)pFStack_164 = 0;
      *(undefined4 *)pFStack_15c = 0;
      goto LAB_103d5072;
    }
    pAVar18 = aAStack_a8;
    puVar17 = auStack_12c;
    fStack_16c = (float)iStack_168 / (float)iStack_170;
    pFVar8 = (FVector *)FVector::operator-((FVector *)&pFStack_fc,aFStack_6c);
    uVar9 = FVector::operator*(pFVar8,(float)puVar17);
    puVar10 = (undefined4 *)FVector::operator+((FVector *)auStack_134,aFStack_8c);
    uStack_b8 = puVar10[2];
    uVar3 = *puVar10;
    uVar4 = puVar10[1];
    pAVar15 = aAStack_a8;
    ppFVar14 = &pFStack_120;
    uVar19 = uVar16;
    pFVar8 = (FVector *)FVector::operator-((FVector *)&pFStack_fc,aFStack_9c);
    uVar11 = FVector::operator*(pFVar8,(float)ppFVar14);
    puVar10 = (undefined4 *)FVector::operator+((FVector *)&piStack_128,aFStack_8c);
    pcVar12 = pcVar12 + 1;
    param_1 = pFVar13;
    if ((int)pcVar12 < (int)pAVar18) {
      puVar7 = (undefined4 *)
               (**(code **)(**(int **)(this + 0x68) + 200))
                         (GMem_exref,*puVar10,puVar10[1],puVar10[2],uVar3,uVar4,uStack_c4,fStack_16c
                          ,iStack_168,pFStack_164,1,*(undefined4 *)(this + 100),0x80,uVar11,pAVar15,
                          uVar16,uVar9);
      this = pAStack_108;
    }
  }
  *(uint *)(param_1 + 0xc) = *(int *)(*(int *)(param_1 + 4) + 0x44) + 1 + uStack_100;
  *(undefined4 *)pUStack_160 = 0;
  goto LAB_103d50f2;
LAB_103d50c0:
  *(undefined4 *)pFStack_164 = puVar7[10];
  *(undefined4 *)pFStack_15c = puVar7[0xb];
LAB_103d5072:
  puVar7 = (undefined4 *)*puVar7;
  cVar1 = **(char **)(param_1 + 0xc);
  while ((cVar1 != '0' && (cVar1 != '1'))) {
    FFrame::Step(param_1,*(UObject **)(param_1 + 8),auStack_60);
    cVar1 = **(char **)(param_1 + 0xc);
  }
  cVar2 = **(char **)(param_1 + 0xc);
  *(char **)(param_1 + 0xc) = *(char **)(param_1 + 0xc) + 1;
  if (cVar2 == '1') {
    *(ushort **)(param_1 + 0xc) = puStack_104;
  }
  uVar19 = uVar16;
  if (cVar1 == '0') {
LAB_103d50f2:
    Profiler::Stop(&GProfile,0xdd,2);
    pFVar6 = pFStack_120;
    if (pFStack_118 == *(FTaggedMemory **)(pFStack_120 + 0xc)) {
      *(UClass **)pFStack_120 = pUStack_11c;
    }
    else {
      FMemStack::FreeChunks(pFStack_120,pFStack_118);
      *(UClass **)pFVar6 = pUStack_11c;
    }
    __security_check_cookie(uStack_40 ^ (uint)&iStack_170);
    return;
  }
  goto LAB_103d4eb0;
}

