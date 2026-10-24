// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall USkelModel::DecodeFrame(struct FSkelAnimSeq &,int,struct JointState *) */

void __thiscall
USkelModel::DecodeFrame(USkelModel *this,FSkelAnimSeq *param_1,int param_2,JointState *param_3)

{
  byte bVar1;
  short sVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  JointState *pJVar6;
  int iVar7;
  int iVar8;
  
                    /* 0x2824  943  ?DecodeFrame@USkelModel@@QAEXAAUFSkelAnimSeq@@HPAUJointState@@@Z
                        */
  pbVar4 = *(byte **)(param_1 + 0x20);
  if ((DAT_105d9da4 & 1) == 0) {
    DAT_105d9d94 = 0.0;
    DAT_105d9da4 = DAT_105d9da4 | 1;
    DAT_105d9d98 = 0.0;
    DAT_105d9d9c = 0.0;
  }
  if ((DAT_105d9da4 & 2) == 0) {
    DAT_105d9da4 = DAT_105d9da4 | 2;
    DAT_105d9d84 = 0.0;
    DAT_105d9d88 = 0.0;
    DAT_105d9d8c = 0.0;
  }
  if ((DAT_105d9da4 & 4) == 0) {
    DAT_105d9da4 = DAT_105d9da4 | 4;
    DAT_105d9d6c = 1.0;
    DAT_105d9d70 = 1.0;
    DAT_105d9d78 = 0.0;
    DAT_105d9d74 = 1.0;
    DAT_105d9d7c = (float)((uint)DAT_105d9d7c & 0xffffff00);
  }
  iVar8 = 0;
  if (0 < *(int *)(param_1 + 0xc)) {
    do {
      iVar7 = 0;
      if (0 < *(int *)(this + 0x58)) {
        pJVar6 = param_3 + 0x18;
        pbVar3 = pbVar4;
        do {
          bVar1 = *pbVar3;
          pbVar4 = pbVar3 + 1;
          if (iVar8 == param_2) {
            *(float *)(pJVar6 + -0x18) = DAT_105d9d94;
            *(float *)(pJVar6 + -0x14) = DAT_105d9d98;
            *(float *)(pJVar6 + -0x10) = DAT_105d9d9c;
            *(float *)(pJVar6 + -0xc) = DAT_105d9d84;
            *(float *)(pJVar6 + -8) = DAT_105d9d88;
            *(float *)(pJVar6 + -4) = DAT_105d9d8c;
            *(float *)pJVar6 = DAT_105d9d6c;
            *(float *)(pJVar6 + 4) = DAT_105d9d70;
            *(float *)(pJVar6 + 8) = DAT_105d9d74;
            *(float *)(pJVar6 + 0xc) = DAT_105d9d78;
            *(float *)(pJVar6 + 0x10) = DAT_105d9d7c;
            pbVar5 = pbVar4;
            if ((bVar1 & 1) != 0) {
              pbVar5 = pbVar3 + 3;
              *(float *)(pJVar6 + -0x18) = (float)(int)*(short *)pbVar4 * 0.00390625;
            }
            if ((bVar1 & 2) != 0) {
              sVar2 = *(short *)pbVar5;
              pbVar5 = pbVar5 + 2;
              *(float *)(pJVar6 + -0x14) = (float)(int)sVar2 * 0.00390625;
            }
            if ((bVar1 & 4) != 0) {
              sVar2 = *(short *)pbVar5;
              pbVar5 = pbVar5 + 2;
              *(float *)(pJVar6 + -0x10) = (float)(int)sVar2 * 0.00390625;
            }
            pbVar4 = pbVar5;
            if ((bVar1 & 8) != 0) {
              pbVar4 = pbVar5 + 4;
              *(float *)pJVar6 = (float)(int)*(short *)pbVar5 * 0.00390625;
              *(float *)(pJVar6 + 8) = (float)(int)*(short *)(pbVar5 + 2) * 0.00390625;
            }
            if ((bVar1 & 0x10) != 0) {
              sVar2 = *(short *)pbVar4;
              pbVar4 = pbVar4 + 2;
              *(float *)(pJVar6 + 4) = (float)(int)sVar2 * 0.00390625;
            }
            if ((bVar1 & 0x20) != 0) {
              *(int *)(pJVar6 + -0xc) = (int)*(short *)pbVar4;
              pbVar4 = pbVar4 + 2;
            }
            if ((bVar1 & 0x40) != 0) {
              *(int *)(pJVar6 + -8) = (int)*(short *)pbVar4;
              pbVar4 = pbVar4 + 2;
            }
            if ((char)bVar1 < '\0') {
              *(int *)(pJVar6 + -4) = (int)*(short *)pbVar4;
LAB_103deae5:
              pbVar4 = pbVar4 + 2;
            }
          }
          else {
            if ((bVar1 & 1) != 0) {
              pbVar4 = pbVar3 + 3;
            }
            if ((bVar1 & 2) != 0) {
              pbVar4 = pbVar4 + 2;
            }
            if ((bVar1 & 4) != 0) {
              pbVar4 = pbVar4 + 2;
            }
            if ((bVar1 & 8) != 0) {
              pbVar4 = pbVar4 + 4;
            }
            if ((bVar1 & 0x10) != 0) {
              pbVar4 = pbVar4 + 2;
            }
            if ((bVar1 & 0x20) != 0) {
              pbVar4 = pbVar4 + 2;
            }
            if ((bVar1 & 0x40) != 0) {
              pbVar4 = pbVar4 + 2;
            }
            if ((char)bVar1 < '\0') goto LAB_103deae5;
          }
          iVar7 = iVar7 + 1;
          pJVar6 = pJVar6 + 0x2c;
          pbVar3 = pbVar4;
        } while (iVar7 < *(int *)(this + 0x58));
      }
      iVar8 = iVar8 + 1;
    } while (iVar8 < *(int *)(param_1 + 0xc));
  }
  return;
}

