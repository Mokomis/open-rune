// Ghidra pseudocode, not buildable original source.

/* public: void __thiscall APawn::physSwimming(float,int) */

void __thiscall APawn::physSwimming(APawn *this,float param_1,int param_2)

{
  FVector *this_00;
  bool bVar1;
  UClass *pUVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  float fVar8;
  float *pfVar9;
  uint uStack_b0;
  undefined4 uStack_9c;
  undefined4 uStack_98;
  undefined4 uStack_94;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  undefined1 *puStack_80;
  void *pvStack_7c;
  undefined1 *puStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 uStack_64;
  undefined4 uStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  undefined4 uStack_50;
  float fStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  
                    /* 0x2874  2317  ?physSwimming@APawn@@QAEXMH@Z */
  puStack_78 = &LAB_1041cad0;
  pvStack_7c = ExceptionList;
  uStack_b0 = DAT_1049fd00 ^ (uint)&uStack_70;
  puStack_80 = (undefined1 *)&uStack_b0;
  ExceptionList = &pvStack_7c;
  uStack_74 = 0;
  if (((*(byte *)(*(int *)(this + 0x430) + 0x48c) & 2) == 0) && (100.0 < *(float *)(this + 0x114)))
  {
    *(float *)(this + 0x114) = (1.0 - param_1) * *(float *)(this + 0x114);
  }
  *(uint *)(this + 0x208) = *(uint *)(this + 0x208) & 0xffffdfff;
  *(undefined4 *)(this + 0xf4) = *(undefined4 *)(this + 0xdc);
  *(undefined4 *)(this + 0xf8) = *(undefined4 *)(this + 0xe0);
  *(undefined4 *)(this + 0xfc) = *(undefined4 *)(this + 0xe4);
  if (((*(float *)(this + 0x118) == 0.0) && (*(float *)(this + 0x11c) == 0.0)) &&
     (*(float *)(this + 0x120) == 0.0)) {
    uVar6 = *(undefined4 *)(this + 0x118);
    uVar7 = *(undefined4 *)(this + 0x11c);
    uVar5 = *(undefined4 *)(this + 0x120);
    puStack_80 = (undefined1 *)&uStack_b0;
  }
  else {
    puVar4 = (undefined4 *)FVector::SafeNormal((FVector *)(this + 0x118));
    uVar6 = *puVar4;
    uVar7 = puVar4[1];
    uVar5 = puVar4[2];
  }
  calcVelocity(this,uVar6,uVar7,uVar5,param_1,*(undefined4 *)(this + 0x478),
               *(undefined4 *)(*(int *)(this + 0x94) + 0x424),1,0,1);
  fStack_40 = *(float *)(this + 0x114);
  for (pUVar2 = *(UClass **)(this + 0x24); pUVar2 != (UClass *)0x0;
      pUVar2 = *(UClass **)(pUVar2 + 0x28)) {
    if (pUVar2 == &APlayerPawn::PrivateStaticClass) goto LAB_103bb432;
  }
  iVar3 = *(int *)(this + 0x94);
  if (90000.0 < *(float *)(iVar3 + 0x41c) * *(float *)(iVar3 + 0x41c) +
                *(float *)(iVar3 + 0x414) * *(float *)(iVar3 + 0x414) +
                *(float *)(iVar3 + 0x418) * *(float *)(iVar3 + 0x418)) {
LAB_103bb432:
    iVar3 = *(int *)(this + 0x94);
    fStack_24 = param_1 * *(float *)(iVar3 + 0x414) * 25.0;
    fStack_20 = *(float *)(iVar3 + 0x418) * 25.0 * param_1;
    fStack_1c = *(float *)(iVar3 + 0x41c) * 25.0 * param_1;
  }
  else {
    fStack_24 = 0.0;
    fStack_20 = 0.0;
    fStack_1c = 0.0;
  }
  if ((((*(uint *)(this + 0x260) & 0x400) != 0) &&
      ((*(byte *)(*(int *)(this + 0x430) + 0x48c) & 2) == 0)) && (0.0 < *(float *)(this + 0x114))) {
    *(undefined4 *)(this + 0x114) = 0;
  }
  this_00 = (FVector *)(this + 0x10c);
  uStack_48 = 0xffffffff;
  uStack_44 = 0xffffffff;
  uStack_70 = 0;
  uStack_6c = 0;
  uStack_50 = 0;
  fStack_3c = (*(float *)(this + 0x10c) + fStack_24) * param_1;
  fStack_38 = (*(float *)(this + 0x110) + fStack_20) * param_1;
  fStack_34 = param_1 * (*(float *)(this + 0x114) + fStack_1c);
  uStack_68 = 0;
  uStack_64 = 0;
  uStack_60 = 0;
  fStack_5c = 0.0;
  fStack_58 = 0.0;
  fStack_54 = 0.0;
  fStack_4c = 1.0;
  fStack_30 = fStack_24;
  fStack_2c = fStack_20;
  fStack_28 = fStack_1c;
  fStack_14 = fStack_34;
  fStack_10 = fStack_38;
  fStack_8 = fStack_3c;
  fStack_8 = Swim(this,fStack_3c,fStack_38,fStack_34,&uStack_70);
  fStack_14 = fStack_8 * param_1;
  if (fStack_4c < 1.0) {
    fStack_24 = 0.0;
    fStack_20 = 0.0;
    fStack_1c = -1.0;
    if (0.0 < *(float *)(*(int *)(this + 0x94) + 0x410)) {
      fStack_1c = 1.0;
    }
    puVar4 = &uStack_9c;
    FVector::SafeNormal((FVector *)&fStack_3c);
    pfVar9 = &fStack_8c;
    FVector::SafeNormal(this_00);
    fStack_8 = fStack_84 * fStack_1c + fStack_8c * 0.0 + fStack_88 * 0.0;
    fStack_10 = fStack_54;
    if (fStack_54 < 0.0) {
      fStack_10 = -fStack_54;
    }
    if (((0.2 <= fStack_10) || (0.5 <= fStack_8)) || (fStack_8 <= -0.2)) {
      AActor::processHitWall((AActor *)this,fStack_5c,fStack_58,fStack_54,uStack_6c,pfVar9,puVar4);
      fStack_30 = fStack_5c;
      fStack_2c = fStack_58;
      fStack_28 = fStack_54;
      fVar8 = fStack_34 * fStack_54 + fStack_5c * fStack_3c + fStack_38 * fStack_58;
      fStack_10 = fStack_38 - fVar8 * fStack_58;
      fStack_1c = 1.0 - fStack_4c;
      fStack_24 = fStack_1c * (fStack_3c - fVar8 * fStack_5c);
      fStack_20 = fStack_10 * fStack_1c;
      fStack_1c = fStack_1c * (fStack_34 - fStack_54 * fVar8);
      fStack_c = fStack_34 * fStack_1c + fStack_38 * fStack_20 + fStack_24 * fStack_3c;
      fStack_18 = fStack_20;
      fStack_8 = fStack_1c;
      if (0.0 <= fStack_c) {
        fStack_c = Swim(this,fStack_24,fStack_20,fStack_1c,&uStack_70);
        fStack_14 = (1.0 - fStack_4c) * fStack_14 * fStack_c;
        if (fStack_4c < 1.0) {
          AActor::processHitWall((AActor *)this,fStack_5c,fStack_58,fStack_54,uStack_6c);
          AActor::TwoWallAdjust
                    ((AActor *)this,(FVector *)&uStack_9c,(FVector *)&fStack_24,
                     (FVector *)&fStack_5c,(FVector *)&fStack_30,fStack_4c);
          fStack_c = Swim(this,fStack_24,fStack_20,fStack_1c,&uStack_70);
          fStack_14 = (1.0 - fStack_4c) * fStack_14 * fStack_c;
        }
      }
    }
    else {
      if ((((byte)this[0x40c] & 2) != 0) &&
         (iVar3 = thunk_FUN_103b9640(this,0x40200000), iVar3 != 0)) {
        ExceptionList = pvStack_7c;
        return;
      }
      fStack_c = *(float *)(this + 0xe4);
      fStack_28 = 1.0 - fStack_4c;
      fStack_30 = fStack_28 * fStack_3c;
      fStack_2c = fStack_38 * fStack_28;
      fStack_28 = fStack_28 * fStack_34;
      fStack_18 = fStack_28;
      fStack_10 = fStack_2c;
      fStack_8 = fStack_30;
      stepUp(this,fStack_24,fStack_20,fStack_1c,uStack_9c,uStack_98,uStack_94,fStack_30,fStack_2c,
             fStack_28,&uStack_70);
      *(float *)(this + 0xfc) = (*(float *)(this + 0xfc) - fStack_c) + *(float *)(this + 0xe4);
    }
  }
  if (((*(uint *)(this + 0x208) & 0x2000) == 0) && (fStack_14 < param_1)) {
    bVar1 = *(float *)(this + 0x114) != fStack_40;
    if (bVar1) {
      fStack_40 = *(float *)(this + 0x114);
    }
    fStack_8c = *(float *)(this + 0xdc) - *(float *)(this + 0xf4);
    fStack_88 = *(float *)(this + 0xe0) - *(float *)(this + 0xf8);
    fStack_84 = *(float *)(this + 0xe4) - *(float *)(this + 0xfc);
    fStack_18 = fStack_84;
    fStack_c = fStack_88;
    puVar4 = (undefined4 *)FVector::operator/((FVector *)&fStack_8c,(float)&uStack_9c);
    *(undefined4 *)this_00 = *puVar4;
    *(undefined4 *)(this + 0x110) = puVar4[1];
    *(undefined4 *)(this + 0x114) = puVar4[2];
    if (bVar1) {
      *(float *)(this + 0x114) = fStack_40;
    }
  }
  if ((*(byte *)(*(int *)(this + 0x94) + 0x48c) & 2) == 0) {
    if (this[0x30] == (APawn)0x3) {
      AActor::setPhysics((AActor *)this,'\x02',(AActor *)0x0);
    }
    if ((*(float *)(this + 0x114) < 160.0) && (0.0 < *(float *)(this + 0x114))) {
      fVar8 = FVector::Size2D(this_00);
      *(float *)(this + 0x114) = fVar8 * 0.4 + 40.0;
    }
  }
  if (0.01 < fStack_14) {
    if (this[0x30] == (APawn)0x2) {
      AActor::physFalling((AActor *)this,fStack_14,param_2 + 1);
    }
    else if (this[0x30] == (APawn)0x4) {
      physFlying(this,fStack_14,param_2 + 1);
    }
  }
  ExceptionList = pvStack_7c;
  return;
}

