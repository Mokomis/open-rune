// Ghidra pseudocode, not buildable original source.

/* public: int __thiscall APawn::pointReachable(class FVector,int) */

int __thiscall
APawn::pointReachable
          (APawn *this,undefined4 param_2,undefined4 param_3,undefined4 param_4,int param_5)

{
  undefined4 uVar1;
  uint *puVar2;
  uchar uVar3;
  int iVar4;
  uint uStack_48;
  int aiStack_38 [3];
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x2185  2322  ?pointReachable@APawn@@QAEHVFVector@@H@Z */
  puStack_c = &LAB_1041c800;
  pvStack_10 = ExceptionList;
  uStack_48 = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_48;
  ExceptionList = &pvStack_10;
  uStack_8 = 0;
  puVar2 = &uStack_48;
  if (*(int *)GIsEditor_exref == 0) {
    FVector::operator-((FVector *)&param_2,(FVector *)&fStack_2c);
    fStack_18 = fStack_28 * fStack_28 + fStack_2c * fStack_2c + 0.0;
    puVar2 = (uint *)puStack_14;
    if (640000.0 < fStack_18) {
      ExceptionList = pvStack_10;
      return 0;
    }
  }
  puStack_14 = (undefined1 *)puVar2;
  UModel::PointRegion(*(UModel **)(*(int *)(this + 0x68) + 0x98),aiStack_38,
                      *(undefined4 *)(this + 100),param_2,param_3,param_4);
  if (((((*(byte *)(*(int *)(this + 0x94) + 0x48c) & 2) != 0) ||
       ((*(uint *)(this + 0x408) & 0x4000) != 0)) || ((*(byte *)(aiStack_38[0] + 0x48c) & 2) == 0))
     && ((((*(byte *)(*(int *)(this + 0x424) + 0x48c) & 0x80) != 0 ||
          ((*(byte *)(aiStack_38[0] + 0x48c) & 0x80) == 0)) ||
         (*(int *)(aiStack_38[0] + 0x444) == *(int *)(this + 0x5e4))))) {
    if (param_5 == 0) {
      fStack_24 = *(float *)(this + 0x51c) + *(float *)(this + 0xe4);
      uVar3 = UModel::FastLineCheck
                        (*(UModel **)(*(int *)(this + 0x68) + 0x98),param_2,param_3,param_4,
                         *(undefined4 *)(this + 0xdc),*(undefined4 *)(this + 0xe0),fStack_24);
      if (uVar3 == '\0') {
        ExceptionList = pvStack_10;
        return 0;
      }
    }
    fStack_28 = *(float *)(this + 0xe0);
    fStack_24 = *(float *)(this + 0xe4);
    uVar1 = *(undefined4 *)(this + 0xdc);
    iVar4 = (**(code **)(**(int **)(this + 0x68) + 0x8c))(this,param_2,param_3,param_4,1,0);
    if (iVar4 != 0) {
      param_4 = *(undefined4 *)(this + 0xe4);
      param_2 = *(undefined4 *)(this + 0xdc);
      param_3 = *(undefined4 *)(this + 0xe0);
      (**(code **)(**(int **)(this + 0x68) + 0x8c))(this,uVar1,fStack_28,fStack_24,1,1);
    }
    iVar4 = Reachable(this,param_2,param_3,param_4,0x41700000,0);
    ExceptionList = pvStack_10;
    return iVar4;
  }
  ExceptionList = pvStack_10;
  return 0;
}

