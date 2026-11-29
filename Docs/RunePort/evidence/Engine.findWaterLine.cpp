// Ghidra pseudocode, not buildable original source.

/* private: void __thiscall APawn::findWaterLine(class FVector,class FVector &) */

void __thiscall
APawn::findWaterLine(APawn *this,float param_2,float param_3,float param_4,float *param_5)

{
  float fVar1;
  float fVar2;
  uint uStack_50;
  int aiStack_40 [3];
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_20;
  float fStack_1c;
  APawn *pAStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x56af  2295  ?findWaterLine@APawn@@AAEXVFVector@@AAV2@@Z */
  puStack_c = &LAB_1041c8f0;
  pvStack_10 = ExceptionList;
  uStack_50 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_50;
  uStack_8 = 0;
  if (1.0 <= (param_5[2] - param_4) * (param_5[2] - param_4) +
             (*param_5 - param_2) * (*param_5 - param_2) +
             (param_5[1] - param_3) * (param_5[1] - param_3)) {
    fVar1 = (*param_5 + param_2) * 0.5;
    fVar2 = (param_3 + param_5[1]) * 0.5;
    fStack_2c = (param_4 + param_5[2]) * 0.5;
    ExceptionList = &pvStack_10;
    fStack_34 = fVar1;
    fStack_30 = fVar2;
    fStack_20 = fVar2;
    fStack_1c = fStack_2c;
    pAStack_18 = this;
    UModel::PointRegion(*(UModel **)(*(int *)(this + 0x68) + 0x98),aiStack_40,
                        *(undefined4 *)(this + 100),fVar1,fVar2,fStack_2c);
    if (((*(uint *)(*(int *)(pAStack_18 + 0x94) + 0x48c) ^ *(uint *)(aiStack_40[0] + 0x48c)) & 2) ==
        0) {
      *param_5 = fVar1;
      param_5[1] = fVar2;
      param_5[2] = fStack_2c;
    }
    else {
      param_4 = fStack_2c;
      param_2 = fVar1;
      param_3 = fVar2;
    }
    findWaterLine(pAStack_18,param_2,param_3,param_4,param_5);
    ExceptionList = pvStack_10;
    return;
  }
  return;
}

