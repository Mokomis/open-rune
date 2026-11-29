// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall USkelModel::EnsureLatestCoords(class AActor *) */

void __thiscall USkelModel::EnsureLatestCoords(USkelModel *this,AActor *param_1)

{
  AActor *pAVar1;
  uint *puVar2;
  UClass *pUVar3;
  FCoords *pFVar4;
  int iVar5;
  undefined4 *puVar6;
  float *pfVar7;
  FCoords *pFVar8;
  float fVar9;
  uint uStack_c0;
  FCoords aFStack_b0 [48];
  FCoords aFStack_80 [48];
  float afStack_50 [14];
  USkelModel *pUStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x5420  1121  ?EnsureLatestCoords@USkelModel@@QAEXPAVAActor@@@Z */
  pAVar1 = param_1;
  puStack_c = &LAB_1041e650;
  pvStack_10 = ExceptionList;
  uStack_c0 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_c0;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  if ((*(uint *)(param_1 + 0x28) & 0x4000) == 0) {
    pUStack_18 = this;
    if (((*(uint *)(param_1 + 0x1b4) & 0x2000) != 0) && (*(int *)(param_1 + 0x1b8) != 0)) {
      for (pUVar3 = *(UClass **)(param_1 + 0x24); pUVar3 != (UClass *)0x0;
          pUVar3 = *(UClass **)(pUVar3 + 0x28)) {
        if (pUVar3 == &AInventory::PrivateStaticClass) {
          puVar2 = &uStack_c0;
          if (*(int *)(*(int *)(param_1 + 0x1b8) + 0x268) == 0) {
            appFailAssert("Owner->AttachParent->Skeletal",".\\UnSkel.cpp",0x4fc);
            puVar2 = (uint *)puStack_14;
          }
          puStack_14 = (undefined1 *)puVar2;
          EnsureLatestCoords(*(USkelModel **)(*(AActor **)(pAVar1 + 0x1b8) + 0x268),
                             *(AActor **)(pAVar1 + 0x1b8));
          DAT_105d9448 = LockDSkel(*(USkelModel **)(*(AActor **)(pAVar1 + 0x1b8) + 0x268),
                                   *(AActor **)(pAVar1 + 0x1b8),(FCacheItem **)&param_1);
          puVar6 = (undefined4 *)((uint)(byte)pAVar1[0x1bc] * 0xa0 + 0x18 + *(int *)DAT_105d9448);
          pFVar4 = aFStack_80;
          for (iVar5 = 0xc; iVar5 != 0; iVar5 = iVar5 + -1) {
            *(undefined4 *)pFVar4 = *puVar6;
            puVar6 = puVar6 + 1;
            pFVar4 = pFVar4 + 4;
          }
          UnlockDSkel(pUStack_18,(FCacheItem *)param_1);
          pFVar4 = aFStack_80;
          pFVar8 = aFStack_b0;
          for (iVar5 = 0xc; iVar5 != 0; iVar5 = iVar5 + -1) {
            *(undefined4 *)pFVar8 = *(undefined4 *)pFVar4;
            pFVar4 = pFVar4 + 4;
            pFVar8 = pFVar8 + 4;
          }
          pFVar4 = FCoords::operator/=(aFStack_b0,(FRotator *)(pAVar1 + 0xe8));
          fVar9 = *(float *)(pAVar1 + 0xdc);
          pfVar7 = afStack_50;
          for (iVar5 = 0xc; iVar5 != 0; iVar5 = iVar5 + -1) {
            *pfVar7 = *(float *)pFVar4;
            pFVar4 = pFVar4 + 4;
            pfVar7 = pfVar7 + 1;
          }
          afStack_50[0] = fVar9 + afStack_50[0];
          afStack_50[1] = *(float *)(pAVar1 + 0xe0) + afStack_50[1];
          afStack_50[2] = *(float *)(pAVar1 + 0xe4) + afStack_50[2];
          pfVar7 = afStack_50;
          pFVar4 = aFStack_80;
          for (iVar5 = 0xc; iVar5 != 0; iVar5 = iVar5 + -1) {
            *(float *)pFVar4 = *pfVar7;
            pfVar7 = pfVar7 + 1;
            pFVar4 = pFVar4 + 4;
          }
          pFVar4 = aFStack_80;
          fVar9 = 0.0;
          goto LAB_103e3d6f;
        }
      }
    }
    pFVar4 = (FCoords *)(GMath_exref + 0x18);
    fVar9 = 1.0;
    puStack_14 = (undefined1 *)&uStack_c0;
LAB_103e3d6f:
    GetFrame(pUStack_18,pAVar1,pFVar4,fVar9,(FVector *)0x0);
    *(uint *)(pAVar1 + 0x28) = *(uint *)(pAVar1 + 0x28) | 0x4000;
  }
  ExceptionList = pvStack_10;
  return;
}

