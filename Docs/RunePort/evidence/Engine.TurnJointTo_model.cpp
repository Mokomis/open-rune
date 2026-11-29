// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall USkelModel::TurnJointTo(int,class FRotator,class AActor *) */

void __thiscall
USkelModel::TurnJointTo
          (USkelModel *this,int param_1,int param_3,int param_4,int param_5,AActor *param_6)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  DynSkel *pDVar5;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x282e  1925  ?TurnJointTo@USkelModel@@QAEXHVFRotator@@PAVAActor@@@Z */
  puStack_c = &LAB_1041e2d0;
  pvStack_10 = ExceptionList;
  ExceptionList = &pvStack_10;
  iVar2 = *(int *)(param_6 + 0xf0);
  iVar3 = *(int *)(param_6 + 0xec);
  iVar4 = *(int *)(param_6 + 0xe8);
  uStack_8 = 0;
  pDVar5 = LockDSkel(this,param_6,(FCacheItem **)&param_6);
  piVar1 = (int *)(param_1 * 0xa0 + 0x94 + *(int *)pDVar5);
  *piVar1 = param_4 - iVar3;
  piVar1[1] = param_5 - iVar2;
  piVar1[2] = param_3 - iVar4;
  UnlockDSkel(this,(FCacheItem *)param_6);
  ExceptionList = pvStack_10;
  return;
}

