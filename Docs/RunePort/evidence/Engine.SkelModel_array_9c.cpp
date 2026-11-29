// Ghidra pseudocode, not buildable original source.

FArchive * FUN_103e6d60(FArchive *param_1,FArray *param_2)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uStack_34;
  int local_1c;
  int local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_1041e7b0;
  local_10 = ExceptionList;
  uStack_34 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_34;
  ExceptionList = &local_10;
  iVar4 = 0;
  local_8 = 0;
  FArray::CountBytes(param_2,param_1,0x2c);
  if (*(int *)(param_1 + 0xc) == 0) {
    operator<<(param_1,(FCompactIndex *)(param_2 + 4));
    for (; iVar4 < *(int *)(param_2 + 4); iVar4 = iVar4 + 1) {
      iVar3 = iVar4 * 0x2c + *(int *)param_2;
      uVar2 = thunk_FUN_1039c950(param_1,iVar3);
      thunk_FUN_10331510(uVar2,iVar3 + 0x20);
    }
  }
  else {
    operator<<(param_1,(FCompactIndex *)&local_1c);
    thunk_FUN_1033f890(local_1c);
    for (local_18 = 0; local_18 < local_1c; local_18 = local_18 + 1) {
      iVar4 = FArray::Add(param_2,1,0x2c);
      puVar1 = (undefined4 *)(iVar4 * 0x2c + *(int *)param_2);
      if (puVar1 == (undefined4 *)0x0) {
        puVar1 = (undefined4 *)0x0;
      }
      else {
        *puVar1 = 0;
        puVar1[1] = 0;
        puVar1[4] = 0x41f00000;
        puVar1[2] = 0;
        puVar1[3] = 0;
        puVar1[5] = 0;
        puVar1[6] = 0;
        puVar1[7] = 0;
        puVar1[8] = 0;
        puVar1[9] = 0;
        puVar1[10] = 0;
      }
      uVar2 = thunk_FUN_1039c950(param_1,puVar1);
      thunk_FUN_10331510(uVar2,puVar1 + 8);
    }
  }
  ExceptionList = local_10;
  return param_1;
}

