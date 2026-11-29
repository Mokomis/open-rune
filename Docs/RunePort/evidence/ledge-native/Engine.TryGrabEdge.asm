0x103b9640: SUB ESP, 0xf0
0x103b9646: PUSH EBX
0x103b9647: PUSH EBP
0x103b9648: PUSH ESI
0x103b9649: PUSH EDI
0x103b964a: FLDZ
0x103b964c: MOV EBX, dword ptr [ESP + 0x104]
0x103b9653: FST float ptr [ESP + 0x6c]
0x103b9657: MOV EAX, dword ptr [EBX + 0xdc]
0x103b965d: FST float ptr [ESP + 0x70]
0x103b9661: MOV ECX, dword ptr [EBX + 0xe0]
0x103b9667: FST float ptr [ESP + 0x74]
0x103b966b: MOV EDX, dword ptr [EBX + 0xe4]
0x103b9671: FST float ptr [ESP + 0x78]
0x103b9675: FST float ptr [ESP + 0x7c]
0x103b9679: LEA EBP, [EBX + 0xdc]
0x103b967f: FSTP float ptr [ESP + 0x80]
0x103b9686: FLD1
0x103b9688: MOV dword ptr [ESP + 0x94], EAX
0x103b968f: XOR EAX, EAX
0x103b9691: FSTP float ptr [ESP + 0x88]
0x103b9698: FLD float ptr [EBX + 0x1f0]
0x103b969e: MOV dword ptr [ESP + 0x64], EAX
0x103b96a2: MOV dword ptr [ESP + 0x68], EAX
0x103b96a6: FSTP float ptr [ESP + 0x54]
0x103b96aa: FLD float ptr [EBX + 0x1f0]
0x103b96b0: MOV dword ptr [ESP + 0x84], EAX
0x103b96b7: OR EAX, 0xffffffff
0x103b96ba: FSTP float ptr [ESP + 0x58]
0x103b96be: FLD float ptr [EBX + 0x1f4]
0x103b96c4: MOV dword ptr [ESP + 0x98], ECX
0x103b96cb: MOV dword ptr [ESP + 0x8c], EAX
0x103b96d2: FSTP float ptr [ESP + 0x5c]
0x103b96d6: MOV dword ptr [ESP + 0x90], EAX
0x103b96dd: MOV EAX, dword ptr [EBX + 0x408]
0x103b96e3: MOV ECX, EAX
0x103b96e5: SHR ECX, 0x7
0x103b96e8: AND ECX, 0x1
0x103b96eb: OR EAX, 0x80
0x103b96f0: MOV dword ptr [EBX + 0x408], EAX
0x103b96f6: MOV ESI, dword ptr [0x105e6464]
0x103b96fc: MOV dword ptr [ESP + 0x60], ECX
0x103b9700: ADD ESI, 0x18
0x103b9703: MOV ECX, 0xc
0x103b9708: LEA EDI, [ESP + 0xd0]
0x103b970f: LEA EAX, [EBX + 0xe8]
0x103b9715: MOVSD.REP ES:EDI, ESI
0x103b9717: PUSH EAX
0x103b9718: LEA ECX, [ESP + 0xd4]
0x103b971f: MOV dword ptr [ESP + 0xa0], EDX
0x103b9726: CALL dword ptr [0x105e6460]
0x103b972c: MOV ESI, EAX
0x103b972e: FLD float ptr [0x10432fc4]
0x103b9734: MOV ECX, 0xc
0x103b9739: LEA EDI, [ESP + 0xa0]
0x103b9740: MOVSD.REP ES:EDI, ESI
0x103b9742: MOV EAX, dword ptr [ESP + 0xac]
0x103b9749: MOV ECX, dword ptr [ESP + 0xb0]
0x103b9750: MOV EDX, dword ptr [ESP + 0xb4]
0x103b9757: PUSH EBP
0x103b9758: MOV dword ptr [ESP + 0x18], EAX
0x103b975c: LEA EAX, [ESP + 0x30]
0x103b9760: PUSH EAX
0x103b9761: PUSH ECX
0x103b9762: MOV dword ptr [ESP + 0x24], ECX
0x103b9766: LEA ECX, [ESP + 0x54]
0x103b976a: FSTP float ptr [ESP]
0x103b976d: PUSH ECX
0x103b976e: LEA ECX, [ESP + 0x24]
0x103b9772: MOV dword ptr [ESP + 0x2c], EDX
0x103b9776: CALL dword ptr [0x105e6504]
0x103b977c: MOV ECX, EAX
0x103b977e: CALL dword ptr [0x105e662c]
0x103b9784: MOV EDX, dword ptr [EAX]
0x103b9786: MOV dword ptr [ESP + 0x20], EDX
0x103b978a: MOV ECX, dword ptr [EAX + 0x4]
0x103b978d: MOV dword ptr [ESP + 0x24], ECX
0x103b9791: MOV EDX, dword ptr [EAX + 0x8]
0x103b9794: MOV EAX, dword ptr [EBX + 0x68]
0x103b9797: MOV dword ptr [ESP + 0x28], EDX
0x103b979b: MOV EDX, dword ptr [EAX]
0x103b979d: PUSH 0x0
0x103b979f: MOV ESI, dword ptr [ESP + 0x58]
0x103b97a3: MOV EDI, dword ptr [ESP + 0x5c]
0x103b97a7: MOV ECX, dword ptr [ESP + 0x60]
0x103b97ab: MOV EDX, dword ptr [EDX + 0xc0]
0x103b97b1: SUB ESP, 0xc
0x103b97b4: MOV EAX, ESP
0x103b97b6: MOV dword ptr [EAX], ESI
0x103b97b8: PUSH 0x6
0x103b97ba: MOV dword ptr [EAX + 0x4], EDI
0x103b97bd: MOV dword ptr [EAX + 0x8], ECX
0x103b97c0: PUSH EBP
0x103b97c1: LEA EAX, [ESP + 0x38]
0x103b97c5: PUSH EAX
0x103b97c6: PUSH EBX
0x103b97c7: LEA ECX, [ESP + 0x84]
0x103b97ce: PUSH ECX
0x103b97cf: MOV ECX, dword ptr [EBX + 0x68]
0x103b97d2: CALL EDX
0x103b97d4: FLD1
0x103b97d6: FCOMP float ptr [ESP + 0x88]
0x103b97dd: FNSTSW AX
0x103b97df: TEST AH, 0x41
0x103b97e2: JNP 0x103b9c0d
0x103b97e8: FLDZ
0x103b97ea: FLD float ptr [ESP + 0x80]
0x103b97f1: FCOM
0x103b97f3: FNSTSW AX
0x103b97f5: FSTP ST1
0x103b97f7: TEST AH, 0x1
0x103b97fa: JZ 0x103b97fe
0x103b97fc: FCHS
0x103b97fe: FSTP float ptr [ESP + 0x10]
0x103b9802: FLD float ptr [ESP + 0x10]
0x103b9806: FCOMP double ptr [0x104369e8]
0x103b980c: FNSTSW AX
0x103b980e: TEST AH, 0x5
0x103b9811: JP 0x103b9c0d
0x103b9817: FLD float ptr [0x10430bb0]
0x103b981d: PUSH ECX
0x103b981e: LEA EAX, [ESP + 0x18]
0x103b9822: FSTP float ptr [ESP]
0x103b9825: PUSH EAX
0x103b9826: LEA ECX, [ESP + 0x80]
0x103b982d: CALL dword ptr [0x105e6504]
0x103b9833: FLDZ
0x103b9835: MOV ECX, dword ptr [EAX]
0x103b9837: MOV dword ptr [ESP + 0x48], ECX
0x103b983b: MOV EDX, dword ptr [EAX + 0x4]
0x103b983e: MOV dword ptr [ESP + 0x4c], EDX
0x103b9842: MOV EAX, dword ptr [EAX + 0x8]
0x103b9845: MOV dword ptr [ESP + 0x50], EAX
0x103b9849: FSTP float ptr [ESP + 0x50]
0x103b984d: FLD float ptr [EBX + 0x1f0]
0x103b9853: PUSH ECX
0x103b9854: FMUL double ptr [0x104400a8]
0x103b985a: LEA ECX, [ESP + 0x18]
0x103b985e: LEA EDX, [ESP + 0x30]
0x103b9862: FSTP float ptr [ESP + 0x14]
0x103b9866: FLD float ptr [ESP + 0x14]
0x103b986a: FSTP float ptr [ESP]
0x103b986d: PUSH ECX
0x103b986e: PUSH EDX
0x103b986f: LEA ECX, [ESP + 0x54]
0x103b9873: CALL dword ptr [0x105e6470]
0x103b9879: MOV ECX, EAX
0x103b987b: CALL dword ptr [0x105e6504]
0x103b9881: FLDZ
0x103b9883: MOV ECX, dword ptr [EAX]
0x103b9885: MOV dword ptr [ESP + 0x48], ECX
0x103b9889: MOV EDX, dword ptr [EAX + 0x4]
0x103b988c: MOV ECX, dword ptr [ESP + 0x6c]
0x103b9890: MOV dword ptr [ESP + 0x4c], EDX
0x103b9894: MOV EAX, dword ptr [EAX + 0x8]
0x103b9897: FST float ptr [ESP + 0x14]
0x103b989b: MOV EDX, dword ptr [ESP + 0x70]
0x103b989f: FSTP float ptr [ESP + 0x18]
0x103b98a3: FLD float ptr [EBX + 0x1f4]
0x103b98a9: MOV dword ptr [ESP + 0x38], ECX
0x103b98ad: LEA ECX, [ESP + 0x14]
0x103b98b1: FADD ST0, ST0
0x103b98b3: MOV dword ptr [ESP + 0x3c], EDX
0x103b98b7: PUSH ECX
0x103b98b8: MOV dword ptr [ESP + 0x54], EAX
0x103b98bc: FSTP float ptr [ESP + 0x20]
0x103b98c0: MOV EAX, dword ptr [ESP + 0x78]
0x103b98c4: LEA EDX, [ESP + 0x30]
0x103b98c8: PUSH EDX
0x103b98c9: MOV ECX, EBP
0x103b98cb: MOV dword ptr [ESP + 0x48], EAX
0x103b98cf: CALL dword ptr [0x105e662c]
0x103b98d5: MOV ECX, dword ptr [EAX]
0x103b98d7: MOV dword ptr [ESP + 0x20], ECX
0x103b98db: MOV EDX, dword ptr [EAX + 0x4]
0x103b98de: MOV ECX, dword ptr [ESP + 0x5c]
0x103b98e2: MOV dword ptr [ESP + 0x24], EDX
0x103b98e6: MOV EAX, dword ptr [EAX + 0x8]
0x103b98e9: PUSH 0x0
0x103b98eb: MOV dword ptr [ESP + 0x2c], EAX
0x103b98ef: MOV EAX, dword ptr [EBX + 0x68]
0x103b98f2: MOV EDX, dword ptr [EAX]
0x103b98f4: MOV EDX, dword ptr [EDX + 0xc0]
0x103b98fa: SUB ESP, 0xc
0x103b98fd: MOV EAX, ESP
0x103b98ff: MOV dword ptr [EAX], ESI
0x103b9901: MOV dword ptr [EAX + 0x4], EDI
0x103b9904: MOV dword ptr [EAX + 0x8], ECX
0x103b9907: PUSH 0x6
0x103b9909: LEA EAX, [ESP + 0x4c]
0x103b990d: PUSH EAX
0x103b990e: LEA ECX, [ESP + 0x38]
0x103b9912: PUSH ECX
0x103b9913: MOV ECX, dword ptr [EBX + 0x68]
0x103b9916: PUSH EBX
0x103b9917: LEA EAX, [ESP + 0x84]
0x103b991e: PUSH EAX
0x103b991f: CALL EDX
0x103b9921: MOV EAX, dword ptr [ESP + 0x20]
0x103b9925: MOV dword ptr [ESP + 0x38], EAX
0x103b9929: MOV ECX, dword ptr [ESP + 0x24]
0x103b992d: MOV EDX, dword ptr [ESP + 0x28]
0x103b9931: MOV dword ptr [ESP + 0x3c], ECX
0x103b9935: LEA EAX, [ESP + 0x48]
0x103b9939: PUSH EAX
0x103b993a: LEA ECX, [ESP + 0x18]
0x103b993e: PUSH ECX
0x103b993f: LEA ECX, [ESP + 0x28]
0x103b9943: MOV dword ptr [ESP + 0x48], EDX
0x103b9947: CALL dword ptr [0x105e645c]
0x103b994d: MOV EAX, dword ptr [EBX + 0x68]
0x103b9950: MOV EDX, dword ptr [EAX]
0x103b9952: MOV ECX, dword ptr [ESP + 0x5c]
0x103b9956: MOV EDX, dword ptr [EDX + 0xc0]
0x103b995c: PUSH 0x0
0x103b995e: SUB ESP, 0xc
0x103b9961: MOV EAX, ESP
0x103b9963: MOV dword ptr [EAX], ESI
0x103b9965: MOV dword ptr [EAX + 0x4], EDI
0x103b9968: MOV dword ptr [EAX + 0x8], ECX
0x103b996b: PUSH 0x6
0x103b996d: LEA EAX, [ESP + 0x4c]
0x103b9971: PUSH EAX
0x103b9972: LEA ECX, [ESP + 0x38]
0x103b9976: PUSH ECX
0x103b9977: MOV ECX, dword ptr [EBX + 0x68]
0x103b997a: PUSH EBX
0x103b997b: LEA EAX, [ESP + 0x84]
0x103b9982: PUSH EAX
0x103b9983: CALL EDX
0x103b9985: TEST EAX, EAX
0x103b9987: JZ 0x103b9c0d
0x103b998d: FLDZ
0x103b998f: MOV EAX, dword ptr [ESP + 0x20]
0x103b9993: MOV ECX, dword ptr [ESP + 0x24]
0x103b9997: FST float ptr [ESP + 0x14]
0x103b999b: MOV EDX, dword ptr [ESP + 0x28]
0x103b999f: FSTP float ptr [ESP + 0x18]
0x103b99a3: FLD float ptr [EBX + 0x1f4]
0x103b99a9: MOV dword ptr [ESP + 0x38], EAX
0x103b99ad: FMUL float ptr [ESP + 0x108]
0x103b99b4: MOV dword ptr [ESP + 0x3c], ECX
0x103b99b8: LEA EAX, [ESP + 0x14]
0x103b99bc: PUSH EAX
0x103b99bd: LEA ECX, [ESP + 0x30]
0x103b99c1: PUSH ECX
0x103b99c2: FSTP float ptr [ESP + 0x24]
0x103b99c6: LEA ECX, [ESP + 0x28]
0x103b99ca: MOV dword ptr [ESP + 0x48], EDX
0x103b99ce: CALL dword ptr [0x105e646c]
0x103b99d4: FLDZ
0x103b99d6: MOV EAX, dword ptr [EBX + 0x68]
0x103b99d9: FST float ptr [ESP + 0x2c]
0x103b99dd: MOV EDX, dword ptr [EAX]
0x103b99df: FST float ptr [ESP + 0x30]
0x103b99e3: MOV ECX, dword ptr [ESP + 0x2c]
0x103b99e7: FSTP float ptr [ESP + 0x34]
0x103b99eb: MOV EDX, dword ptr [EDX + 0xc0]
0x103b99f1: PUSH 0x0
0x103b99f3: SUB ESP, 0xc
0x103b99f6: MOV EAX, ESP
0x103b99f8: MOV dword ptr [EAX], ECX
0x103b99fa: MOV ECX, dword ptr [ESP + 0x40]
0x103b99fe: MOV dword ptr [EAX + 0x4], ECX
0x103b9a01: MOV ECX, dword ptr [ESP + 0x44]
0x103b9a05: MOV dword ptr [EAX + 0x8], ECX
0x103b9a08: PUSH 0x6
0x103b9a0a: LEA EAX, [ESP + 0x4c]
0x103b9a0e: PUSH EAX
0x103b9a0f: LEA ECX, [ESP + 0x38]
0x103b9a13: PUSH ECX
0x103b9a14: MOV ECX, dword ptr [EBX + 0x68]
0x103b9a17: PUSH EBX
0x103b9a18: LEA EAX, [ESP + 0x84]
0x103b9a1f: PUSH EAX
0x103b9a20: CALL EDX
0x103b9a22: TEST EAX, EAX
0x103b9a24: JNZ 0x103b9c0d
0x103b9a2a: FLD1
0x103b9a2c: PUSH EAX
0x103b9a2d: PUSH ECX
0x103b9a2e: FSTP float ptr [ESP]
0x103b9a31: LEA ECX, [ESP + 0xa8]
0x103b9a38: CALL 0x10305592
0x103b9a3d: MOV EAX, dword ptr [EBX + 0x68]
0x103b9a40: MOV EDX, dword ptr [EAX]
0x103b9a42: MOV ECX, dword ptr [ESP + 0x5c]
0x103b9a46: MOV EDX, dword ptr [EDX + 0xc0]
0x103b9a4c: PUSH 0x0
0x103b9a4e: SUB ESP, 0xc
0x103b9a51: MOV EAX, ESP
0x103b9a53: MOV dword ptr [EAX], ESI
0x103b9a55: MOV dword ptr [EAX + 0x4], EDI
0x103b9a58: MOV dword ptr [EAX + 0x8], ECX
0x103b9a5b: PUSH 0x6
0x103b9a5d: LEA EAX, [ESP + 0x4c]
0x103b9a61: PUSH EAX
0x103b9a62: LEA ECX, [ESP + 0x38]
0x103b9a66: PUSH ECX
0x103b9a67: MOV ECX, dword ptr [EBX + 0x68]
0x103b9a6a: PUSH EBX
0x103b9a6b: LEA EAX, [ESP + 0xc0]
0x103b9a72: PUSH EAX
0x103b9a73: CALL EDX
0x103b9a75: FLD float ptr [ESP + 0xbc]
0x103b9a7c: FCOMP double ptr [0x10441e40]
0x103b9a82: FNSTSW AX
0x103b9a84: TEST AH, 0x1
0x103b9a87: JNZ 0x103b9c0d
0x103b9a8d: MOV EAX, dword ptr [EBX + 0x68]
0x103b9a90: MOV EDX, dword ptr [EAX]
0x103b9a92: MOV ECX, dword ptr [EBX + 0xe8]
0x103b9a98: MOV EDX, dword ptr [EDX + 0xb8]
0x103b9a9e: PUSH 0x0
0x103b9aa0: SUB ESP, 0xc
0x103b9aa3: MOV EAX, ESP
0x103b9aa5: MOV dword ptr [EAX], ECX
0x103b9aa7: MOV ECX, dword ptr [EBX + 0xec]
0x103b9aad: MOV dword ptr [EAX + 0x4], ECX
0x103b9ab0: MOV ECX, dword ptr [EBX + 0xf0]
0x103b9ab6: MOV dword ptr [EAX + 0x8], ECX
0x103b9ab9: MOV ECX, dword ptr [ESP + 0x48]
0x103b9abd: SUB ESP, 0xc
0x103b9ac0: MOV EAX, ESP
0x103b9ac2: MOV dword ptr [EAX], ECX
0x103b9ac4: MOV ECX, dword ptr [ESP + 0x58]
0x103b9ac8: MOV dword ptr [EAX + 0x4], ECX
0x103b9acb: MOV ECX, dword ptr [ESP + 0x5c]
0x103b9acf: MOV dword ptr [EAX + 0x8], ECX
0x103b9ad2: MOV ECX, dword ptr [EBX + 0x68]
0x103b9ad5: PUSH EBX
0x103b9ad6: CALL EDX
0x103b9ad8: TEST EAX, EAX
0x103b9ada: JNZ 0x103b9c0d
0x103b9ae0: FLD float ptr [ESP + 0x74]
0x103b9ae4: LEA EAX, [ESP + 0x94]
0x103b9aeb: FSUB float ptr [ESP + 0x9c]
0x103b9af2: PUSH EAX
0x103b9af3: LEA ECX, [ESP + 0x4c]
0x103b9af7: FSTP float ptr [ESP + 0x14]
0x103b9afb: CALL dword ptr [0x105e6470]
0x103b9b01: MOV ECX, dword ptr [EAX]
0x103b9b03: FLD float ptr [EBX + 0x1f0]
0x103b9b09: FADD double ptr [0x10442e20]
0x103b9b0f: MOV EDX, dword ptr [EAX + 0x4]
0x103b9b12: MOV dword ptr [ESP + 0x2c], ECX
0x103b9b16: FLD float ptr [ESP + 0x2c]
0x103b9b1a: MOV EAX, dword ptr [EAX + 0x8]
0x103b9b1d: FMUL ST1
0x103b9b1f: MOV dword ptr [ESP + 0x30], EDX
0x103b9b23: MOV dword ptr [ESP + 0x34], EAX
0x103b9b27: PUSH 0x0
0x103b9b29: FADD float ptr [EBP]
0x103b9b2c: MOV EBP, dword ptr [EBX + 0x68]
0x103b9b2f: MOV EAX, dword ptr [EBP]
0x103b9b32: ADD EAX, 0xbc
0x103b9b37: FSTP float ptr [ESP + 0x18]
0x103b9b3b: MOV ECX, EBP
0x103b9b3d: FMUL float ptr [ESP + 0x34]
0x103b9b41: FADD float ptr [EBX + 0xe0]
0x103b9b47: FSTP float ptr [ESP + 0x1c]
0x103b9b4b: FLD float ptr [EBX + 0xe4]
0x103b9b51: FADD float ptr [ESP + 0x14]
0x103b9b55: FADD double ptr [0x10435548]
0x103b9b5b: FSTP float ptr [ESP + 0x48]
0x103b9b5f: FLD float ptr [ESP + 0x48]
0x103b9b63: MOV dword ptr [ESP + 0x48], EAX
0x103b9b67: FADD float ptr [EBX + 0x1f4]
0x103b9b6d: FSTP float ptr [ESP + 0x20]
0x103b9b71: CALL 0x10303c06
0x103b9b76: MOV ECX, dword ptr [ESP + 0x60]
0x103b9b7a: MOV EDX, dword ptr [ESP + 0x18]
0x103b9b7e: PUSH EAX
0x103b9b7f: PUSH 0x0
0x103b9b81: SUB ESP, 0xc
0x103b9b84: MOV EAX, ESP
0x103b9b86: MOV dword ptr [EAX], ESI
0x103b9b88: MOV dword ptr [EAX + 0x4], EDI
0x103b9b8b: MOV dword ptr [EAX + 0x8], ECX
0x103b9b8e: MOV ECX, dword ptr [ESP + 0x30]
0x103b9b92: SUB ESP, 0xc
0x103b9b95: MOV EAX, ESP
0x103b9b97: MOV dword ptr [EAX], EDX
0x103b9b99: MOV EDX, dword ptr [ESP + 0x40]
0x103b9b9d: MOV dword ptr [EAX + 0x4], ECX
0x103b9ba0: MOV dword ptr [EAX + 0x8], EDX
0x103b9ba3: MOV EDX, dword ptr [ESP + 0x68]
0x103b9ba7: LEA EAX, [ESP + 0x88]
0x103b9bae: PUSH EAX
0x103b9baf: MOV EAX, dword ptr [EDX]
0x103b9bb1: MOV ECX, EBP
0x103b9bb3: CALL EAX
0x103b9bb5: TEST EAX, EAX
0x103b9bb7: JZ 0x103b9c0d
0x103b9bb9: MOV ECX, dword ptr [ESP + 0x2c]
0x103b9bbd: FLD float ptr [ESP + 0x10]
0x103b9bc1: MOV EDX, dword ptr [ESP + 0x30]
0x103b9bc5: SUB ESP, 0xc
0x103b9bc8: MOV EAX, ESP
0x103b9bca: MOV dword ptr [EAX], ECX
0x103b9bcc: MOV ECX, dword ptr [ESP + 0x40]
0x103b9bd0: MOV dword ptr [EAX + 0x4], EDX
0x103b9bd3: MOV dword ptr [EAX + 0x8], ECX
0x103b9bd6: PUSH ECX
0x103b9bd7: MOV ECX, EBX
0x103b9bd9: FSTP float ptr [ESP]
0x103b9bdc: CALL 0x10304d9f
0x103b9be1: TEST EAX, EAX
0x103b9be3: JZ 0x103b9c0d
0x103b9be5: MOV EAX, dword ptr [ESP + 0x60]
0x103b9be9: SHL EAX, 0x7
0x103b9bec: XOR EAX, dword ptr [EBX + 0x408]
0x103b9bf2: AND EAX, 0x80
0x103b9bf7: XOR dword ptr [EBX + 0x408], EAX
0x103b9bfd: MOV EAX, 0x1
0x103b9c02: POP EDI
0x103b9c03: POP ESI
0x103b9c04: POP EBP
0x103b9c05: POP EBX
0x103b9c06: ADD ESP, 0xf0
0x103b9c0c: RET
0x103b9c0d: MOV EAX, dword ptr [ESP + 0x60]
0x103b9c11: SHL EAX, 0x7
0x103b9c14: XOR EAX, dword ptr [EBX + 0x408]
0x103b9c1a: POP EDI
0x103b9c1b: POP ESI
0x103b9c1c: AND EAX, 0x80
0x103b9c21: XOR dword ptr [EBX + 0x408], EAX
0x103b9c27: POP EBP
0x103b9c28: XOR EAX, EAX
0x103b9c2a: POP EBX
0x103b9c2b: ADD ESP, 0xf0
0x103b9c31: RET