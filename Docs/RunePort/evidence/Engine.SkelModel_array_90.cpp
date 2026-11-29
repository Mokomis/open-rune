// Ghidra pseudocode, not buildable original source.

FArchive * FUN_103e2870(FArchive *param_1,FArray *param_2)

{
  int iVar1;
  FPlane *this;
  int iVar2;
  uint uStack_38;
  int local_1c;
  int local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_1041e4b0;
  local_10 = ExceptionList;
  uStack_38 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_38;
  ExceptionList = &local_10;
  local_8 = 0;
  FArray::CountBytes(param_2,param_1,0x8c);
  if (*(int *)(param_1 + 0xc) == 0) {
    operator<<(param_1,(FCompactIndex *)(param_2 + 4));
    for (iVar1 = 0; iVar1 < *(int *)(param_2 + 4); iVar1 = iVar1 + 1) {
      thunk_FUN_103dd200(param_1,iVar1 * 0x8c + *(int *)param_2);
    }
  }
  else {
    operator<<(param_1,(FCompactIndex *)&local_1c);
    for (iVar1 = 0; iVar1 < *(int *)(param_2 + 4); iVar1 = iVar1 + 1) {
    }
    *(int *)(param_2 + 8) = local_1c;
    *(undefined4 *)(param_2 + 4) = 0;
    FArray::Realloc(param_2,0x8c);
    local_18 = 0;
    while (local_18 < local_1c) {
      iVar1 = FArray::Add(param_2,1,0x8c);
      iVar1 = iVar1 * 0x8c + *(int *)param_2;
      if (iVar1 == 0) {
        thunk_FUN_103dd200(param_1,0);
        local_18 = local_18 + 1;
      }
      else {
        iVar2 = 6;
        this = (FPlane *)(iVar1 + 0x2c);
        while (iVar2 = iVar2 + -1, -1 < iVar2) {
          FPlane::FPlane(this);
          this = this + 0x10;
        }
        thunk_FUN_103dd200(param_1,iVar1);
        local_18 = local_18 + 1;
      }
    }
  }
  ExceptionList = local_10;
  return param_1;
}

