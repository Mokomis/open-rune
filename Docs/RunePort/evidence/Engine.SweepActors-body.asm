
work/rune-classic/System/Engine.dll:	file format coff-i386

Disassembly of section .text:

10305d62 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z>:
103d4b80: 81 ec 34 01 00 00            	subl	$0x134, %esp            # imm = 0x134
103d4b86: a1 00 fd 49 10               	movl	0x1049fd00, %eax
103d4b8b: 33 c4                        	xorl	%esp, %eax
103d4b8d: 89 84 24 30 01 00 00         	movl	%eax, 0x130(%esp)
103d4b94: 53                           	pushl	%ebx
103d4b95: 55                           	pushl	%ebp
103d4b96: 56                           	pushl	%esi
103d4b97: 57                           	pushl	%edi
103d4b98: 8b bc 24 48 01 00 00         	movl	0x148(%esp), %edi
103d4b9f: 8b e9                        	movl	%ecx, %ebp
103d4ba1: 8b 4f 08                     	movl	0x8(%edi), %ecx
103d4ba4: 8d 44 24 28                  	leal	0x28(%esp), %eax
103d4ba8: 50                           	pushl	%eax
103d4ba9: 51                           	pushl	%ecx
103d4baa: 33 f6                        	xorl	%esi, %esi
103d4bac: 8b cf                        	movl	%edi, %ecx
103d4bae: 89 ac 24 80 00 00 00         	movl	%ebp, 0x80(%esp)
103d4bb5: 89 7c 24 50                  	movl	%edi, 0x50(%esp)
103d4bb9: 89 74 24 30                  	movl	%esi, 0x30(%esp)
103d4bbd: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4bc3: 8b 15 40 65 5e 10            	movl	0x105e6540, %edx
103d4bc9: 89 74 24 50                  	movl	%esi, 0x50(%esp)
103d4bcd: 8d 44 24 50                  	leal	0x50(%esp), %eax
103d4bd1: 89 32                        	movl	%esi, (%edx)
103d4bd3: 8b 4f 08                     	movl	0x8(%edi), %ecx
103d4bd6: 50                           	pushl	%eax
103d4bd7: 51                           	pushl	%ecx
103d4bd8: 8b cf                        	movl	%edi, %ecx
103d4bda: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4be0: a1 40 65 5e 10               	movl	0x105e6540, %eax
103d4be5: 39 30                        	cmpl	%esi, (%eax)
103d4be7: 74 08                        	je	0x103d4bf1 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcee8f>
103d4be9: 8b 10                        	movl	(%eax), %edx
103d4beb: 89 54 24 20                  	movl	%edx, 0x20(%esp)
103d4bef: eb 08                        	jmp	0x103d4bf9 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcee97>
103d4bf1: 8d 44 24 50                  	leal	0x50(%esp), %eax
103d4bf5: 89 44 24 20                  	movl	%eax, 0x20(%esp)
103d4bf9: 8b 57 08                     	movl	0x8(%edi), %edx
103d4bfc: 8d 4c 24 54                  	leal	0x54(%esp), %ecx
103d4c00: 51                           	pushl	%ecx
103d4c01: 52                           	pushl	%edx
103d4c02: 8b cf                        	movl	%edi, %ecx
103d4c04: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4c0a: 8b 4f 08                     	movl	0x8(%edi), %ecx
103d4c0d: 8d 44 24 6c                  	leal	0x6c(%esp), %eax
103d4c11: 50                           	pushl	%eax
103d4c12: 51                           	pushl	%ecx
103d4c13: 8b cf                        	movl	%edi, %ecx
103d4c15: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4c1b: 8b 47 08                     	movl	0x8(%edi), %eax
103d4c1e: 8d 94 24 84 00 00 00         	leal	0x84(%esp), %edx
103d4c25: 52                           	pushl	%edx
103d4c26: 50                           	pushl	%eax
103d4c27: 8b cf                        	movl	%edi, %ecx
103d4c29: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4c2f: 8b 57 08                     	movl	0x8(%edi), %edx
103d4c32: 8d 8c 24 90 00 00 00         	leal	0x90(%esp), %ecx
103d4c39: 51                           	pushl	%ecx
103d4c3a: 52                           	pushl	%edx
103d4c3b: 8b cf                        	movl	%edi, %ecx
103d4c3d: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4c43: d9 ee                        	fldz
103d4c45: 8b 4f 08                     	movl	0x8(%edi), %ecx
103d4c48: d9 5c 24 40                  	fstps	0x40(%esp)
103d4c4c: 8d 44 24 40                  	leal	0x40(%esp), %eax
103d4c50: 50                           	pushl	%eax
103d4c51: 51                           	pushl	%ecx
103d4c52: 8b cf                        	movl	%edi, %ecx
103d4c54: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4c5a: 8b 15 40 65 5e 10            	movl	0x105e6540, %edx
103d4c60: 8d 84 24 c0 00 00 00         	leal	0xc0(%esp), %eax
103d4c67: 89 32                        	movl	%esi, (%edx)
103d4c69: 8b 4f 08                     	movl	0x8(%edi), %ecx
103d4c6c: 50                           	pushl	%eax
103d4c6d: 51                           	pushl	%ecx
103d4c6e: 8b cf                        	movl	%edi, %ecx
103d4c70: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4c76: a1 40 65 5e 10               	movl	0x105e6540, %eax
103d4c7b: 39 30                        	cmpl	%esi, (%eax)
103d4c7d: 74 08                        	je	0x103d4c87 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcef25>
103d4c7f: 8b 10                        	movl	(%eax), %edx
103d4c81: 89 54 24 38                  	movl	%edx, 0x38(%esp)
103d4c85: eb 0b                        	jmp	0x103d4c92 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcef30>
103d4c87: 8d 8c 24 c0 00 00 00         	leal	0xc0(%esp), %ecx
103d4c8e: 89 4c 24 38                  	movl	%ecx, 0x38(%esp)
103d4c92: 8d 94 24 9c 00 00 00         	leal	0x9c(%esp), %edx
103d4c99: 89 30                        	movl	%esi, (%eax)
103d4c9b: 8b 47 08                     	movl	0x8(%edi), %eax
103d4c9e: 52                           	pushl	%edx
103d4c9f: 50                           	pushl	%eax
103d4ca0: 8b cf                        	movl	%edi, %ecx
103d4ca2: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4ca8: a1 40 65 5e 10               	movl	0x105e6540, %eax
103d4cad: 39 30                        	cmpl	%esi, (%eax)
103d4caf: 74 08                        	je	0x103d4cb9 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcef57>
103d4cb1: 8b 08                        	movl	(%eax), %ecx
103d4cb3: 89 4c 24 3c                  	movl	%ecx, 0x3c(%esp)
103d4cb7: eb 0b                        	jmp	0x103d4cc4 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcef62>
103d4cb9: 8d 94 24 9c 00 00 00         	leal	0x9c(%esp), %edx
103d4cc0: 89 54 24 3c                  	movl	%edx, 0x3c(%esp)
103d4cc4: 89 74 24 4c                  	movl	%esi, 0x4c(%esp)
103d4cc8: 89 30                        	movl	%esi, (%eax)
103d4cca: 8b 4f 08                     	movl	0x8(%edi), %ecx
103d4ccd: 8d 44 24 4c                  	leal	0x4c(%esp), %eax
103d4cd1: 50                           	pushl	%eax
103d4cd2: 51                           	pushl	%ecx
103d4cd3: 8b cf                        	movl	%edi, %ecx
103d4cd5: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4cdb: a1 40 65 5e 10               	movl	0x105e6540, %eax
103d4ce0: 39 30                        	cmpl	%esi, (%eax)
103d4ce2: 74 08                        	je	0x103d4cec <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcef8a>
103d4ce4: 8b 10                        	movl	(%eax), %edx
103d4ce6: 89 54 24 1c                  	movl	%edx, 0x1c(%esp)
103d4cea: eb 08                        	jmp	0x103d4cf4 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcef92>
103d4cec: 8d 4c 24 4c                  	leal	0x4c(%esp), %ecx
103d4cf0: 89 4c 24 1c                  	movl	%ecx, 0x1c(%esp)
103d4cf4: 89 74 24 44                  	movl	%esi, 0x44(%esp)
103d4cf8: 8d 54 24 44                  	leal	0x44(%esp), %edx
103d4cfc: 89 30                        	movl	%esi, (%eax)
103d4cfe: 8b 47 08                     	movl	0x8(%edi), %eax
103d4d01: 52                           	pushl	%edx
103d4d02: 50                           	pushl	%eax
103d4d03: 8b cf                        	movl	%edi, %ecx
103d4d05: ff 15 24 65 5e 10            	calll	*0x105e6524
103d4d0b: a1 40 65 5e 10               	movl	0x105e6540, %eax
103d4d10: 39 30                        	cmpl	%esi, (%eax)
103d4d12: 74 08                        	je	0x103d4d1c <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcefba>
103d4d14: 8b 08                        	movl	(%eax), %ecx
103d4d16: 89 4c 24 24                  	movl	%ecx, 0x24(%esp)
103d4d1a: eb 08                        	jmp	0x103d4d24 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcefc2>
103d4d1c: 8d 54 24 44                  	leal	0x44(%esp), %edx
103d4d20: 89 54 24 24                  	movl	%edx, 0x24(%esp)
103d4d24: ff 47 0c                     	incl	0xc(%edi)
103d4d27: 6a 02                        	pushl	$0x2
103d4d29: 68 dd 00 00 00               	pushl	$0xdd
103d4d2e: b9 68 1b 5d 10               	movl	$0x105d1b68, %ecx       # imm = 0x105D1B68
103d4d33: e8 92 e9 f2 ff               	calll	0x103036ca <?Start@Profiler@@QAEXW4EName@@H@Z>
103d4d38: a1 4c 66 5e 10               	movl	0x105e664c, %eax
103d4d3d: 8b 08                        	movl	(%eax), %ecx
103d4d3f: 8b 50 0c                     	movl	0xc(%eax), %edx
103d4d42: 89 44 24 60                  	movl	%eax, 0x60(%esp)
103d4d46: 89 4c 24 64                  	movl	%ecx, 0x64(%esp)
103d4d4a: 89 54 24 68                  	movl	%edx, 0x68(%esp)
103d4d4e: 39 74 24 28                  	cmpl	%esi, 0x28(%esp)
103d4d52: 75 08                        	jne	0x103d4d5c <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xceffa>
103d4d54: c7 44 24 28 60 18 59 10      	movl	$0x10591860, 0x28(%esp) # imm = 0x10591860
103d4d5c: 8d 44 24 54                  	leal	0x54(%esp), %eax
103d4d60: 50                           	pushl	%eax
103d4d61: 8d 8c 24 ac 00 00 00         	leal	0xac(%esp), %ecx
103d4d68: 51                           	pushl	%ecx
103d4d69: 8d 8c 24 8c 00 00 00         	leal	0x8c(%esp), %ecx
103d4d70: ff 15 dc 63 5e 10            	calll	*0x105e63dc
103d4d76: 8d 54 24 6c                  	leal	0x6c(%esp), %edx
103d4d7a: 52                           	pushl	%edx
103d4d7b: 8d 84 24 b8 00 00 00         	leal	0xb8(%esp), %eax
103d4d82: 50                           	pushl	%eax
103d4d83: 8d 8c 24 98 00 00 00         	leal	0x98(%esp), %ecx
103d4d8a: ff 15 dc 63 5e 10            	calll	*0x105e63dc
103d4d90: 8d 8c 24 a8 00 00 00         	leal	0xa8(%esp), %ecx
103d4d97: ff 15 50 69 5e 10            	calll	*0x105e6950
103d4d9d: d9 5c 24 14                  	fstps	0x14(%esp)
103d4da1: 8d 8c 24 b4 00 00 00         	leal	0xb4(%esp), %ecx
103d4da8: ff 15 50 69 5e 10            	calll	*0x105e6950
103d4dae: d9 5c 24 10                  	fstps	0x10(%esp)
103d4db2: d9 44 24 14                  	flds	0x14(%esp)
103d4db6: d9 44 24 10                  	flds	0x10(%esp)
103d4dba: d8 d1                        	fcom	%st(1)
103d4dbc: df e0                        	fnstsw	%ax
103d4dbe: f6 c4 41                     	testb	$0x41, %ah
103d4dc1: 7a 04                        	jp	0x103d4dc7 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf065>
103d4dc3: dd d8                        	fstp	%st(0)
103d4dc5: eb 02                        	jmp	0x103d4dc9 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf067>
103d4dc7: dd d9                        	fstp	%st(1)
103d4dc9: d9 5c 24 10                  	fstps	0x10(%esp)
103d4dcd: d9 44 24 10                  	flds	0x10(%esp)
103d4dd1: d9 44 24 40                  	flds	0x40(%esp)
103d4dd5: d9 c0                        	fld	%st(0)
103d4dd7: de fa                        	fdivrp	%st, %st(2)
103d4dd9: d9 c9                        	fxch	%st(1)
103d4ddb: dc 05 d8 cf 42 10            	faddl	0x1042cfd8
103d4de1: e8 9a 5e 03 00               	calll	0x1040ac80 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0x104f1e>
103d4de6: d9 54 24 2c                  	fsts	0x2c(%esp)
103d4dea: 83 f8 64                     	cmpl	$0x64, %eax
103d4ded: d9 54 24 30                  	fsts	0x30(%esp)
103d4df1: d9 5c 24 34                  	fstps	0x34(%esp)
103d4df5: 89 44 24 10                  	movl	%eax, 0x10(%esp)
103d4df9: 89 74 24 18                  	movl	%esi, 0x18(%esp)
103d4dfd: 7e 08                        	jle	0x103d4e07 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf0a5>
103d4dff: c7 44 24 10 64 00 00 00      	movl	$0x64, 0x10(%esp)
103d4e07: 8b 45 64                     	movl	0x64(%ebp), %eax
103d4e0a: 8b 74 24 2c                  	movl	0x2c(%esp), %esi
103d4e0e: 68 80 00 00 00               	pushl	$0x80
103d4e13: 50                           	pushl	%eax
103d4e14: 8b 4d 68                     	movl	0x68(%ebp), %ecx
103d4e17: 6a 01                        	pushl	$0x1
103d4e19: 8b 11                        	movl	(%ecx), %edx
103d4e1b: 83 ec 0c                     	subl	$0xc, %esp
103d4e1e: 8b c4                        	movl	%esp, %eax
103d4e20: 89 30                        	movl	%esi, (%eax)
103d4e22: 8b 74 24 48                  	movl	0x48(%esp), %esi
103d4e26: 89 70 04                     	movl	%esi, 0x4(%eax)
103d4e29: 8b 74 24 4c                  	movl	0x4c(%esp), %esi
103d4e2d: 89 70 08                     	movl	%esi, 0x8(%eax)
103d4e30: 8b 74 24 6c                  	movl	0x6c(%esp), %esi
103d4e34: 8b 92 c8 00 00 00            	movl	0xc8(%edx), %edx
103d4e3a: 83 ec 0c                     	subl	$0xc, %esp
103d4e3d: 8b c4                        	movl	%esp, %eax
103d4e3f: 89 30                        	movl	%esi, (%eax)
103d4e41: 8b 74 24 7c                  	movl	0x7c(%esp), %esi
103d4e45: 89 70 04                     	movl	%esi, 0x4(%eax)
103d4e48: 8b b4 24 80 00 00 00         	movl	0x80(%esp), %esi
103d4e4f: 89 70 08                     	movl	%esi, 0x8(%eax)
103d4e52: 8b b4 24 90 00 00 00         	movl	0x90(%esp), %esi
103d4e59: 83 ec 0c                     	subl	$0xc, %esp
103d4e5c: 8b c4                        	movl	%esp, %eax
103d4e5e: 89 30                        	movl	%esi, (%eax)
103d4e60: 8b b4 24 a0 00 00 00         	movl	0xa0(%esp), %esi
103d4e67: 89 70 04                     	movl	%esi, 0x4(%eax)
103d4e6a: 8b b4 24 a4 00 00 00         	movl	0xa4(%esp), %esi
103d4e71: 89 70 08                     	movl	%esi, 0x8(%eax)
103d4e74: a1 4c 66 5e 10               	movl	0x105e664c, %eax
103d4e79: 50                           	pushl	%eax
103d4e7a: ff d2                        	calll	*%edx
103d4e7c: 8b f0                        	movl	%eax, %esi
103d4e7e: 8b 47 0c                     	movl	0xc(%edi), %eax
103d4e81: 0f b7 08                     	movzwl	(%eax), %ecx
103d4e84: 83 c0 02                     	addl	$0x2, %eax
103d4e87: 89 8c 24 80 00 00 00         	movl	%ecx, 0x80(%esp)
103d4e8e: 89 44 24 7c                  	movl	%eax, 0x7c(%esp)
103d4e92: 89 47 0c                     	movl	%eax, 0xc(%edi)
103d4e95: eb 19                        	jmp	0x103d4eb0 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf14e>
103d4e97: eb 07                        	jmp	0x103d4ea0 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf13e>
103d4e99: 8d a4 24 00 00 00 00         	leal	(%esp), %esp
103d4ea0: 8b 7c 24 48                  	movl	0x48(%esp), %edi
103d4ea4: eb 0a                        	jmp	0x103d4eb0 <?eventClientMessage@APawn@@QAEXABVFString@@VFName@@K@Z+0xcf14e>
103d4ea6: 8d a4 24 00 00 00 00         	leal	(%esp), %esp
103d4ead: 8d 49 00                     	leal	(%ecx), %ecx
