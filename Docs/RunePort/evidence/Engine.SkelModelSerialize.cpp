// Ghidra pseudocode; not original, buildable C++ source.

/* public: virtual void __thiscall USkelModel::Serialize(class FArchive &) */

void __thiscall USkelModel::Serialize(USkelModel *this,FArchive *param_1)

{
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x3cab  1705  ?Serialize@USkelModel@@UAEXAAVFArchive@@@Z */
  puStack_c = &LAB_1041e870;
  pvStack_10 = ExceptionList;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  UPrimitive::Serialize((UPrimitive *)this,param_1);
  FArchive::ByteOrderSerialize(param_1,this + 0x54,4);
  FArchive::ByteOrderSerialize(param_1,this + 0x58,4);
  FArchive::ByteOrderSerialize(param_1,this + 0x5c,4);
  FArchive::ByteOrderSerialize(param_1,this + 0x60,4);
  FArchive::ByteOrderSerialize(param_1,this + 100,4);
  FArchive::ByteOrderSerialize(param_1,this + 0x68,4);
  thunk_FUN_103e6a40(param_1,this + 0x84);
  thunk_FUN_103e2870(param_1,this + 0x90);
  thunk_FUN_103e6d60(param_1,this + 0x9c);
  thunk_FUN_103e6ba0(param_1,this + 0xa8);
  FArchive::ByteOrderSerialize(param_1,this + 0x6c,4);
  FArchive::ByteOrderSerialize(param_1,this + 0x70,4);
  FArchive::ByteOrderSerialize(param_1,this + 0x74,4);
  FArchive::ByteOrderSerialize(param_1,this + 0x78,4);
  FArchive::ByteOrderSerialize(param_1,this + 0x7c,4);
  FArchive::ByteOrderSerialize(param_1,this + 0x80,4);
  ExceptionList = pvStack_10;
  return;
}

