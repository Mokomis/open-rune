// Ghidra pseudocode, not buildable original source.

/* public: class DynSkel * __thiscall USkelModel::LockDSkel(class AActor const *,class
   FMemCache::FCacheItem * &)const  */

DynSkel * __thiscall USkelModel::LockDSkel(USkelModel *this,AActor *param_1,FCacheItem **param_2)

{
  undefined4 uVar1;
  DynSkel *pDVar2;
  uint uVar3;
  longlong lVar4;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x4b1f  1437
                       ?LockDSkel@USkelModel@@QBEPAVDynSkel@@PBVAActor@@AAPAVFCacheItem@FMemCache@@@Z
                        */
  puStack_c = &LAB_1041e210;
  pvStack_10 = ExceptionList;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  if (DAT_105d9446 != '\0') {
    appFailAssert("!dSkelLocked",".\\UnSkel.cpp",0x236);
  }
  *param_2 = (FCacheItem *)0x0;
  if (*(int *)(param_1 + 0x24) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(undefined4 *)(*(int *)(param_1 + 0x24) + 4);
  }
  uVar3 = *(int *)(param_1 + 4) * 0x100 + 0x36;
  lVar4 = __allmul(uVar1,0,0,1);
  pDVar2 = (DynSkel *)FMemCache::Get(&GCache,lVar4 + (ulonglong)uVar3,param_2,8);
  if (pDVar2 == (DynSkel *)0x0) {
    uStack_8 = CONCAT31(uStack_8._1_3_,1);
    DAT_105d9448 = (DynSkel *)
                   FMemCache::Create(&GCache,lVar4 + (ulonglong)uVar3,param_2,
                                     *(int *)(this + 0x58) * 0xa0 + 4,8,0);
    *(DynSkel **)DAT_105d9448 = DAT_105d9448 + 4;
    thunk_FUN_103df810(param_1);
  }
  else {
    DAT_105d9448 = pDVar2;
    *(DynSkel **)pDVar2 = pDVar2 + 4;
  }
  DAT_105d9446 = '\x01';
  ExceptionList = pvStack_10;
  return DAT_105d9448;
}

