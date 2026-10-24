// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall APawn::execFindWaterLine(struct FFrame &,void * const) */

void __thiscall APawn::execFindWaterLine(APawn *this,FFrame *param_1,void *param_2)

{
  undefined4 unaff_EDI;
  undefined4 *puVar1;
  undefined4 uStack_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 *puStack_8;
  undefined4 uStack_4;
  
                    /* 0x55f1  2167  ?execFindWaterLine@APawn@@QAEXAAUFFrame@@QAX@Z */
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_c);
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_18);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  uStack_24 = uStack_18;
  puVar1 = &uStack_24;
  uStack_20 = uStack_14;
  uStack_1c = uStack_10;
  findWaterLine(this,uStack_c,puStack_8);
  *puStack_8 = uStack_4;
  puStack_8[1] = puVar1;
  puStack_8[2] = unaff_EDI;
  return;
}

