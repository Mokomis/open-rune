// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall AActor::execTraceTexture(struct FFrame &,void * const) */

void __thiscall AActor::execTraceTexture(AActor *this,FFrame *param_1,void *param_2)

{
  int iVar1;
  UClass *pUVar2;
  int iVar3;
  undefined4 *puVar4;
  int unaff_EBP;
  FVector *this_00;
  undefined4 uStack_a8;
  undefined4 uStack_a4;
  undefined4 uStack_a0;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  int iStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  undefined4 uStack_5c;
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined1 auStack_3c [12];
  undefined1 auStack_30 [12];
  undefined4 *puStack_24;
  undefined4 *puStack_1c;
  FVector aFStack_c [12];
  
                    /* 0x568c  2269  ?execTraceTexture@AActor@@QAEXAAUFFrame@@QAX@Z */
  uStack_a0 = 0x103d6444;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),auStack_3c);
  uStack_a0 = 0x103d6455;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),auStack_30);
  uStack_70 = 0;
  *(undefined4 *)GPropAddr_exref = 0;
  uStack_a0 = 0x103d6474;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),&uStack_70);
  *(undefined4 *)GPropAddr_exref = 0;
  uStack_a0 = 0x103d64a3;
  FFrame::Step(param_1,*(UObject **)(param_1 + 8),aFStack_c);
  if (*(int *)GPropAddr_exref == 0) {
    this_00 = aFStack_c;
  }
  else {
    this_00 = *(FVector **)GPropAddr_exref;
  }
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  uStack_64 = 0;
  uStack_60 = 0;
  uStack_5c = 0;
  uStack_58 = 0;
  uStack_54 = 0;
  uStack_44 = 0xffffffff;
  uStack_50 = 0;
  uStack_40 = 0xffffffff;
  uStack_48 = 0x3f800000;
  uStack_a8 = 4;
  uStack_6c = 0;
  iStack_68 = 0;
  uStack_4c = 0;
  uStack_a4 = 0;
  uStack_a0 = 0;
  puVar5 = (undefined4 *)0x0;
  (**(code **)(**(int **)(this + 0x68) + 0xc0))(&uStack_6c,0,auStack_3c,auStack_30);
  uStack_a8 = 0;
  iVar1 = *(int *)(*(int *)(this + 0x68) + 0x98);
  uStack_a4 = 0;
  uStack_a0 = 0;
  *(undefined4 *)this_00 = 0;
  *(undefined4 *)(this_00 + 4) = 0;
  *(undefined4 *)(this_00 + 8) = 0;
  *puVar5 = 0;
  if (unaff_EBP == 0) {
    *puStack_1c = 0;
    return;
  }
  pUVar2 = *(UClass **)(unaff_EBP + 0x24);
  if (pUVar2 == (UClass *)0x0) {
    *puStack_1c = 0;
    return;
  }
  while (pUVar2 != &ALevelInfo::PrivateStaticClass) {
    pUVar2 = *(UClass **)(pUVar2 + 0x28);
    if (pUVar2 == (UClass *)0x0) {
      *puStack_1c = 0;
      return;
    }
  }
  iVar3 = *(int *)(*(int *)(iVar1 + 0x58) + 0x1c + iStack_68 * 0x44) * 0x40 + *(int *)(iVar1 + 0x98)
  ;
  thunk_FUN_1034ca80(&uStack_a8,&uStack_54,&uStack_60,
                     *(int *)(iVar1 + 0x88) + *(int *)(iVar3 + 8) * 0xc,
                     *(int *)(iVar1 + 0x78) + *(int *)(iVar3 + 0xc) * 0xc);
  iVar3 = thunk_FUN_103d5860(iVar1,iStack_68,uStack_a8,uStack_a4,uStack_a0,0);
  if (iVar3 == -1) {
    *puStack_1c = 0;
    return;
  }
  puVar4 = (undefined4 *)(iVar3 * 0x40 + *(int *)(iVar1 + 0x98));
  uVar6 = *puVar4;
  *puVar5 = puVar4[1];
  if ((puVar4[1] & 0x200) != 0) {
    FVector::operator*((FVector *)(*(int *)(iVar1 + 0x78) + puVar4[4] * 0xc),(float)&uStack_48);
    FVector::operator+=(this_00,(FVector *)&uStack_40);
  }
  if ((puVar4[1] & 0x400) != 0) {
    FVector::operator*((FVector *)(*(int *)(iVar1 + 0x78) + puVar4[5] * 0xc),(float)auStack_3c);
    FVector::operator+=(this_00,(FVector *)&uStack_4c);
    *puStack_24 = uStack_a0;
    return;
  }
  *puStack_1c = uVar6;
  return;
}

