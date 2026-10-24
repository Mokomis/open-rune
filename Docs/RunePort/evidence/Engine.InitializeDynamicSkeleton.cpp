// Ghidra pseudocode, not buildable original source.

void FUN_103df810(int param_1)

{
  undefined4 uVar1;
  uint *puVar2;
  FSkelAnimSeq *pFVar3;
  int iVar4;
  int *in_ECX;
  int iVar5;
  int iVar6;
  code *pcVar7;
  USkelModel *pUVar8;
  undefined4 *puVar9;
  uint uStack_91c;
  JointState local_90c [4];
  undefined4 auStack_908 [551];
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  USkelModel *local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 *local_1c;
  byte local_15;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_1041e150;
  local_10 = ExceptionList;
  uStack_91c = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  local_14 = (undefined1 *)&uStack_91c;
  ExceptionList = &local_10;
  local_8 = 0;
  iVar5 = 0x32;
  do {
    iVar5 = iVar5 + -1;
  } while (-1 < iVar5);
  if ((param_1 == 0) || (puVar2 = &uStack_91c, *(int *)(param_1 + 0x268) == 0)) {
    appFailAssert("Owner && Owner->Skeletal",".\\UnSkel.cpp",0xcc8);
    puVar2 = (uint *)local_14;
  }
  local_14 = (undefined1 *)puVar2;
  pUVar8 = *(USkelModel **)(param_1 + 0x268);
  local_48 = pUVar8;
  pFVar3 = USkelModel::GetAnimSeq(pUVar8,param_1,*(undefined4 *)(param_1 + 0x50));
  USkelModel::DecodeFrame(pUVar8,pFVar3,0,local_90c);
  iVar5 = 0;
  while (iVar5 < *(int *)(pUVar8 + 0x58)) {
    local_15 = *(byte *)(iVar5 + 0x300 + param_1);
    local_28 = 0;
    iVar6 = *DAT_105d9448;
    local_24 = 0;
    local_20 = 0;
    local_6c = 0;
    local_68 = 0;
    iVar4 = iVar5 * 0xa0;
    local_64 = 0;
    *(undefined4 *)(iVar6 + iVar4) = 0;
    local_34 = 0;
    local_30 = 0;
    *(undefined4 *)(iVar6 + 4 + iVar4) = 0;
    local_2c = 0;
    local_44 = 0;
    local_40 = 0;
    *(undefined4 *)(iVar6 + iVar4 + 8) = 0;
    local_3c = 0;
    puVar9 = (undefined4 *)(iVar4 + 0xc + *DAT_105d9448);
    *puVar9 = 0;
    puVar9[1] = 0;
    puVar9[2] = 0;
    pcVar7 = GMath_exref + 0x18;
    puVar9 = (undefined4 *)(iVar4 + 0x18 + *DAT_105d9448);
    for (iVar6 = 0xc; iVar6 != 0; iVar6 = iVar6 + -1) {
      *puVar9 = *(undefined4 *)pcVar7;
      pcVar7 = pcVar7 + 4;
      puVar9 = puVar9 + 1;
    }
    puVar9 = (undefined4 *)(iVar4 + 0x70 + *DAT_105d9448);
    *puVar9 = 0;
    puVar9[1] = 0;
    puVar9[2] = 0;
    iVar6 = *DAT_105d9448;
    *(undefined4 *)(iVar4 + 0x7c + iVar6) = 0;
    *(undefined4 *)(iVar4 + 0x80 + iVar6) = 0;
    *(undefined4 *)(iVar4 + 0x84 + iVar6) = 0;
    iVar6 = *DAT_105d9448;
    *(undefined4 *)(iVar4 + 0x88 + iVar6) = 0;
    *(undefined4 *)(iVar4 + 0x8c + iVar6) = 0;
    *(undefined4 *)(iVar4 + 0x90 + iVar6) = 0;
    iVar6 = *DAT_105d9448;
    *(undefined4 *)(iVar4 + 0x48 + iVar6) = 0;
    iVar6 = iVar4 + 0x48 + iVar6;
    *(undefined4 *)(iVar6 + 4) = 0;
    *(undefined4 *)(iVar6 + 8) = 0;
    puVar9 = (undefined4 *)(iVar4 + 0x54 + *DAT_105d9448);
    *puVar9 = 0;
    puVar9[1] = 0;
    puVar9[2] = 0;
    iVar6 = *DAT_105d9448;
    *(undefined4 *)(iVar4 + 0x60 + iVar6) = 0;
    iVar6 = iVar4 + 0x60 + iVar6;
    *(undefined4 *)(iVar6 + 4) = 0;
    *(undefined4 *)(iVar6 + 8) = 0;
    puVar9 = (undefined4 *)(iVar4 + 0x94 + *DAT_105d9448);
    *puVar9 = 0;
    puVar9[1] = 0;
    puVar9[2] = 0;
    pUVar8 = local_48;
    if ((local_15 & 2) == 0) {
      if ((local_15 & 4) != 0) {
        iVar6 = *in_ECX;
        local_60 = 0;
        local_5c = 0;
        local_58 = 0;
        *(undefined4 *)(iVar4 + 0x60 + iVar6) = *(undefined4 *)(local_90c + iVar5 * 0x2c);
        *(undefined4 *)(iVar4 + 100 + iVar6) = auStack_908[iVar5 * 0xb];
        *(undefined4 *)(iVar4 + 0x68 + iVar6) = auStack_908[iVar5 * 0xb + 1];
        iVar6 = *in_ECX + iVar4;
        local_1c = (undefined4 *)(iVar6 + 0x60);
        *(undefined4 *)(iVar6 + 0x48) = *(undefined4 *)(iVar6 + 0x60);
        *(undefined4 *)(iVar6 + 0x4c) = *(undefined4 *)(iVar6 + 100);
        *(undefined4 *)(iVar6 + 0x50) = *(undefined4 *)(iVar6 + 0x68);
        iVar6 = *in_ECX;
        *(undefined4 *)(iVar4 + 0x54 + iVar6) = 0;
        iVar6 = iVar4 + 0x54 + iVar6;
        *(undefined4 *)(iVar6 + 4) = 0;
        *(undefined4 *)(iVar6 + 8) = 0;
        puVar9 = (undefined4 *)(iVar4 + 0x70 + *in_ECX);
        *puVar9 = auStack_908[iVar5 * 0xb + 2];
        uVar1 = auStack_908[iVar5 * 0xb + 4];
        puVar9[1] = auStack_908[iVar5 * 0xb + 3];
        puVar9[2] = uVar1;
      }
      iVar5 = iVar5 + 1;
    }
    else {
      iVar6 = *in_ECX;
      local_54 = 0;
      local_50 = 0;
      *(undefined4 *)(iVar4 + 0x60 + iVar6) = 0;
      local_4c = 0;
      *(undefined4 *)(iVar4 + 100 + iVar6) = 0;
      *(undefined4 *)(iVar4 + 0x68 + iVar6) = 0;
      iVar6 = iVar4 + *in_ECX;
      *(undefined4 *)(iVar6 + 0x54) = *(undefined4 *)(iVar6 + 0x60);
      *(undefined4 *)(iVar6 + 0x58) = *(undefined4 *)(iVar6 + 100);
      *(undefined4 *)(iVar6 + 0x5c) = *(undefined4 *)(iVar6 + 0x68);
      iVar6 = *in_ECX;
      *(undefined4 *)(iVar4 + 0x48 + iVar6) = *(undefined4 *)(local_90c + iVar5 * 0x2c);
      *(undefined4 *)(iVar4 + 0x4c + iVar6) = auStack_908[iVar5 * 0xb];
      *(undefined4 *)(iVar4 + iVar6 + 0x50) = auStack_908[iVar5 * 0xb + 1];
      iVar6 = *in_ECX;
      *(undefined4 *)(iVar4 + 0x70 + iVar6) = auStack_908[iVar5 * 0xb + 2];
      uVar1 = auStack_908[iVar5 * 0xb + 4];
      iVar6 = iVar4 + 0x70 + iVar6;
      *(undefined4 *)(iVar6 + 4) = auStack_908[iVar5 * 0xb + 3];
      *(undefined4 *)(iVar6 + 8) = uVar1;
      iVar5 = iVar5 + 1;
      *(undefined4 *)(iVar4 + 0x6c + *in_ECX) = 0x3f800000;
    }
  }
  ExceptionList = local_10;
  return;
}

