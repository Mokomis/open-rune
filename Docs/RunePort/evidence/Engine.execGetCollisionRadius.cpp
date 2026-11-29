// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall APolyobj::execGetCollisionRadius(struct FFrame &,void * const) */

void __thiscall APolyobj::execGetCollisionRadius(APolyobj *this,FFrame *param_1,void *param_2)

{
  int *piVar1;
  float fVar2;
  uint uStack_5c;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_1c;
  float fStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  undefined4 uStack_8;
  
                    /* 0x1da7  2175  ?execGetCollisionRadius@APolyobj@@QAEXAAUFFrame@@QAX@Z */
  puStack_c = &LAB_1041d4e0;
  pvStack_10 = ExceptionList;
  uStack_5c = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_5c;
  ExceptionList = &pvStack_10;
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  piVar1 = *(int **)(this + 0x154);
  uStack_8 = 0;
  if (((piVar1 == (int *)0x0) && (piVar1 = *(int **)(this + 0x13c), piVar1 == (int *)0x0)) &&
     (piVar1 = *(int **)(this + 0x268), piVar1 == (int *)0x0)) {
    piVar1 = *(int **)(*(int *)(*(int *)(this + 0x68) + 0x40) + 0x40);
  }
  (**(code **)(*piVar1 + 0x5c))(&fStack_4c,this,0);
  fStack_30 = fStack_40 - fStack_4c;
  fStack_2c = fStack_3c - fStack_48;
  fStack_28 = fStack_38 - fStack_44;
  fStack_1c = fStack_28;
  fStack_18 = fStack_2c;
  fVar2 = FVector::Size((FVector *)&fStack_30);
  *(float *)param_2 = fVar2 * 0.5;
  ExceptionList = pvStack_10;
  return;
}

