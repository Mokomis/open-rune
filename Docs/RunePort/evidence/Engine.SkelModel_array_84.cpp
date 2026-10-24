// Ghidra pseudocode, not buildable original source.

FArchive * FUN_103e6a40(FArchive *param_1,FArray *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  uint uStack_30;
  int local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_1041e750;
  local_10 = ExceptionList;
  uStack_30 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_30;
  ExceptionList = &local_10;
  iVar3 = 0;
  local_8 = 0;
  FArray::CountBytes(param_2,param_1,0xf4);
  if (*(int *)(param_1 + 0xc) == 0) {
    operator<<(param_1,(FCompactIndex *)(param_2 + 4));
    for (iVar3 = 0; iVar3 < *(int *)(param_2 + 4); iVar3 = iVar3 + 1) {
      thunk_FUN_103e2df0(param_1,iVar3 * 0xf4 + *(int *)param_2);
    }
  }
  else {
    operator<<(param_1,(FCompactIndex *)&local_18);
    thunk_FUN_1033f700(local_18);
    while (iVar3 < local_18) {
      iVar1 = FArray::Add(param_2,1,0xf4);
      if (iVar1 * 0xf4 + *(int *)param_2 == 0) {
        thunk_FUN_103e2df0(param_1,0);
        iVar3 = iVar3 + 1;
      }
      else {
        uVar2 = thunk_FUN_103e2bb0();
        thunk_FUN_103e2df0(param_1,uVar2);
        iVar3 = iVar3 + 1;
      }
    }
  }
  ExceptionList = local_10;
  return param_1;
}

