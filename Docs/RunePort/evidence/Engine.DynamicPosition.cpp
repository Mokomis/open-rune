// Ghidra pseudocode, not buildable original source.

void FUN_103ddec0(FVector *param_1,AActor *param_2,int param_3)

{
  FVector *this;
  AActor AVar1;
  float fVar2;
  int in_ECX;
  float fVar3;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_1041e060;
  local_10 = ExceptionList;
  AVar1 = param_2[param_3 + 0x300];
  local_8 = 0;
  if (((byte)AVar1 & 0x20) == 0) {
    if ((char)AVar1 < '\0') {
      ExceptionList = &local_10;
      *(undefined4 *)(in_ECX + 0x60) = 0;
      *(undefined4 *)(in_ECX + 100) = 0;
      *(undefined4 *)(in_ECX + 0x68) = 0;
      fVar3 = FVector::Size(param_1);
      *(float *)(in_ECX + 0x6c) = fVar3;
      ExceptionList = local_10;
      return;
    }
    if (((byte)AVar1 & 2) != 0) {
      this = (FVector *)(in_ECX + 0x60);
      ExceptionList = &local_10;
      *(undefined4 *)this = *(undefined4 *)param_1;
      *(undefined4 *)(in_ECX + 100) = *(undefined4 *)(param_1 + 4);
      *(undefined4 *)(in_ECX + 0x68) = *(undefined4 *)(param_1 + 8);
      FVector::Normalize(this);
      if (*(int *)GIsEditor_exref == 0) {
        fVar3 = AActor::eventGetAccelJointMagnitude(param_2,param_3);
        *(float *)this = fVar3 * *(float *)this;
        fVar2 = *(float *)(in_ECX + 100) * fVar3;
      }
      else {
        *(float *)this = *(float *)this * 5000.0;
        fVar3 = 5000.0;
        fVar2 = *(float *)(in_ECX + 100) * 5000.0;
      }
      *(float *)(in_ECX + 100) = fVar2;
      *(float *)(in_ECX + 0x68) = fVar3 * *(float *)(in_ECX + 0x68);
      fVar3 = FVector::Size(param_1);
      *(float *)(in_ECX + 0x6c) = fVar3;
      ExceptionList = local_10;
      return;
    }
    if (((byte)AVar1 & 4) == 0) {
      return;
    }
    *(undefined4 *)(in_ECX + 0x60) = *(undefined4 *)param_1;
    *(undefined4 *)(in_ECX + 100) = *(undefined4 *)(param_1 + 4);
    *(undefined4 *)(in_ECX + 0x68) = *(undefined4 *)(param_1 + 8);
  }
  *(undefined4 *)param_1 = *(undefined4 *)(in_ECX + 0x48);
  *(undefined4 *)(param_1 + 4) = *(undefined4 *)(in_ECX + 0x4c);
  *(undefined4 *)(param_1 + 8) = *(undefined4 *)(in_ECX + 0x50);
  return;
}

