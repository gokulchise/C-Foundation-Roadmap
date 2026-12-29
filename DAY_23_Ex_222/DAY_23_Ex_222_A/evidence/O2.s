	.file	"main.c"
	.text
	.p2align 4
	.globl	ReadField
	.type	ReadField, @function
ReadField:
.LFB9:
	.cfi_startproc
	movl	%edi, %eax
	movzbl	%ah, %eax
	ret
	.cfi_endproc
.LFE9:
	.size	ReadField, .-ReadField
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"Field=0x%02X\n"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB10:
	.cfi_startproc
	subq	$8, %rsp
	.cfi_def_cfa_offset 16
	movl	$171, %esi
	leaq	.LC0(%rip), %rdi
	xorl	%eax, %eax
	call	printf@PLT
	xorl	%eax, %eax
	addq	$8, %rsp
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE10:
	.size	main, .-main
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
