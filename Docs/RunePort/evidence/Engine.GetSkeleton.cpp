// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall USkelModel::GetSkeleton(class AActor *,class FCoords const &,class
   FName,int,class FName,int) */

void __thiscall
USkelModel::GetSkeleton
          (USkelModel *this,AActor *param_1,FCoords *param_2,int param_4,undefined4 param_5,
          int param_6,undefined4 param_7)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uStack_6c;
  FSkelAnimSeq aFStack_5c [52];
  USkelModel *pUStack_28;
  FCacheItem *pFStack_24;
  int iStack_20;
  FSkelAnimSeq *pFStack_1c;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x5470  1242
                       ?GetSkeleton@USkelModel@@QAEXPAVAActor@@ABVFCoords@@VFName@@H2H@Z */
  puStack_c = &LAB_1041e2a0;
  pvStack_10 = ExceptionList;
  uStack_6c = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_6c;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  pFStack_24 = (FCacheItem *)0x0;
  pUStack_28 = this;
  DAT_105d9448 = LockDSkel(this,param_1,&pFStack_24);
  for (iVar4 = 0; iStack_20 = iVar4, iVar4 < 2; iVar4 = iVar4 + 1) {
    if ((iVar4 == 0) || (param_6 == 0)) {
      uStack_18 = param_5;
      iVar3 = param_4;
    }
    else {
      uStack_18 = param_7;
      iVar3 = param_6;
    }
    pFStack_1c = GetAnimSeq(this,param_1,iVar3);
    for (iVar3 = 0; iVar3 < *(int *)(this + 0x58); iVar3 = iVar3 + 1) {
      if (*(int *)(iVar3 * 0x8c + 0x18 + *(int *)(this + 0x90)) == iVar4) {
        puVar5 = (undefined4 *)(iVar3 * 0x2c + DAT_105d96c8);
        puVar1 = (undefined4 *)GetJointState(this,aFStack_5c,(int)pFStack_1c,iVar3);
        for (iVar2 = 0xb; this = pUStack_28, iVar4 = iStack_20, iVar2 != 0; iVar2 = iVar2 + -1) {
          *puVar5 = *puVar1;
          puVar1 = puVar1 + 1;
          puVar5 = puVar5 + 1;
        }
      }
    }
  }
  SetAnimFrame(this,param_2,param_1);
  UnlockDSkel(this,pFStack_24);
  ExceptionList = pvStack_10;
  return;
}

