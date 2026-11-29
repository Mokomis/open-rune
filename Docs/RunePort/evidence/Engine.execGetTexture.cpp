// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall APolyobj::execGetTexture(struct FFrame &,void * const) */

void __thiscall APolyobj::execGetTexture(APolyobj *this,FFrame *param_1,void *param_2)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uStack_3c;
  int iStack_2c;
  int iStack_28;
  undefined4 uStack_24;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  void *pvStack_10;
  undefined1 *puStack_c;
  uint uStack_8;
  
                    /* 0x122b  2194  ?execGetTexture@APolyobj@@QAEXAAUFFrame@@QAX@Z */
  puStack_c = &LAB_1041d908;
  pvStack_10 = ExceptionList;
  uStack_3c = DAT_1049fd00 ^ (uint)&stack0xfffffffc;
  puStack_14 = (undefined1 *)&uStack_3c;
  ExceptionList = &pvStack_10;
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  iVar5 = *(int *)(this + 0x68);
  iVar3 = *(int *)(this + 0x154);
  uStack_18 = 0;
  iStack_2c = 0;
  uStack_8 = 1;
  for (iVar1 = 0; iVar1 < 0; iVar1 = iVar1 + 1) {
  }
  iStack_28 = 0;
  uStack_24 = 0;
  FArray::Realloc((FArray *)&iStack_2c,4);
  FArray::Add((FArray *)&iStack_2c,*(int *)(iVar3 + 0x5c),4);
  iVar1 = 0;
LAB_103d88e0:
  do {
    if (*(int *)(iVar3 + 0x5c) <= iVar1) {
      iVar5 = 0;
      for (iVar3 = 0; iVar3 < iStack_28; iVar3 = iVar3 + 1) {
        iVar4 = 0;
        for (iVar1 = 0; iVar1 < iStack_28; iVar1 = iVar1 + 1) {
          if (*(int *)(iStack_2c + iVar3 * 4) == *(int *)(iStack_2c + iVar1 * 4)) {
            iVar4 = iVar4 + 1;
          }
        }
        if (iVar5 < iVar4) {
          uStack_18 = *(undefined4 *)(iStack_2c + iVar3 * 4);
          iVar5 = iVar4;
        }
      }
      *(undefined4 *)param_2 = uStack_18;
      uStack_8 = uStack_8 & 0xffffff00;
      thunk_FUN_10338de0();
      ExceptionList = pvStack_10;
      return;
    }
    piVar2 = (int *)(*(int *)(*(int *)(iVar3 + 0x58) + iVar1 * 0x44 + 0x1c) * 0x40 +
                    *(int *)(*(int *)(iVar5 + 0x98) + 0x98));
    if ((*(byte *)(piVar2 + 1) & 1) == 0) {
      piVar2 = (int *)*piVar2;
      if (piVar2 == (int *)0x0) {
        piVar2 = (int *)0x0;
      }
      else {
        (**(code **)(*piVar2 + 0x78))(*(undefined8 *)(iVar5 + 0xdc));
        if (piVar2[0x24] != 0) {
          *(int *)(iStack_2c + iVar1 * 4) = piVar2[0x24];
          iVar1 = iVar1 + 1;
          goto LAB_103d88e0;
        }
      }
      *(int **)(iStack_2c + iVar1 * 4) = piVar2;
    }
    iVar1 = iVar1 + 1;
  } while( true );
}

