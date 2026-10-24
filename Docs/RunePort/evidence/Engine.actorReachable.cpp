// Ghidra pseudocode, not buildable original source.

/* public: int __thiscall APawn::actorReachable(class AActor *,int) */

int __thiscall APawn::actorReachable(APawn *this,AActor *param_1,int param_2)

{
  AActor *pAVar1;
  int iVar2;
  UClass *pUVar3;
  bool bVar4;
  float10 fVar5;
  float fVar6;
  APawn *pAVar7;
  uint uStack_84;
  undefined4 uStack_74;
  AActor *pAStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  float fStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  float fStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  float fStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x1f1e  1973  ?actorReachable@APawn@@QAEHPAVAActor@@H@Z */
  pAVar1 = param_1;
  puStack_c = &LAB_1041c7d0;
  pvStack_10 = ExceptionList;
  uStack_84 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_84;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  if (param_1 != (AActor *)0x0) {
    pAVar7 = this + 0xdc;
    FVector::operator-((FVector *)(param_1 + 0xdc),(FVector *)&fStack_44);
    fStack_18 = fStack_3c * fStack_3c + fStack_44 * fStack_44 + fStack_40 * fStack_40;
    for (pUVar3 = *(UClass **)(param_1 + 0x24); pUVar3 != (UClass *)0x0;
        pUVar3 = *(UClass **)(pUVar3 + 0x28)) {
      if (pUVar3 == &PrivateStaticClass) {
        if ((*(byte *)(*(int *)(param_1 + 0x424) + 0x48c) & 0x80) == 0) goto LAB_103b5c9a;
        bVar4 = *(int *)(*(int *)(param_1 + 0x424) + 0x444) == *(int *)(this + 0x5e4);
        goto LAB_103b5c65;
      }
    }
    if (*(int *)GIsEditor_exref == 0) {
      if (640000.0 < fStack_18) {
        ExceptionList = pvStack_10;
        return 0;
      }
      if ((*(byte *)(*(int *)(param_1 + 0x94) + 0x48c) & 0x80) != 0) {
        bVar4 = *(int *)(*(int *)(param_1 + 0x94) + 0x444) == *(int *)(this + 0x5e4);
LAB_103b5c65:
        if (!bVar4) {
          ExceptionList = pvStack_10;
          return 0;
        }
      }
    }
LAB_103b5c9a:
    if (((*(byte *)(*(int *)(param_1 + 0x94) + 0x48c) & 2) == 0) ||
       ((*(uint *)(this + 0x408) & 0x4000) != 0)) {
      if (param_2 == 0) {
        uStack_6c = 0;
        uStack_34 = *(undefined4 *)(this + 0xe0);
        uStack_68 = 0;
        uStack_64 = 0;
        uStack_60 = 0;
        uStack_5c = 0;
        uStack_4c = 0xffffffff;
        uStack_58 = 0;
        uStack_48 = 0xffffffff;
        uStack_38 = *(undefined4 *)(this + 0xdc);
        fStack_50 = 1.0;
        fStack_30 = *(float *)(this + 0x51c) + *(float *)(this + 0xe4);
        uStack_74 = 0;
        pAStack_70 = (AActor *)0x0;
        uStack_54 = 0;
        uStack_2c = 0;
        uStack_28 = 0;
        uStack_24 = 0;
        (**(code **)(**(int **)(this + 0x68) + 0xc0))
                  (&uStack_74,this,param_1 + 0xdc,&uStack_38,6,0,0,0,0,pAVar7);
        if ((fStack_50 != 1.0) && (pAStack_70 != param_1)) {
          ExceptionList = pvStack_10;
          return 0;
        }
      }
      for (pUVar3 = *(UClass **)(param_1 + 0x24); pUVar3 != (UClass *)0x0;
          pUVar3 = *(UClass **)(pUVar3 + 0x28)) {
        if (pUVar3 == &PrivateStaticClass) {
          fVar6 = *(float *)(this + 0x468);
          if (*(float *)(this + 0x1f0) * 1.5 <= fVar6) {
            fVar6 = *(float *)(this + 0x1f0) * 1.5;
          }
          param_1 = (AActor *)(*(float *)(this + 0x1f0) + fVar6 + *(float *)(param_1 + 0x1f0));
          if (fStack_18 <= (float)param_1 * (float)param_1) {
            ExceptionList = pvStack_10;
            return 1;
          }
          if (640000.0 < fStack_18) {
            fVar6 = FVector::Size((FVector *)&fStack_44);
            fVar5 = (float10)thunk_FUN_10348f30(fVar6 - 800.0,param_1);
            param_1 = (AActor *)(float)fVar5;
          }
          uStack_38 = *(undefined4 *)(this + 0xdc);
          uStack_34 = *(undefined4 *)(this + 0xe0);
          fStack_30 = *(float *)(this + 0xe4);
          uStack_2c = *(undefined4 *)(pAVar1 + 0xdc);
          uStack_28 = *(undefined4 *)(pAVar1 + 0xe0);
          uStack_24 = *(undefined4 *)(pAVar1 + 0xe4);
          iVar2 = (**(code **)(**(int **)(this + 0x68) + 0x8c))
                            (this,*(undefined4 *)(pAVar1 + 0xdc),*(undefined4 *)(pAVar1 + 0xe0),
                             *(undefined4 *)(pAVar1 + 0xe4),1,0);
          if (iVar2 != 0) {
            uStack_24 = *(undefined4 *)(this + 0xe4);
            uStack_2c = *(undefined4 *)(this + 0xdc);
            uStack_28 = *(undefined4 *)(this + 0xe0);
            (**(code **)(**(int **)(this + 0x68) + 0x8c))(this,uStack_38,uStack_34,fStack_30,1,1);
          }
          iVar2 = Reachable(this,uStack_2c,uStack_28,uStack_24,param_1,pAVar1);
          ExceptionList = pvStack_10;
          return iVar2;
        }
      }
      pUVar3 = *(UClass **)(param_1 + 0x24);
      param_1 = (AActor *)0x41700000;
      for (; pUVar3 != (UClass *)0x0; pUVar3 = *(UClass **)(pUVar3 + 0x28)) {
        if (pUVar3 == &AInventory::PrivateStaticClass) goto LAB_103b5f53;
      }
      for (pUVar3 = *(UClass **)(pAVar1 + 0x24); pUVar3 != (UClass *)0x0;
          pUVar3 = *(UClass **)(pUVar3 + 0x28)) {
        if (pUVar3 == &ATrigger::PrivateStaticClass) goto LAB_103b5f53;
      }
      goto LAB_103b5f68;
    }
  }
  ExceptionList = pvStack_10;
  return 0;
LAB_103b5f53:
  param_1 = (AActor *)((*(float *)(pAVar1 + 0x1f0) + *(float *)(this + 0x1f0)) - 2.0);
LAB_103b5f68:
  uStack_34 = *(undefined4 *)(this + 0xe0);
  fStack_30 = *(float *)(this + 0xe4);
  uStack_38 = *(undefined4 *)(this + 0xdc);
  uStack_28 = *(undefined4 *)(pAVar1 + 0xe0);
  uStack_24 = *(undefined4 *)(pAVar1 + 0xe4);
  uStack_2c = *(undefined4 *)(pAVar1 + 0xdc);
  iVar2 = (**(code **)(**(int **)(this + 0x68) + 0x8c))
                    (this,*(undefined4 *)(pAVar1 + 0xdc),*(undefined4 *)(pAVar1 + 0xe0),
                     *(undefined4 *)(pAVar1 + 0xe4),1,0);
  if (iVar2 != 0) {
    uStack_24 = *(undefined4 *)(this + 0xe4);
    uStack_2c = *(undefined4 *)(this + 0xdc);
    uStack_28 = *(undefined4 *)(this + 0xe0);
    (**(code **)(**(int **)(this + 0x68) + 0x8c))(this,uStack_38,uStack_34,fStack_30,1,1);
  }
  if (((byte)pAVar1[0x1f8] & 4) == 0) {
    pUVar3 = *(UClass **)(pAVar1 + 0x24);
    while( true ) {
      if (pUVar3 == (UClass *)0x0) {
        iVar2 = Reachable(this,uStack_2c,uStack_28,uStack_24,param_1,0);
        ExceptionList = pvStack_10;
        return iVar2;
      }
      if (pUVar3 == &AWarpZoneMarker::PrivateStaticClass) break;
      pUVar3 = *(UClass **)(pUVar3 + 0x28);
    }
  }
  iVar2 = Reachable(this,uStack_2c,uStack_28,uStack_24,param_1,pAVar1);
  ExceptionList = pvStack_10;
  return iVar2;
}

