	.file	"main.c"
	.text
	.p2align 4
	.globl	Reference
	.type	Reference, @function
Reference:
.LFB8:
	.cfi_startproc
	testq	%rsi, %rsi
	je	.L4
	leaq	(%rdi,%rsi,4), %r8
	xorl	%esi, %esi
	.p2align 5
	.p2align 4
	.p2align 3
.L3:
	movl	(%rdi), %eax
	addq	$4, %rdi
	addl	%edx, %eax
	imull	%ecx, %eax
	addl	%eax, %esi
	cmpq	%rdi, %r8
	jne	.L3
	movl	%esi, %eax
	ret
	.p2align 4,,10
	.p2align 3
.L4:
	xorl	%esi, %esi
	movl	%esi, %eax
	ret
	.cfi_endproc
.LFE8:
	.size	Reference, .-Reference
	.p2align 4
	.globl	Hoisted
	.type	Hoisted, @function
Hoisted:
.LFB9:
	.cfi_startproc
	testq	%rsi, %rsi
	je	.L10
	leaq	(%rdi,%rsi,4), %r8
	xorl	%esi, %esi
	.p2align 5
	.p2align 4
	.p2align 3
.L9:
	movl	(%rdi), %eax
	addq	$4, %rdi
	addl	%edx, %eax
	imull	%ecx, %eax
	addl	%eax, %esi
	cmpq	%rdi, %r8
	jne	.L9
	movl	%esi, %eax
	ret
	.p2align 4,,10
	.p2align 3
.L10:
	xorl	%esi, %esi
	movl	%esi, %eax
	ret
	.cfi_endproc
.LFE9:
	.size	Hoisted, .-Hoisted
	.section	.rodata.str1.8,"aMS",@progbits,1
	.align 8
.LC0:
	.string	"Sum=%u; 100 equivalence cases PASS\n"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB10:
	.cfi_startproc
	subq	$8, %rsp
	.cfi_def_cfa_offset 16
	movl	$150, %esi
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
