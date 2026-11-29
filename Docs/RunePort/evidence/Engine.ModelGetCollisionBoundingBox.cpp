// Ghidra pseudocode, not buildable original source.

/* public: virtual class FBox __thiscall UModel::GetCollisionBoundingBox(class AActor const *)const
    */

void __thiscall UModel::GetCollisionBoundingBox(UModel *this,AActor *param_1)

{
  UModel *pUVar1;
  int iVar2;
  int *in_stack_00000008;
  uint uStack_78;
  undefined1 auStack_68 [48];
  FCoords aFStack_38 [36];
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x4da4  1178  ?GetCollisionBoundingBox@UModel@@UBE?AVFBox@@PBVAActor@@@Z */
  puStack_c = &LAB_1041ecf0;
  pvStack_10 = ExceptionList;
  uStack_78 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_78;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  if (in_stack_00000008 == (int *)0x0) {
    pUVar1 = this + 0x28;
  }
  else {
    (**(code **)(*in_stack_00000008 + 0x94))(auStack_68);
    pUVar1 = (UModel *)FBox::TransformBy((FBox *)(this + 0x28),aFStack_38);
  }
  for (iVar2 = 7; iVar2 != 0; iVar2 = iVar2 + -1) {
    *(undefined4 *)param_1 = *(undefined4 *)pUVar1;
    pUVar1 = pUVar1 + 4;
    param_1 = param_1 + 4;
  }
  ExceptionList = pvStack_10;
  return;
}

