// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall USkelModel::TickSkeleton(class AActor *,float) */

void __thiscall USkelModel::TickSkeleton(USkelModel *this,AActor *param_1,float param_2)

{
  int iVar1;
  int *piVar2;
  USkelModel *this_00;
  DynSkel *pDVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  uint uStack_7c;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  FCoords aFStack_3c [12];
  undefined4 uStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  FCacheItem *pFStack_1c;
  USkelModel *pUStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x3558  1908  ?TickSkeleton@USkelModel@@QAEXPAVAActor@@M@Z */
  puStack_c = &LAB_1041e6e0;
  pvStack_10 = ExceptionList;
  uStack_7c = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_7c;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  pUStack_18 = this;
  pDVar3 = LockDSkel(this,param_1,&pFStack_1c);
  DAT_105d9448 = pDVar3;
  if (((byte)param_1[0x1f8] & 0x20) != 0) {
    for (iVar4 = 0; iVar4 < *(int *)(this + 0x58); iVar4 = iVar4 + 1) {
      iVar1 = iVar4 * 0xa0 + 0x48 + *(int *)pDVar3;
      (&DAT_105d9458)[iVar4 * 3] = *(undefined4 *)(iVar4 * 0xa0 + 0x48 + *(int *)pDVar3);
      (&DAT_105d945c)[iVar4 * 3] = *(undefined4 *)(iVar1 + 4);
      (&DAT_105d9460)[iVar4 * 3] = *(undefined4 *)(iVar1 + 8);
      this = pUStack_18;
    }
  }
  for (iVar4 = 0; iVar4 < *(int *)(pUStack_18 + 0x58); iVar4 = iVar4 + 1) {
    thunk_FUN_103e1730(param_2,param_1,iVar4);
  }
  UnlockDSkel(pUStack_18,pFStack_1c);
  if ((((byte)param_1[0x1f8] & 0x20) != 0) && (param_1[0xa4] != (AActor)0x0)) {
    iVar4 = 0;
    while( true ) {
      this_00 = pUStack_18;
      if (*(int *)(*(int *)(param_1 + 0x68) + 0x30) <= iVar4) break;
      iVar1 = *(int *)(*(int *)(*(int *)(param_1 + 0x68) + 0x2c) + iVar4 * 4);
      if (((iVar1 != 0) && (*(AActor **)(iVar1 + 0x80) == param_1)) &&
         ((int)(uint)*(byte *)(iVar1 + 0x84) < *(int *)(pUStack_18 + 0x58))) {
        DAT_105d9448 = LockDSkel(pUStack_18,param_1,&pFStack_1c);
        puVar6 = &DAT_105d9458 + (uint)*(byte *)(iVar1 + 0x84) * 3;
        FVector::operator-((FVector *)
                           ((uint)*(byte *)(iVar1 + 0x84) * 0xa0 + 0x48 + *(int *)DAT_105d9448),
                           (FVector *)&uStack_30);
        iVar7 = (uint)*(byte *)(iVar1 + 0x84) * 0xa0 + 0x18 + *(int *)DAT_105d9448;
        puVar5 = (undefined4 *)FVector::TransformVectorBy((FVector *)&uStack_30,aFStack_3c);
        uStack_30 = *puVar5;
        uStack_2c = puVar5[1];
        uStack_28 = puVar5[2];
        UnlockDSkel(this_00,pFStack_1c);
        uStack_64 = 0;
        uStack_60 = 0;
        uStack_5c = 0;
        uStack_58 = 0;
        uStack_54 = 0;
        uStack_6c = 0;
        uStack_50 = 0;
        uStack_68 = 0;
        uStack_4c = 0;
        uStack_48 = 0x3f800000;
        uStack_44 = 0xffffffff;
        uStack_40 = 0xffffffff;
        (**(code **)(**(int **)(iVar1 + 0x68) + 0x88))
                  (iVar1,uStack_30,uStack_2c,uStack_28,*(undefined4 *)(iVar1 + 0xe8),
                   *(undefined4 *)(iVar1 + 0xec),*(undefined4 *)(iVar1 + 0xf0),&uStack_6c,0,0,1,0,
                   iVar7,puVar6);
      }
      iVar4 = iVar4 + 1;
    }
  }
  iVar4 = 0;
LAB_103e4aca:
  do {
    if (*(int *)(pUStack_18 + 0x58) <= iVar4) {
      ExceptionList = pvStack_10;
      return;
    }
    iVar1 = *(int *)(param_1 + iVar4 * 4 + 0x334);
    if (iVar1 != 0) {
      if ((*(uint *)(param_1 + 0x28) & 0x4000) != 0) {
        piVar2 = *(int **)(iVar1 + 0x68);
        iVar7 = iVar4;
        puVar6 = (undefined4 *)GetJointPos(pUStack_18,(AActor *)aFStack_3c,(int)param_1);
        (**(code **)(*piVar2 + 0x8c))(iVar1,*puVar6,puVar6[1],puVar6[2],0,1,iVar7);
        iVar4 = iVar4 + 1;
        goto LAB_103e4aca;
      }
      (**(code **)(**(int **)(iVar1 + 0x68) + 0x8c))
                (iVar1,*(undefined4 *)(param_1 + 0xdc),*(undefined4 *)(param_1 + 0xe0),
                 *(undefined4 *)(param_1 + 0xe4),0,1);
    }
    iVar4 = iVar4 + 1;
  } while( true );
}

