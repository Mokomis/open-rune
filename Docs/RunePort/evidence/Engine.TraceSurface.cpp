// Ghidra pseudocode, not buildable original source.

undefined4
FUN_103d5860(int param_1,int param_2,float param_3,float param_4,float param_5,int param_6)

{
  float *pfVar1;
  byte bVar2;
  int iVar3;
  float fVar4;
  float *pfVar5;
  undefined4 uVar6;
  int iVar7;
  uint uStack_78;
  float local_58;
  float local_54;
  float local_50;
  float local_4c;
  float local_48;
  float local_44;
  float local_40;
  float local_3c;
  float local_38;
  int local_2c;
  FVector *local_28;
  float local_24;
  float local_20;
  float local_1c;
  int local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_1041d790;
  local_10 = ExceptionList;
  uStack_78 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_78;
  local_8 = 0;
  if (param_2 == -1) {
    return 0xffffffff;
  }
  bVar2 = *(byte *)(*(int *)(param_1 + 0x58) + 0x36 + param_2 * 0x44);
  local_18 = *(int *)(param_1 + 0x58) + param_2 * 0x44;
  ExceptionList = &local_10;
  if (bVar2 != 0) {
    local_2c = *(int *)(param_1 + 0x68) + *(int *)(local_18 + 0x18) * 8;
    local_28 = (FVector *)
               (*(int *)(param_1 + 0x78) +
               *(int *)(*(int *)(local_18 + 0x1c) * 0x40 + 0xc + *(int *)(param_1 + 0x98)) * 0xc);
    iVar7 = 0;
    pfVar5 = (float *)(*(int *)(param_1 + 0x88) + *(int *)(local_2c + -8 + (uint)bVar2 * 8) * 0xc);
    fVar4 = 0.0;
    local_14 = (undefined1 *)&uStack_78;
    while( true ) {
      if ((int)(uint)*(byte *)(local_18 + 0x36) <= iVar7) {
        ExceptionList = local_10;
        return *(undefined4 *)(local_18 + 0x1c);
      }
      iVar3 = *(int *)(local_2c + iVar7 * 8);
      pfVar1 = (float *)(*(int *)(param_1 + 0x88) + iVar3 * 0xc);
      local_4c = *(float *)(*(int *)(param_1 + 0x88) + iVar3 * 0xc) - *pfVar5;
      local_48 = pfVar1[1] - pfVar5[1];
      local_44 = pfVar1[2] - pfVar5[2];
      local_24 = local_44;
      local_20 = local_48;
      local_1c = local_4c;
      FVector::operator^(local_28,(FVector *)&local_58);
      local_3c = pfVar1[1];
      local_40 = *pfVar1;
      local_38 = pfVar1[2];
      local_24 = (local_50 * param_5 + param_4 * local_54 + param_3 * local_58) -
                 (local_54 * local_3c + local_58 * local_40 + local_50 * local_38);
      if ((local_24 < 0.0) && (0.0 < fVar4)) break;
      pfVar5 = pfVar1;
      if (local_24 <= 0.0) {
        iVar7 = iVar7 + 1;
        fVar4 = local_24;
      }
      else {
        if (fVar4 < 0.0) break;
        iVar7 = iVar7 + 1;
        fVar4 = local_24;
      }
    }
  }
  uVar6 = thunk_FUN_103d5860(param_1,*(undefined4 *)(local_18 + 0x28),param_3,param_4,param_5,
                             param_6 + 1);
  ExceptionList = local_10;
  return uVar6;
}

