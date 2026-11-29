// Ghidra pseudocode, not buildable original source.

/* public: int __thiscall USkelModel::LineCheckJointBox(struct FCheckResult &,class AActor *,class
   FVector,class FVector,class FVector,unsigned long,class FPlane * const) */

int __thiscall
USkelModel::LineCheckJointBox
          (undefined4 param_1_00,float param_1,int param_2,float param_4,float param_5,float param_6
          ,float param_7,float param_8,float param_9,undefined4 param_10,undefined4 param_11,
          undefined4 param_12,undefined4 param_13,float *param_14)

{
  float fVar1;
  int iVar2;
  undefined4 *puVar3;
  uint uStack_5f4;
  float fStack_3c;
  int iStack_38;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x24d7  1427
                       ?LineCheckJointBox@USkelModel@@QAEHAAUFCheckResult@@PAVAActor@@VFVector@@22KQAVFPlane@@@Z
                        */
  iVar2 = (int)param_1;
  puStack_c = &LAB_1041ee40;
  pvStack_10 = ExceptionList;
  uStack_5f4 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_5f4;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  if (param_2 != 0) {
    if (((((param_8 * param_14[1] + param_7 * *param_14 + param_9 * param_14[2]) - param_14[3] <=
           0.0) && (fVar1 = (param_14[6] * param_9 + param_14[4] * param_7 + param_14[5] * param_8)
                            - param_14[7], fVar1 < 0.0 != (fVar1 == 0.0))) &&
        (fVar1 = (param_14[10] * param_9 + param_14[8] * param_7 + param_14[9] * param_8) -
                 param_14[0xb], fVar1 < 0.0 != (fVar1 == 0.0))) &&
       (((fVar1 = (param_14[0xe] * param_9 + param_7 * param_14[0xc] + param_14[0xd] * param_8) -
                  param_14[0xf], fVar1 < 0.0 != (fVar1 == 0.0) &&
         (fVar1 = (param_14[0x12] * param_9 + param_14[0x10] * param_7 + param_14[0x11] * param_8) -
                  param_14[0x13], fVar1 < 0.0 != (fVar1 == 0.0))) &&
        (fVar1 = (param_14[0x16] * param_9 + param_14[0x14] * param_7 + param_14[0x15] * param_8) -
                 param_14[0x17], fVar1 < 0.0 != (fVar1 == 0.0))))) {
      *(undefined4 *)((int)param_1 + 0x24) = 0;
      fStack_24 = param_4 - param_7;
      fStack_20 = param_5 - param_8;
      fStack_1c = param_6 - param_9;
      puStack_14 = (undefined1 *)&uStack_5f4;
      puVar3 = (undefined4 *)FVector::SafeNormal((FVector *)&fStack_24);
      *(undefined4 *)((int)param_1 + 0x14) = *puVar3;
      *(undefined4 *)((int)param_1 + 0x18) = puVar3[1];
      *(undefined4 *)((int)param_1 + 0x1c) = puVar3[2];
      *(float *)((int)param_1 + 8) = param_7;
      *(float *)((int)param_1 + 0xc) = param_8;
      *(float *)((int)param_1 + 0x10) = param_9;
      *(int *)((int)param_1 + 4) = param_2;
      *(undefined4 *)((int)param_1 + 0x20) = 0;
      ExceptionList = pvStack_10;
      return 0;
    }
    *(undefined4 *)((int)param_1 + 0x24) = 0x40000000;
    thunk_FUN_103eb230(param_1,*(undefined4 *)(*(int *)(param_2 + 0x68) + 0x98),param_2,param_4,
                       param_5,param_6,param_7,param_8,param_9,param_10,param_11,param_12,param_13);
    thunk_FUN_103edda0(param_14);
    if (iStack_38 != 0) {
      fVar1 = 0.1 / fStack_3c;
      if (fVar1 < 0.1 != (fVar1 == 0.1)) {
        fVar1 = 0.1;
      }
      param_1 = *(float *)((int)param_1 + 0x24) - fVar1;
      if (0.0 <= param_1) {
        if (1.0 <= param_1) {
          param_1 = 1.0;
        }
      }
      else {
        param_1 = 0.0;
      }
      *(float *)(iVar2 + 0x24) = param_1;
      *(float *)(iVar2 + 8) = param_1 * (param_4 - param_7) + param_7;
      *(float *)(iVar2 + 0xc) = param_8 + (param_5 - param_8) * param_1;
      *(float *)(iVar2 + 0x10) = param_1 * (param_6 - param_9) + param_9;
      if (param_1 < 1.0) {
        ExceptionList = pvStack_10;
        return 0;
      }
    }
  }
  ExceptionList = pvStack_10;
  return 1;
}

