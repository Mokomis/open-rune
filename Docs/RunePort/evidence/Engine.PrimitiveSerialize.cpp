// Ghidra pseudocode, not buildable original source.

/* public: virtual void __thiscall UPrimitive::Serialize(class FArchive &) */

void __thiscall UPrimitive::Serialize(UPrimitive *this,FArchive *param_1)

{
  undefined4 uVar1;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x3913  1704  ?Serialize@UPrimitive@@UAEXAAVFArchive@@@Z */
  puStack_c = &LAB_1041cec0;
  pvStack_10 = ExceptionList;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  UObject::Serialize((UObject *)this,param_1);
  uVar1 = thunk_FUN_1039a690(param_1,this + 0x28);
  thunk_FUN_1039a5b0(uVar1,this + 0x44);
  ExceptionList = pvStack_10;
  return;
}

