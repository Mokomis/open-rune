
work/rune-classic/System/Engine.dll:	file format coff-i386

Disassembly of section .text:

10305d62 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z>:
103d4eb0: 8b 54 24 10                  	movl	0x10(%esp), %edx
103d4eb4: 39 54 24 18                  	cmpl	%edx, 0x18(%esp)
103d4eb8: 0f 8d 16 02 00 00            	jge	0x103d50d4 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf372>
103d4ebe: 85 f6                        	testl	%esi, %esi
103d4ec0: 0f 85 24 01 00 00            	jne	0x103d4fea <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf288>
103d4ec6: db 44 24 18                  	fildl	0x18(%esp)
103d4eca: 51                           	pushl	%ecx
103d4ecb: 8d 84 24 dc 00 00 00         	leal	0xdc(%esp), %eax
103d4ed2: 8d 4c 24 58                  	leal	0x58(%esp), %ecx
103d4ed6: da 74 24 14                  	fidivl	0x14(%esp)
103d4eda: 8d 94 24 18 01 00 00         	leal	0x118(%esp), %edx
103d4ee1: d9 5c 24 18                  	fstps	0x18(%esp)
103d4ee5: d9 44 24 18                  	flds	0x18(%esp)
103d4ee9: d9 1c 24                     	fstps	(%esp)
103d4eec: 50                           	pushl	%eax
103d4eed: 51                           	pushl	%ecx
103d4eee: 52                           	pushl	%edx
103d4eef: 8d 8c 24 94 00 00 00         	leal	0x94(%esp), %ecx
103d4ef6: ff 15 dc 63 5e 10            	calll	*0x105e63dc
103d4efc: 8b c8                        	movl	%eax, %ecx
103d4efe: ff 15 04 65 5e 10            	calll	*0x105e6504
103d4f04: 50                           	pushl	%eax
103d4f05: 8d 84 24 00 01 00 00         	leal	0x100(%esp), %eax
103d4f0c: 50                           	pushl	%eax
103d4f0d: 8d 4c 24 5c                  	leal	0x5c(%esp), %ecx
103d4f11: ff 15 2c 66 5e 10            	calll	*0x105e662c
103d4f17: d9 44 24 14                  	flds	0x14(%esp)
103d4f1b: 8b 48 08                     	movl	0x8(%eax), %ecx
103d4f1e: 8b 38                        	movl	(%eax), %edi
103d4f20: 8b 58 04                     	movl	0x4(%eax), %ebx
103d4f23: 51                           	pushl	%ecx
103d4f24: d9 1c 24                     	fstps	(%esp)
103d4f27: 8d 94 24 e8 00 00 00         	leal	0xe8(%esp), %edx
103d4f2e: 52                           	pushl	%edx
103d4f2f: 89 8c 24 dc 00 00 00         	movl	%ecx, 0xdc(%esp)
103d4f36: 8d 44 24 74                  	leal	0x74(%esp), %eax
103d4f3a: 50                           	pushl	%eax
103d4f3b: 8d 8c 24 fc 00 00 00         	leal	0xfc(%esp), %ecx
103d4f42: 51                           	pushl	%ecx
103d4f43: 8d 8c 24 a0 00 00 00         	leal	0xa0(%esp), %ecx
103d4f4a: ff 15 dc 63 5e 10            	calll	*0x105e63dc
103d4f50: 8b c8                        	movl	%eax, %ecx
103d4f52: ff 15 04 65 5e 10            	calll	*0x105e6504
103d4f58: 50                           	pushl	%eax
103d4f59: 8d 94 24 0c 01 00 00         	leal	0x10c(%esp), %edx
103d4f60: 52                           	pushl	%edx
103d4f61: 8d 4c 24 74                  	leal	0x74(%esp), %ecx
103d4f65: ff 15 2c 66 5e 10            	calll	*0x105e662c
103d4f6b: 8b 4c 24 18                  	movl	0x18(%esp), %ecx
103d4f6f: 41                           	incl	%ecx
103d4f70: 3b 4c 24 10                  	cmpl	0x10(%esp), %ecx
103d4f74: 89 4c 24 18                  	movl	%ecx, 0x18(%esp)
103d4f78: 0f 8d 22 ff ff ff            	jge	0x103d4ea0 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf13e>
103d4f7e: 8b 55 64                     	movl	0x64(%ebp), %edx
103d4f81: 8b 4d 68                     	movl	0x68(%ebp), %ecx
103d4f84: 8b 6c 24 2c                  	movl	0x2c(%esp), %ebp
103d4f88: 68 80 00 00 00               	pushl	$0x80
103d4f8d: 52                           	pushl	%edx
103d4f8e: 8b 31                        	movl	(%ecx), %esi
103d4f90: 6a 01                        	pushl	$0x1
103d4f92: 83 ec 0c                     	subl	$0xc, %esp
103d4f95: 8b d4                        	movl	%esp, %edx
103d4f97: 89 2a                        	movl	%ebp, (%edx)
103d4f99: 8b 6c 24 48                  	movl	0x48(%esp), %ebp
103d4f9d: 89 6a 04                     	movl	%ebp, 0x4(%edx)
103d4fa0: 8b 6c 24 4c                  	movl	0x4c(%esp), %ebp
103d4fa4: 89 6a 08                     	movl	%ebp, 0x8(%edx)
103d4fa7: 83 ec 0c                     	subl	$0xc, %esp
103d4faa: 8b d4                        	movl	%esp, %edx
103d4fac: 89 3a                        	movl	%edi, (%edx)
103d4fae: 8b bc 24 f8 00 00 00         	movl	0xf8(%esp), %edi
103d4fb5: 89 5a 04                     	movl	%ebx, 0x4(%edx)
103d4fb8: 89 7a 08                     	movl	%edi, 0x8(%edx)
103d4fbb: 8b 38                        	movl	(%eax), %edi
103d4fbd: 83 ec 0c                     	subl	$0xc, %esp
103d4fc0: 8b d4                        	movl	%esp, %edx
103d4fc2: 89 3a                        	movl	%edi, (%edx)
103d4fc4: 8b 78 04                     	movl	0x4(%eax), %edi
103d4fc7: 8b 40 08                     	movl	0x8(%eax), %eax
103d4fca: 89 7a 04                     	movl	%edi, 0x4(%edx)
103d4fcd: 89 42 08                     	movl	%eax, 0x8(%edx)
103d4fd0: 8b 15 4c 66 5e 10            	movl	0x105e664c, %edx
103d4fd6: 8b 86 c8 00 00 00            	movl	0xc8(%esi), %eax
103d4fdc: 52                           	pushl	%edx
103d4fdd: ff d0                        	calll	*%eax
103d4fdf: 8b 6c 24 78                  	movl	0x78(%esp), %ebp
103d4fe3: 8b f0                        	movl	%eax, %esi
103d4fe5: e9 b6 fe ff ff               	jmp	0x103d4ea0 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf13e>
103d4fea: 8b 4e 04                     	movl	0x4(%esi), %ecx
103d4fed: 8b 54 24 20                  	movl	0x20(%esp), %edx
103d4ff1: 8b 44 24 38                  	movl	0x38(%esp), %eax
103d4ff5: 89 0a                        	movl	%ecx, (%edx)
103d4ff7: 8b 4e 08                     	movl	0x8(%esi), %ecx
103d4ffa: 89 08                        	movl	%ecx, (%eax)
103d4ffc: 8b 56 0c                     	movl	0xc(%esi), %edx
103d4fff: 89 50 04                     	movl	%edx, 0x4(%eax)
103d5002: 8b 4e 10                     	movl	0x10(%esi), %ecx
103d5005: 89 48 08                     	movl	%ecx, 0x8(%eax)
103d5008: 8b 56 14                     	movl	0x14(%esi), %edx
103d500b: 8b 44 24 3c                  	movl	0x3c(%esp), %eax
103d500f: 89 10                        	movl	%edx, (%eax)
103d5011: 8b 4e 18                     	movl	0x18(%esi), %ecx
103d5014: 89 48 04                     	movl	%ecx, 0x4(%eax)
103d5017: 8b 56 1c                     	movl	0x1c(%esi), %edx
103d501a: 89 50 08                     	movl	%edx, 0x8(%eax)
103d501d: 8b 46 20                     	movl	0x20(%esi), %eax
103d5020: 85 c0                        	testl	%eax, %eax
103d5022: 74 1e                        	je	0x103d5042 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf2e0>
103d5024: 8b 40 24                     	movl	0x24(%eax), %eax
103d5027: 85 c0                        	testl	%eax, %eax
103d5029: 74 17                        	je	0x103d5042 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf2e0>
103d502b: eb 03                        	jmp	0x103d5030 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf2ce>
103d502d: 8d 49 00                     	leal	(%ecx), %ecx
103d5030: 3d f0 96 5d 10               	cmpl	$0x105d96f0, %eax       # imm = 0x105D96F0
103d5035: 0f 84 85 00 00 00            	je	0x103d50c0 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf35e>
103d503b: 8b 40 28                     	movl	0x28(%eax), %eax
103d503e: 85 c0                        	testl	%eax, %eax
103d5040: 75 ee                        	jne	0x103d5030 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf2ce>
103d5042: 8b 46 04                     	movl	0x4(%esi), %eax
103d5045: 85 c0                        	testl	%eax, %eax
103d5047: 74 15                        	je	0x103d505e <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf2fc>
103d5049: 8b 40 24                     	movl	0x24(%eax), %eax
103d504c: 85 c0                        	testl	%eax, %eax
103d504e: 74 0e                        	je	0x103d505e <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf2fc>
103d5050: 3d d0 71 59 10               	cmpl	$0x105971d0, %eax       # imm = 0x105971D0
103d5055: 74 69                        	je	0x103d50c0 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf35e>
103d5057: 8b 40 28                     	movl	0x28(%eax), %eax
103d505a: 85 c0                        	testl	%eax, %eax
103d505c: 75 f2                        	jne	0x103d5050 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf2ee>
103d505e: 8b 4c 24 1c                  	movl	0x1c(%esp), %ecx
103d5062: 8b 54 24 24                  	movl	0x24(%esp), %edx
103d5066: c7 01 00 00 00 00            	movl	$0x0, (%ecx)
103d506c: c7 02 00 00 00 00            	movl	$0x0, (%edx)
