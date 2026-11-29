// Ghidra pseudocode, not buildable original source.

FArchive * FUN_103e6ba0(FArchive *param_1,FArray *param_2)

{
  int iVar1;
  void *pvVar2;
  undefined4 uVar3;
  int iVar4;
  uint uStack_30;
  int local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_1041e780;
  local_10 = ExceptionList;
  uStack_30 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_30;
  ExceptionList = &local_10;
  iVar4 = 0;
  local_8 = 0;
  FArray::CountBytes(param_2,param_1,0x30);
  if (*(int *)(param_1 + 0xc) == 0) {
    operator<<(param_1,(FCompactIndex *)(param_2 + 4));
    for (; iVar4 < *(int *)(param_2 + 4); iVar4 = iVar4 + 1) {
      pvVar2 = (void *)(iVar4 * 0x30 + *(int *)param_2);
      FArchive::ByteOrderSerialize(param_1,pvVar2,2);
      uVar3 = (**(code **)(*(int *)param_1 + 0x1c))((int)pvVar2 + 4);
      thunk_FUN_1039a690(uVar3,(int)pvVar2 + 8);
      thunk_FUN_103e2450(param_1,(int)pvVar2 + 0x24);
    }
  }
  else {
    operator<<(param_1,(FCompactIndex *)&local_18);
    thunk_FUN_1033fa20(local_18);
    for (; iVar4 < local_18; iVar4 = iVar4 + 1) {
      iVar1 = FArray::Add(param_2,1,0x30);
      if (iVar1 * 0x30 + *(int *)param_2 == 0) {
        pvVar2 = (void *)0x0;
      }
      else {
        pvVar2 = (void *)thunk_FUN_103e2a30();
      }
      FArchive::ByteOrderSerialize(param_1,pvVar2,2);
      uVar3 = (**(code **)(*(int *)param_1 + 0x1c))((int)pvVar2 + 4);
      thunk_FUN_1039a690(uVar3,(int)pvVar2 + 8);
      thunk_FUN_103e2450(param_1,(int)pvVar2 + 0x24);
    }
  }
  ExceptionList = local_10;
  return param_1;
}

