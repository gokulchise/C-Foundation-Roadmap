	.file	"main.c"
	.text
	.p2align 4
	.globl	Compute
	.type	Compute, @function
Compute:
.LFB8:
	.cfi_startproc
	movl	$42, %eax
	ret
	.cfi_endproc
.LFE8:
	.size	Compute, .-Compute
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC0:
	.string	"Constant result=%u\n"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB9:
	.cfi_startproc
	subq	$8, %rsp
	.cfi_def_cfa_offset 16
	movl	$42, %esi
	leaq	.LC0(%rip), %rdi
	xorl	%eax, %eax
	call	printf@PLT
	xorl	%eax, %eax
	addq	$8, %rsp
	.cfi_def_cfa_offset 8
	ret
	.cfi_endproc
.LFE9:
	.size	main, .-main
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
